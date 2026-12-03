#include "DisplayPanelCore.h"
#include "SysfsIo.h"

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>

using namespace oplus_displaypanel;
namespace fs = std::filesystem;

static int gPassed = 0;
static int gFailed = 0;

#define CHECK(expr)                                                               \
    do {                                                                          \
        if (expr) {                                                               \
            ++gPassed;                                                            \
        } else {                                                                  \
            ++gFailed;                                                            \
            std::cerr << "FAIL [" << __FILE__ << ":" << __LINE__ << "]: " #expr   \
                      << "\n";                                                    \
        }                                                                         \
    } while (0)

static void writeFile(const fs::path& p, const std::string& content) {
    fs::create_directories(p.parent_path());
    std::ofstream ofs(p, std::ios::binary | std::ios::trunc);
    ofs << content;
}

static std::string readFile(const fs::path& p) {
    std::string out;
    int rc = readSysfsString(p.string(), &out);
    assert(rc == 0);
    return out;
}

int main() {
    fs::path tmp = fs::temp_directory_path() /
                   ("oplus_displaypanel_test_" + std::to_string(::getpid()));
    fs::remove_all(tmp);
    fs::create_directories(tmp);

    SysfsPaths paths;
    paths.lcdPanelDir = (tmp / "lcd").string();
    paths.mdnieDir = (tmp / "mdnie").string();
    paths.backlightDir = (tmp / "backlight").string();
    paths.drmDir = (tmp / "drm").string();

    // Seed realistic A52s SM7325 sysfs fixture (matching live R5CR9221AAW).
    writeFile(tmp / "lcd/lcd_type", "SDC_80000a\n");
    writeFile(tmp / "lcd/cell_id", "a40e150e021e0b0beb0c99\n");
    writeFile(tmp / "lcd/octa_id", "011110c99A2YD1C1309A2YD1C\n");
    writeFile(tmp / "lcd/window_type", "80 00 0a\n");
    writeFile(tmp / "lcd/manufacture_date", "manufacture date : 20210414\n");
    writeFile(tmp / "lcd/alpm", "0\n");
    writeFile(tmp / "lcd/vrr", "120 1\n");
    writeFile(tmp / "lcd/mask_brightness", "0\n");
    writeFile(tmp / "lcd/actual_mask_brightness", "0\n");
    writeFile(tmp / "lcd/power_reduce", "1\n");
    writeFile(tmp / "lcd/conn_det", "connected\n");
    writeFile(tmp / "lcd/ccd_state", "\n");

    writeFile(tmp / "mdnie/mode", "Current Mode: AUTO_MODE\n");
    writeFile(tmp / "mdnie/outdoor", "Current outdoor Mode: OUTDOOR_OFF_MODE\n");
    writeFile(tmp / "mdnie/night_mode", "0 0\n");
    writeFile(tmp / "mdnie/whiteRGB", "Current whiteRGB SETTING: 0 0 0\n");

    writeFile(tmp / "backlight/max_brightness", "486\n");
    writeFile(tmp / "backlight/actual_brightness", "180\n");
    writeFile(tmp / "backlight/brightness", "255\n");

    writeFile(tmp / "drm/dpms", "On\n");

    // 1. SysfsIo strict integer parsing & O_TRUNC without O_CREAT.
    {
        int32_t v = 0;
        CHECK(parseStrictInt("486", &v) && v == 486);
        CHECK(parseStrictInt(" -200 \n", &v) && v == -200);
        CHECK(!parseStrictInt("100abc", &v));
        CHECK(!parseStrictInt("", &v));
        CHECK(parseFirstInt("120 1", &v) && v == 120);
        CHECK(!parseFirstInt("abc 1", &v));
        // Must not create nonexistent file.
        CHECK(writeSysfsString((tmp / "nonexistent_node").string(), "1") < 0);
        CHECK(!fs::exists(tmp / "nonexistent_node"));
        // Must truncate stale trailing bytes.
        writeFile(tmp / "trunc_test", "123456789");
        CHECK(writeSysfsString((tmp / "trunc_test").string(), "0") == 0);
        CHECK(readFile(tmp / "trunc_test") == "0");
    }

    DisplayPanelCore core(paths);

    // 2. Invalid feature IDs & secondary display_id rejection + Java length preservation.
    {
        std::vector<int32_t> out(1, 99);
        CHECK(core.getDisplayPanelFeatureValue(0, &out) == -1);
        CHECK(out.size() == 1 && out[0] == -1);

        out.assign(3, 99);
        CHECK(core.getDisplayPanelFeatureValue(999, &out) == -1);
        CHECK(out.size() == 3 && out[0] == -1 && out[1] == -1 && out[2] == -1);

        // Upper 20 bits non-zero = secondary display (unsupported on A52s).
        out.assign(1, 0);
        CHECK(core.getDisplayPanelFeatureValue((1 << 12) | FeatureId::SEED, &out) == -1);
        CHECK(out.size() == 1 && out[0] == -1);

        // Empty set values rejected.
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {}) == -1);
        CHECK(core.setDisplayPanelFeatureValue(0, {1}) == -1);
        CHECK(core.setDisplayPanelFeatureValue((1 << 12) | FeatureId::SEED, {1}) == -1);
        CHECK(core.setDisplayPanelFeatureValue(999, {1}) == -1);
    }

    // 3. PANEL_ID (5) returns 5 ints for both Java (reqLen=5) and NDK (reqLen=0).
    {
        std::vector<int32_t> javaOut(5, 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_ID, &javaOut) == 0);
        CHECK(javaOut.size() == 5);
        CHECK(javaOut[0] == 0x80 && javaOut[1] == 0x00 && javaOut[2] == 0x0a);
        CHECK(javaOut[3] == 21 && javaOut[4] == 4);

        // Java caller asking for reqLen=1 must STILL receive size 1 (no bad array lengths).
        std::vector<int32_t> shortOut(1, 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_ID, &shortOut) == 0);
        CHECK(shortOut.size() == 1 && shortOut[0] == 0x80);

        // NDK caller passing empty vector gets full 5 ints.
        std::vector<int32_t> ndkOut;
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_ID, &ndkOut) == 0);
        CHECK(ndkOut.size() == 5 && ndkOut[0] == 0x80 && ndkOut[2] == 0x0a);
    }

    // 4. SEED (4) <-> Samsung mDNIe mode mapping & cold-start readback.
    {
        std::vector<int32_t> out(1, -1);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::SEED, &out) == 0);
        CHECK(out[0] == 0);  // AUTO_MODE -> 0 (Vivid)

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {2}) == 0);
        CHECK(readFile(tmp / "mdnie/mode") == "2");
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::SEED, &out) == 0);
        CHECK(out[0] == 2);

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {3}) == 0);
        CHECK(readFile(tmp / "mdnie/mode") == "1");

        // ColorOS 17 OplusFeatureColorMode & donor SetDisplayPanelSeed send 100..139
        // (e.g., WCG3_SRGB/P3 "102", loading-effect 100..103, 110..132).
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {102}) == 0);
        CHECK(readFile(tmp / "mdnie/mode") == "4");
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::SEED, &out) == 0 && out[0] == 102);

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {101}) == 0);
        CHECK(readFile(tmp / "mdnie/mode") == "2");
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::SEED, &out) == 0 && out[0] == 101);

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {123}) == 0);
        CHECK(readFile(tmp / "mdnie/mode") == "1");
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::SEED, &out) == 0 && out[0] == 123);

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {-1}) == -1);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {17}) == -1);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {99}) == -1);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {140}) == -1);
    }

    // 5. Max brightness, current brightness, power status, BPP, panel type, VRR, ESD, CABC, FP_TYPE.
    {
        std::vector<int32_t> out(1, 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::MAX_BRIGHTNESS, &out) == 0 && out[0] == 486);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::LCD_MAX_BRIGHTNESS, &out) == 0 && out[0] == 486);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::NORMAL_MAXBRIGHTNESS, &out) == 0 && out[0] == 486);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::HBM_MAX, &out) == 0 && out[0] == 486);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::OBRIGHTNESS, &out) == 0 && out[0] == 180);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::POWER_STATUS, &out) == 0 && out[0] == 2);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_BLANK, &out) == 0 && out[0] == 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_BPP, &out) == 0 && out[0] == 24);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_TYPE, &out) == 0 && out[0] == 1);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::FP_TYPE, &out) == 0 && out[0] == FeatureId::FP_TYPE_HW_DIMLAYER);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::CWB_SUPPORT_STATUS, &out) == 0 && out[0] == 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::ADFR2MINFPS_STATE, &out) == 0 && out[0] == 120);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::ESD_STATUS, &out) == 0 && out[0] == 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::CABC_STATUS, &out) == 0 && out[0] == 1);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::CCD_CHECK, &out) == 0 && out[0] == 0);

        // Brightness clamping & negative rejection (must NOT zero out backlight).
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::OBRIGHTNESS, {9999}) == 0);
        CHECK(readFile(tmp / "backlight/brightness") == "486");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::OBRIGHTNESS, {-5}) == -1);
        CHECK(readFile(tmp / "backlight/brightness") == "486");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::OBRIGHTNESS, {0}) == 0);
        CHECK(readFile(tmp / "backlight/brightness") == "0");

        // CABC / ACL toggle.
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::CABC_STATUS, {0}) == 0);
        CHECK(readFile(tmp / "lcd/power_reduce") == "0");
    }

    // 6. HBM + FOD mask_brightness arbitration & screen-off EIO guard.
    {
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::HBM, {1}) == 0);
        CHECK(readFile(tmp / "mdnie/outdoor") == "1");
        CHECK(readFile(tmp / "lcd/mask_brightness") == "486");

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::FPPRESS, {1}) == 0);
        CHECK(readFile(tmp / "lcd/mask_brightness") == "486");

        // Turning off FPPRESS while HBM is still active must NOT drop mask_brightness!
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::FPPRESS, {0}) == 0);
        CHECK(readFile(tmp / "lcd/mask_brightness") == "486");

        // Turning off HBM now drops mask_brightness to 0.
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::HBM, {0}) == 0);
        CHECK(readFile(tmp / "mdnie/outdoor") == "0");
        CHECK(readFile(tmp / "lcd/mask_brightness") == "0");

        // FOD active while global HBM is off must NOT make get(HBM) report 1.
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::FPPRESS, {1}) == 0);
        writeFile(tmp / "lcd/actual_mask_brightness", "486\n");
        std::vector<int32_t> hbmOut(1, -1);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::HBM, &hbmOut) == 0 && hbmOut[0] == 0);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::FPPRESS, {0}) == 0);
        writeFile(tmp / "lcd/actual_mask_brightness", "0\n");

        // Screen off: dpms=Off must skip mask_brightness AND mDNIe writes cleanly
        // (Samsung SDE logs "Panel is not ready. Panel State(0)" on mDNIe writes while Off).
        writeFile(tmp / "mdnie/mode", "4\n");
        writeFile(tmp / "mdnie/outdoor", "0\n");
        writeFile(tmp / "mdnie/night_mode", "0 0\n");
        writeFile(tmp / "mdnie/whiteRGB", "0 0 0\n");
        writeFile(tmp / "drm/dpms", "Off\n");
        writeFile(tmp / "backlight/actual_brightness", "0\n");
        std::vector<int32_t> out(1, -1);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::POWER_STATUS, &out) == 0 && out[0] == 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PANEL_BLANK, &out) == 0 && out[0] == 1);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::FPPRESS, {1}) == 0);
        CHECK(readFile(tmp / "lcd/mask_brightness") == "0");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::FPPRESS, {0}) == 0);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::SEED, {101}) == 0);
        CHECK(readFile(tmp / "mdnie/mode") == "4");  // unchanged while Off
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::HBM, {1}) == 0);
        CHECK(readFile(tmp / "mdnie/outdoor") == "0");  // unchanged while Off
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::HBM, {0}) == 0);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::GAME_EYE_CARE, {1}) == 0);
        CHECK(readFile(tmp / "mdnie/night_mode") == "0 0");  // unchanged while Off
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::GAME_EYE_CARE, {0}) == 0);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::REDUCE_WHITE_POINT, {50}) == 0);
        CHECK(readFile(tmp / "mdnie/whiteRGB") == "0 0 0");  // unchanged while Off
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::REDUCE_WHITE_POINT, {0}) == 0);
        writeFile(tmp / "drm/dpms", "On\n");
        writeFile(tmp / "backlight/actual_brightness", "180\n");
    }

    // 6b. Aftermarket / missing sysfs fallback uses consistent decimal year/month (21, 4).
    {
        SysfsPaths emptyPaths;
        emptyPaths.lcdPanelDir = (tmp / "missing_lcd").string();
        emptyPaths.mdnieDir = (tmp / "missing_mdnie").string();
        emptyPaths.backlightDir = (tmp / "missing_bl").string();
        emptyPaths.drmDir = (tmp / "missing_drm").string();
        DisplayPanelCore fallbackCore(emptyPaths);
        std::vector<int32_t> pidOut(5, -1);
        CHECK(fallbackCore.getDisplayPanelFeatureValue(FeatureId::PANEL_ID, &pidOut) == 0);
        CHECK(pidOut[0] == 0x80 && pidOut[1] == 0x00 && pidOut[2] == 0x0a);
        CHECK(pidOut[3] == 21 && pidOut[4] == 4);
    }

    // 7. AOD, Game Eye Care, Reduce White Point.
    {
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::AOD, {2}) == 0);
        CHECK(readFile(tmp / "lcd/alpm") == "2");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::AOD, {-1}) == -1);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::AOD, {9}) == -1);

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::GAME_EYE_CARE, {1}) == 0);
        CHECK(readFile(tmp / "mdnie/night_mode") == "1 4");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::GAME_EYE_CARE, {0}) == 0);
        CHECK(readFile(tmp / "mdnie/night_mode") == "0 0");

        CHECK(core.setDisplayPanelFeatureValue(FeatureId::REDUCE_WHITE_POINT, {50}) == 0);
        CHECK(readFile(tmp / "mdnie/whiteRGB") == "-100 -100 -100");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::REDUCE_WHITE_POINT, {0}) == 0);
        CHECK(readFile(tmp / "mdnie/whiteRGB") == "0 0 0");
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::REDUCE_WHITE_POINT, {101}) == -1);
    }

    // 8. All 7 getDisplayPanelInfo string queries + invalid rejection.
    {
        std::vector<std::string> info;
        CHECK(core.getDisplayPanelInfo(FeatureId::PANEL_INFO, &info) == 0 && info.size() == 1);
        CHECK(info[0].find("SDC_80000a") != std::string::npos);
        CHECK(info[0].find("20210414") != std::string::npos);

        CHECK(core.getDisplayPanelInfo(FeatureId::SERIAL_NUMBER, &info) == 0 &&
              info.size() == 1 && info[0] == "a40e150e021e0b0beb0c99");
        CHECK(core.getDisplayPanelInfo(FeatureId::PANEL_NAME, &info) == 0 &&
              info.size() == 1 && info[0] == "SDC_80000a");
        CHECK(core.getDisplayPanelInfo(FeatureId::PANEL_BTBSN, &info) == 0 &&
              info.size() == 1 && info[0] == "011110c99A2YD1C1309A2YD1C");
        CHECK(core.getDisplayPanelInfo(FeatureId::DEMURA_PLATFORM, &info) == 0 &&
              info.size() == 1 && info[0] == "SM7325");
        CHECK(core.getDisplayPanelInfo(FeatureId::DEMURA_MANUFACTURE_INFO, &info) == 0 &&
              info.size() == 1 && info[0] == "20210414");
        CHECK(core.getDisplayPanelInfo(FeatureId::BRIGHTNESS_TIME, &info) == 0 &&
              info.size() == 1 && info[0] == "0");

        CHECK(core.getDisplayPanelInfo(0, &info) == -1 && info.empty());
        CHECK(core.getDisplayPanelInfo(FeatureId::SEED, &info) == -1 && info.empty());
        CHECK(core.getDisplayPanelInfo((1 << 12) | FeatureId::PANEL_INFO, &info) == -1);
    }

    // 9. Donor-valid cached no-op feature round-trip (e.g., PWM_TURBO, DIM_ALPHA, DIM_DC_ALPHA).
    {
        std::vector<int32_t> out(1, 0);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::DIM_ALPHA, {300}) == 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::DIM_ALPHA, &out) == 0 && out[0] == 255);
        CHECK(core.setDisplayPanelFeatureValue(FeatureId::PWM_TURBO, {1}) == 0);
        CHECK(core.getDisplayPanelFeatureValue(FeatureId::PWM_TURBO, &out) == 0 && out[0] == 1);
    }

    fs::remove_all(tmp);
    std::cout << "core_test: " << gPassed << " passed, " << gFailed << " failed\n";
    return gFailed == 0 ? 0 : 1;
}
