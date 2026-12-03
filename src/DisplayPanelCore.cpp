#include "DisplayPanelCore.h"
#include "SysfsIo.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace oplus_displaypanel {

namespace {

constexpr int32_t kDefaultMaxBrightness = 486;
constexpr int32_t kDefaultPanelBpp = 24;
constexpr int32_t kDefaultPanelTypeAmoled = 1;
constexpr int32_t kDefaultRefreshHz = 120;

std::string joinPath(const std::string& dir, const char* leaf) {
    if (dir.empty()) {
        return leaf;
    }
    if (dir.back() == '/') {
        return dir + leaf;
    }
    return dir + "/" + leaf;
}

}  // namespace

DisplayPanelCore::DisplayPanelCore(SysfsPaths paths)
    : paths_(std::move(paths)) {}

bool DisplayPanelCore::isSupportedGetFeature(uint32_t dpId) {
    switch (dpId) {
        case FeatureId::POWER_VDDI:
        case FeatureId::POWER_VDDR:
        case FeatureId::POWER_VGATE:
        case FeatureId::SEED:
        case FeatureId::PANEL_ID:
        case FeatureId::FFL:
        case FeatureId::AOD:
        case FeatureId::MAX_BRIGHTNESS:
        case FeatureId::CCD_CHECK:
        case FeatureId::HBM:
        case FeatureId::DIM_ALPHA:
        case FeatureId::DIM_DC_ALPHA:
        case FeatureId::DUMP_INFO:
        case FeatureId::PANEL_DSC:
        case FeatureId::POWER_STATUS:
        case FeatureId::SAU_CLOSEBL:
        case FeatureId::PANEL_REG:
        case FeatureId::DIMLAY_HBM:
        case FeatureId::DIMLAYER_BL_EN:
        case FeatureId::PANEL_BLANK:
        case FeatureId::SPR:
        case FeatureId::ROUND_CORNER:
        case FeatureId::DOC:
        case FeatureId::FPPRESS:
        case FeatureId::OBRIGHTNESS:
        case FeatureId::MAX_BRIGHTNESS_ALT:
        case FeatureId::ROUND_CORNER_EXT:
        case FeatureId::LCD_MAX_BRIGHTNESS:
        case FeatureId::PANEL_STAGE:
        case FeatureId::KERNEL_LOG_LEVEL:
        case FeatureId::HWC_LOG_ENABLE:
        case FeatureId::KERNEL_LOG_SWITCH:
        case FeatureId::PQ_TRIGGER:
        case FeatureId::PANEL_BPP:
        case FeatureId::SOFT_IRIS_COLOR:
        case FeatureId::CWB_POST_PROCESS:
        case FeatureId::DP_DISPLAY_SUPPORT:
        case FeatureId::CABC_STATUS:
        case FeatureId::DRE_STATUS:
        case FeatureId::VIDEO_MODE:
        case FeatureId::DYNAMIC_TE:
        case FeatureId::ULTRA_LOW_POWER_AOD:
        case FeatureId::IRIS_LOOPBACK_STATUS:
        case FeatureId::PWM_TURBO:
        case FeatureId::PWM_TURBO_90HZ:
        case FeatureId::PWM_PULSE:
        case FeatureId::NOOP_209:
        case FeatureId::FP_TYPE:
        case FeatureId::CWB_SUPPORT_STATUS:
        case FeatureId::FAKE_AOD:
        case FeatureId::PANEL_TYPE:
        case FeatureId::HBM_MAX:
        case FeatureId::LONGRUI_AOD:
        case FeatureId::MIPI_ERR_CHECK:
        case FeatureId::ESD_STATUS:
        case FeatureId::CRC_CHECK:
        case FeatureId::UIR_ENABLE:
        case FeatureId::UIR_MODE:
        case FeatureId::GAME_EYE_CARE:
        case FeatureId::ADFR2MINFPS_STATE:
        case FeatureId::DDIC_SCALEUP_STA:
        case FeatureId::DEMURA_FEATURE:
        case FeatureId::DEMURA_INIT:
        case FeatureId::DEMURA_STATE:
        case FeatureId::DEMURA_CONFIG:
        case FeatureId::DEMURA_BINS_NULL:
        case FeatureId::AEEV_FATAL_UNDERRUN:
        case FeatureId::NORMAL_MAXBRIGHTNESS:
        case FeatureId::REDUCE_WHITE_POINT:
        case FeatureId::IGNORE_MODE:
        case FeatureId::CWB_RGB_VALUE:
        case FeatureId::DYNAMIC_FLOAT_TE:
        case FeatureId::PCD_READ:
        case FeatureId::PULSE_STATE:
        case FeatureId::LGD_GET:
            return true;
        default:
            return false;
    }
}

bool DisplayPanelCore::isSupportedSetFeature(uint32_t dpId) {
    switch (dpId) {
        case FeatureId::POWER_VDDI:
        case FeatureId::POWER_VDDR:
        case FeatureId::POWER_VGATE:
        case FeatureId::SEED:
        case FeatureId::FFL:
        case FeatureId::AOD:
        case FeatureId::MAX_BRIGHTNESS:
        case FeatureId::HBM:
        case FeatureId::DIM_ALPHA:
        case FeatureId::DIM_DC_ALPHA:
        case FeatureId::AUDIO_READY:
        case FeatureId::POWER_STATUS:
        case FeatureId::REGULATOR_CONTROL:
        case FeatureId::SAU_CLOSEBL:
        case FeatureId::PANEL_REG:
        case FeatureId::DIMLAY_HBM:
        case FeatureId::DIMLAYER_BL_EN:
        case FeatureId::PANEL_BLANK:
        case FeatureId::SPR:
        case FeatureId::ROUND_CORNER:
        case FeatureId::DOC:
        case FeatureId::FPPRESS:
        case FeatureId::OBRIGHTNESS:
        case FeatureId::ROUND_CORNER_EXT:
        case FeatureId::PQMODE_STATUS:
        case FeatureId::KERNEL_LOG_LEVEL:
        case FeatureId::HWC_LOG_ENABLE:
        case FeatureId::KERNEL_LOG_SWITCH:
        case FeatureId::PQ_TRIGGER:
        case FeatureId::SVI_ACTION:
        case FeatureId::AD_OR_LTM:
        case FeatureId::APOLLO_BL:
        case FeatureId::CWB_POST_PROCESS:
        case FeatureId::CABC_STATUS:
        case FeatureId::DRE_STATUS:
        case FeatureId::CWB_ENABLE:
        case FeatureId::AOD_AREA:
        case FeatureId::VIDEO_MODE:
        case FeatureId::DYNAMIC_TE:
        case FeatureId::ULTRA_LOW_POWER_AOD:
        case FeatureId::DC_REAL_BRIGHTNESS:
        case FeatureId::PWM_TURBO:
        case FeatureId::PWM_PULSE:
        case FeatureId::NOOP_209:
        case FeatureId::SHUTDOWN_FLAG:
        case FeatureId::FP_TYPE:
        case FeatureId::FAKE_AOD:
        case FeatureId::HWC_FRAME_DUMP:
        case FeatureId::HBM_MAX:
        case FeatureId::LONGRUI_AOD:
        case FeatureId::MIPI_ERR_CHECK:
        case FeatureId::COMPENSATE:
        case FeatureId::DCC_MONTH:
        case FeatureId::ESD_STATUS:
        case FeatureId::CRC_CHECK:
        case FeatureId::FOSS_PARAM:
        case FeatureId::UIR_ENABLE:
        case FeatureId::UIR_MODE:
        case FeatureId::GAME_EYE_CARE:
        case FeatureId::ADFR2MINFPS_ENABLE:
        case FeatureId::RUS_UPDATE:
        case FeatureId::DDIC_SCALEUP_STA:
        case FeatureId::DEMURA_GAIN:
        case FeatureId::DEMURA_FEATURE:
        case FeatureId::DEMURA_INIT:
        case FeatureId::DEMURA_STATE:
        case FeatureId::DEMURA_CONFIG:
        case FeatureId::DEMURA_BINS_NULL:
        case FeatureId::AUTO_BRIGHTNESS:
        case FeatureId::AEEV_FATAL_UNDERRUN:
        case FeatureId::NORMAL_MAXBRIGHTNESS:
        case FeatureId::REDUCE_WHITE_POINT:
        case FeatureId::DMR_ENABLE:
        case FeatureId::NOOP_253:
        case FeatureId::FCDMRSN:
        case FeatureId::DSR_STATE:
        case FeatureId::DYNAMIC_FLOAT_TE:
        case FeatureId::PRINT_XLOG:
        case FeatureId::PCD_READ:
        case FeatureId::PULSE_STATE:
        case FeatureId::LGD_SET:
            return true;
        default:
            return false;
    }
}

bool DisplayPanelCore::isSupportedInfoFeature(uint32_t dpId) {
    switch (dpId) {
        case FeatureId::PANEL_INFO:
        case FeatureId::SERIAL_NUMBER:
        case FeatureId::PANEL_NAME:
        case FeatureId::PANEL_BTBSN:
        case FeatureId::DEMURA_PLATFORM:
        case FeatureId::DEMURA_MANUFACTURE_INFO:
        case FeatureId::BRIGHTNESS_TIME:
            return true;
        default:
            return false;
    }
}

int32_t DisplayPanelCore::mapOplusSeedToMdnieMode(int32_t oplusSeed) {
    // Samsung A52s mDNIe modes (verified in SemMdnieManagerService.java):
    //   0 = Dynamic, 1 = Standard (AMOLED Cinema), 2 = Natural (AMOLED Photo),
    //   3 = Movie (sRGB), 4 = Auto (Vivid)
    // ColorOS 17 OplusFeatureColorMode & donor SetDisplayPanelSeed also send
    // 100..139 (e.g. WCG3_SRGB/P3 "102", loading-effect 100..103, 110..132).
    if (oplusSeed >= 100) {
        switch (oplusSeed % 10) {
            case 0: return 4;  // P3 / Loading Vivid -> Auto/Vivid
            case 1: return 2;  // sRGB / Gentle -> Natural
            case 2: return 4;  // WCG3 Native/Vivid -> Auto/Vivid
            case 3: return 1;  // Cinema / Brilliant -> Standard/Cinema
            default: return 4;
        }
    }
    switch (oplusSeed) {
        case 0: return 4;  // Vivid / P3 -> Auto/Vivid
        case 1: return 2;  // Gentle / sRGB -> Natural
        case 2: return 2;  // Natural -> Natural
        case 3: return 1;  // Cinematic -> Standard/Cinema
        case 4: return 0;  // Brilliant -> Dynamic
        default: return 4;
    }
}

int32_t DisplayPanelCore::mapMdnieModeStringToOplusSeed(const std::string& modeStr) {
    if (modeStr.find("DYNAMIC") != std::string::npos) return 4;
    if (modeStr.find("STANDARD") != std::string::npos) return 3;
    if (modeStr.find("NATURAL") != std::string::npos) return 2;
    if (modeStr.find("MOVIE") != std::string::npos) return 1;
    return 0;  // AUTO_MODE -> Vivid (0)
}

int32_t DisplayPanelCore::mapOplusAodToAlpm(int32_t oplusAod) {
    // Samsung /sys/class/lcd/panel/alpm accepts 0 (off), 1 (HLPM/LPM low), 2 (high/normal).
    if (oplusAod <= 0) return 0;
    if (oplusAod == 1) return 1;
    return 2;
}

std::string DisplayPanelCore::mapReduceWhitePointToWhiteRgb(int32_t level) {
    // Samsung /sys/class/mdnie/mdnie/whiteRGB accepts "<r> <g> <b>" each in [-250..0].
    int32_t clamped = std::clamp(level, 0, 100);
    int32_t offset = -(clamped * 2);  // 0 -> 0, 100 -> -200 (safe within [-250..0])
    char buf[48];
    std::snprintf(buf, sizeof(buf), "%d %d %d", offset, offset, offset);
    return std::string(buf);
}

bool DisplayPanelCore::isPanelOnLocked() const {
    std::string dpms;
    if (readSysfsString(joinPath(paths_.drmDir, "dpms"), &dpms) == 0) {
        if (dpms == "On") {
            return true;
        }
        if (dpms == "Off") {
            return false;
        }
    }
    std::string ab;
    int32_t val = 0;
    if (readSysfsString(joinPath(paths_.backlightDir, "actual_brightness"), &ab) == 0 &&
        parseStrictInt(ab, &val)) {
        return val > 0;
    }
    return false;
}

int32_t DisplayPanelCore::readMaxBrightnessLocked() const {
    std::string raw;
    int32_t val = 0;
    if (readSysfsString(joinPath(paths_.backlightDir, "max_brightness"), &raw) == 0 &&
        parseStrictInt(raw, &val) && val > 0) {
        return val;
    }
    return kDefaultMaxBrightness;
}

int32_t DisplayPanelCore::readActualBrightnessLocked() const {
    std::string raw;
    int32_t val = 0;
    if (readSysfsString(joinPath(paths_.backlightDir, "actual_brightness"), &raw) == 0 &&
        parseStrictInt(raw, &val) && val >= 0) {
        if (val > 0 || !isPanelOnLocked()) {
            return val;
        }
    }
    if (readSysfsString(joinPath(paths_.backlightDir, "brightness"), &raw) == 0 &&
        parseStrictInt(raw, &val) && val >= 0) {
        return val;
    }
    return 0;
}

void DisplayPanelCore::applyEffectiveMaskBrightnessLocked() {
    if (!isPanelOnLocked()) {
        // Samsung S6E3FC3 panel returns -EIO on mask_brightness while dpms is Off.
        return;
    }
    const bool wantMask = (fpPress_ != 0) || (dimlayHbm_ != 0) || (hbmMode_ > 0);
    const int32_t target = wantMask ? readMaxBrightnessLocked() : 0;
    (void)writeSysfsString(joinPath(paths_.lcdPanelDir, "mask_brightness"),
                           std::to_string(target));
}

std::string DisplayPanelCore::extractDigitsDate(const std::string& raw) const {
    // Samsung manufacture_date reads "manufacture date : 20210414" -> extract "20210414".
    std::string digits;
    for (char c : raw) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            digits.push_back(c);
        }
    }
    if (digits.size() >= 8) {
        return digits.substr(digits.size() - 8);
    }
    return digits.empty() ? "20210414" : digits;
}

int32_t DisplayPanelCore::getDisplayPanelFeatureValue(int32_t rawFeatureId,
                                                      std::vector<int32_t>* outValues) {
    if (!outValues) {
        return -1;
    }
    const size_t reqLen = outValues->size();
    const uint32_t uId = static_cast<uint32_t>(rawFeatureId);
    const uint32_t dpId = uId & 0xFFFu;
    const uint32_t dispId = (uId >> 12) & 0xFFFFFu;

    auto padResult = [&](const std::vector<int32_t>& vals) {
        if (reqLen == 0) {
            *outValues = vals;
            return;
        }
        // Preserve exact Java requested array length (Parcel.readIntArray throws
        // RuntimeException("bad array lengths") on any mismatch). Match donor
        // DisplayPanelFeature::getDisplayPanelFeatureValue padding sentinel (-1).
        outValues->assign(reqLen, -1);
        const size_t copyCount = std::min(reqLen, vals.size());
        for (size_t i = 0; i < copyCount; ++i) {
            (*outValues)[i] = vals[i];
        }
    };

    if (dpId == 0 || dispId != 0) {
        padResult({});
        return -1;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<int32_t> vals;
    int32_t rc = getFeatureValuesLocked(dpId, &vals);
    padResult(vals);
    return rc;
}

int32_t DisplayPanelCore::getFeatureValuesLocked(uint32_t dpId,
                                                 std::vector<int32_t>* vals) {
    vals->clear();
    if (!isSupportedGetFeature(dpId)) {
        return -1;
    }

    switch (dpId) {
        case FeatureId::SEED: {
            if (!seedInitialized_) {
                std::string modeStr;
                if (readSysfsString(joinPath(paths_.mdnieDir, "mode"), &modeStr) == 0) {
                    seedMode_ = mapMdnieModeStringToOplusSeed(modeStr);
                }
                seedInitialized_ = true;
            }
            vals->push_back(seedMode_);
            return 0;
        }

        case FeatureId::PANEL_ID: {
            // Parse Samsung /sys/class/lcd/panel/window_type ("80 00 0a") + mfg year/month.
            int32_t da = 0x80, db = 0x00, dc = 0x0a;
            std::string wt;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "window_type"), &wt) == 0) {
                unsigned int b0 = 0, b1 = 0, b2 = 0;
                if (std::sscanf(wt.c_str(), "%x %x %x", &b0, &b1, &b2) == 3) {
                    da = static_cast<int32_t>(b0 & 0xFFu);
                    db = static_cast<int32_t>(b1 & 0xFFu);
                    dc = static_cast<int32_t>(b2 & 0xFFu);
                }
            }
            int32_t yr = 21, mo = 4;
            std::string mfgRaw;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "manufacture_date"), &mfgRaw) == 0) {
                std::string d = extractDigitsDate(mfgRaw);
                if (d.size() == 8) {
                    yr = std::atoi(d.substr(2, 2).c_str());
                    mo = std::atoi(d.substr(4, 2).c_str());
                }
            }
            vals->push_back(da);
            vals->push_back(db);
            vals->push_back(dc);
            vals->push_back(yr);
            vals->push_back(mo);
            return 0;
        }

        case FeatureId::AOD: {
            std::string raw;
            int32_t v = aodMode_;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "alpm"), &raw) == 0 &&
                parseFirstInt(raw, &v)) {
                vals->push_back(v);
            } else {
                vals->push_back(aodMode_);
            }
            return 0;
        }

        case FeatureId::MAX_BRIGHTNESS:
        case FeatureId::MAX_BRIGHTNESS_ALT:
        case FeatureId::LCD_MAX_BRIGHTNESS:
        case FeatureId::NORMAL_MAXBRIGHTNESS:
        case FeatureId::HBM_MAX: {
            vals->push_back(readMaxBrightnessLocked());
            return 0;
        }

        case FeatureId::CCD_CHECK: {
            std::string raw;
            int32_t v = 0;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "ccd_state"), &raw) == 0 &&
                !raw.empty()) {
                (void)parseFirstInt(raw, &v);
            }
            vals->push_back(v);
            return 0;
        }

        case FeatureId::HBM: {
            // Return tracked global HBM state directly; actual_mask_brightness is
            // shared with FOD (fpPress_/dimlayHbm_) and must not spoof HBM=1.
            vals->push_back(hbmMode_);
            return 0;
        }

        case FeatureId::POWER_STATUS: {
            // ColorOS convention: 2 = ON, 0 = OFF.
            vals->push_back(isPanelOnLocked() ? 2 : 0);
            return 0;
        }

        case FeatureId::DIMLAY_HBM:
            vals->push_back(dimlayHbm_);
            return 0;

        case FeatureId::DIMLAYER_BL_EN:
            vals->push_back(dimlayerBlEn_);
            return 0;

        case FeatureId::PANEL_BLANK:
            vals->push_back(isPanelOnLocked() ? 0 : 1);
            return 0;

        case FeatureId::ROUND_CORNER:
        case FeatureId::ROUND_CORNER_EXT: {
            auto it = cachedValues_.find(dpId);
            vals->push_back((it != cachedValues_.end() && !it->second.empty()) ? it->second[0] : 1);
            return 0;
        }

        case FeatureId::FPPRESS:
            vals->push_back(fpPress_);
            return 0;

        case FeatureId::OBRIGHTNESS:
            vals->push_back(readActualBrightnessLocked());
            return 0;

        case FeatureId::PANEL_BPP:
            vals->push_back(kDefaultPanelBpp);
            return 0;

        case FeatureId::CABC_STATUS: {
            std::string raw;
            int32_t v = 0;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "power_reduce"), &raw) == 0 &&
                parseFirstInt(raw, &v)) {
                vals->push_back(v);
            } else {
                vals->push_back(0);
            }
            return 0;
        }

        case FeatureId::FP_TYPE:
            vals->push_back(fpType_);
            return 0;

        case FeatureId::CWB_SUPPORT_STATUS:
        case FeatureId::DP_DISPLAY_SUPPORT:
        case FeatureId::IRIS_LOOPBACK_STATUS:
            vals->push_back(0);
            return 0;

        case FeatureId::PANEL_TYPE:
            vals->push_back(kDefaultPanelTypeAmoled);
            return 0;

        case FeatureId::ESD_STATUS: {
            std::string conn;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "conn_det"), &conn) == 0) {
                vals->push_back(conn == "connected" ? 0 : 1);
            } else {
                vals->push_back(0);
            }
            return 0;
        }

        case FeatureId::GAME_EYE_CARE:
            vals->push_back(gameEyeCare_);
            return 0;

        case FeatureId::ADFR2MINFPS_STATE: {
            std::string vrr;
            int32_t hz = kDefaultRefreshHz;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "vrr"), &vrr) == 0 &&
                parseFirstInt(vrr, &hz) && hz > 0) {
                vals->push_back(hz);
            } else {
                vals->push_back(kDefaultRefreshHz);
            }
            return 0;
        }

        case FeatureId::REDUCE_WHITE_POINT:
            vals->push_back(reduceWhitePoint_);
            return 0;

        default: {
            auto it = cachedValues_.find(dpId);
            if (it != cachedValues_.end() && !it->second.empty()) {
                *vals = it->second;
            } else {
                vals->push_back(0);
            }
            return 0;
        }
    }
}

int32_t DisplayPanelCore::setDisplayPanelFeatureValue(int32_t rawFeatureId,
                                                      const std::vector<int32_t>& inValues) {
    const uint32_t uId = static_cast<uint32_t>(rawFeatureId);
    const uint32_t dpId = uId & 0xFFFu;
    const uint32_t dispId = (uId >> 12) & 0xFFFFFu;

    if (dpId == 0 || dispId != 0 || inValues.empty()) {
        return -1;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    return setFeatureValuesLocked(dpId, inValues);
}

int32_t DisplayPanelCore::setFeatureValuesLocked(uint32_t dpId,
                                                 const std::vector<int32_t>& inValues) {
    if (!isSupportedSetFeature(dpId)) {
        return -1;
    }

    const int32_t v0 = inValues[0];
    switch (dpId) {
        case FeatureId::SEED: {
            const bool validSeed = (v0 >= 0 && v0 <= 16) || (v0 >= 100 && v0 <= 139);
            if (!validSeed) {
                return -1;
            }
            seedMode_ = v0;
            seedInitialized_ = true;
            if (isPanelOnLocked()) {
                const int32_t mdnieMode = mapOplusSeedToMdnieMode(v0);
                (void)writeSysfsString(joinPath(paths_.mdnieDir, "mode"),
                                       std::to_string(mdnieMode));
            }
            return 0;
        }

        case FeatureId::AOD: {
            if (v0 < 0 || v0 > 5) {
                return -1;
            }
            aodMode_ = v0;
            const int32_t alpm = mapOplusAodToAlpm(v0);
            (void)writeSysfsString(joinPath(paths_.lcdPanelDir, "alpm"),
                                   std::to_string(alpm));
            return 0;
        }

        case FeatureId::HBM: {
            if (v0 < 0) {
                return -1;
            }
            hbmMode_ = v0;
            if (isPanelOnLocked()) {
                (void)writeSysfsString(joinPath(paths_.mdnieDir, "outdoor"),
                                       v0 > 0 ? "1" : "0");
            }
            applyEffectiveMaskBrightnessLocked();
            return 0;
        }

        case FeatureId::DIM_ALPHA: {
            cachedValues_[dpId] = {std::clamp(v0, 0, 255)};
            return 0;
        }

        case FeatureId::DIMLAY_HBM: {
            dimlayHbm_ = (v0 != 0) ? 1 : 0;
            applyEffectiveMaskBrightnessLocked();
            return 0;
        }

        case FeatureId::DIMLAYER_BL_EN: {
            dimlayerBlEn_ = (v0 != 0) ? 1 : 0;
            return 0;
        }

        case FeatureId::FPPRESS: {
            fpPress_ = (v0 != 0) ? 1 : 0;
            applyEffectiveMaskBrightnessLocked();
            return 0;
        }

        case FeatureId::OBRIGHTNESS: {
            if (v0 < 0) {
                return -1;
            }
            const int32_t maxB = readMaxBrightnessLocked();
            const int32_t clamped = std::clamp(v0, 0, maxB);
            (void)writeSysfsString(joinPath(paths_.backlightDir, "brightness"),
                                   std::to_string(clamped));
            cachedValues_[dpId] = {clamped};
            return 0;
        }

        case FeatureId::CABC_STATUS: {
            const int32_t acl = (v0 != 0) ? 1 : 0;
            (void)writeSysfsString(joinPath(paths_.lcdPanelDir, "power_reduce"),
                                   std::to_string(acl));
            cachedValues_[dpId] = {acl};
            return 0;
        }

        case FeatureId::FP_TYPE: {
            fpType_ = v0;
            return 0;
        }

        case FeatureId::GAME_EYE_CARE: {
            gameEyeCare_ = (v0 != 0) ? 1 : 0;
            if (isPanelOnLocked()) {
                (void)writeSysfsString(joinPath(paths_.mdnieDir, "night_mode"),
                                       gameEyeCare_ ? "1 4" : "0 0");
            }
            return 0;
        }

        case FeatureId::REDUCE_WHITE_POINT: {
            if (v0 < 0 || v0 > 100) {
                return -1;
            }
            reduceWhitePoint_ = v0;
            if (isPanelOnLocked()) {
                (void)writeSysfsString(joinPath(paths_.mdnieDir, "whiteRGB"),
                                       mapReduceWhitePointToWhiteRgb(v0));
            }
            return 0;
        }

        default: {
            // Donor OPlus-only / SM8750-only features: cache cleanly and return 0
            // without touching nonexistent /dev/oplus_display or /sys/kernel/oplus_display.
            cachedValues_[dpId] = inValues;
            return 0;
        }
    }
}

int32_t DisplayPanelCore::getDisplayPanelInfo(int32_t rawFeatureId,
                                              std::vector<std::string>* outInfo) {
    if (!outInfo) {
        return -1;
    }
    outInfo->clear();

    const uint32_t uId = static_cast<uint32_t>(rawFeatureId);
    const uint32_t dpId = uId & 0xFFFu;
    const uint32_t dispId = (uId >> 12) & 0xFFFFFu;
    if (dpId == 0 || dispId != 0 || !isSupportedInfoFeature(dpId)) {
        return -1;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    switch (dpId) {
        case FeatureId::PANEL_INFO: {
            std::string lcdType = "SDC_80000a";
            (void)readSysfsString(joinPath(paths_.lcdPanelDir, "lcd_type"), &lcdType);
            if (lcdType.empty()) lcdType = "SDC_80000a";

            std::string mfgRaw;
            std::string mfgDate = "20210414";
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "manufacture_date"), &mfgRaw) == 0) {
                mfgDate = extractDigitsDate(mfgRaw);
            }
            outInfo->push_back("Samsung " + lcdType + " S6E3FC3 1080x2400 120Hz mfg=" + mfgDate);
            return 0;
        }

        case FeatureId::SERIAL_NUMBER: {
            std::string serial;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "cell_id"), &serial) != 0 ||
                serial.empty()) {
                (void)readSysfsString(joinPath(paths_.lcdPanelDir, "octa_id"), &serial);
            }
            if (serial.empty()) {
                serial = "0000000000000000";
            }
            outInfo->push_back(serial);
            return 0;
        }

        case FeatureId::PANEL_NAME: {
            std::string lcdType;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "lcd_type"), &lcdType) != 0 ||
                lcdType.empty()) {
                lcdType = "SDC_80000a";
            }
            outInfo->push_back(lcdType);
            return 0;
        }

        case FeatureId::PANEL_BTBSN: {
            std::string octa;
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "octa_id"), &octa) != 0 ||
                octa.empty()) {
                octa = "0000000000000000";
            }
            outInfo->push_back(octa);
            return 0;
        }

        case FeatureId::DEMURA_PLATFORM:
            outInfo->push_back("SM7325");
            return 0;

        case FeatureId::DEMURA_MANUFACTURE_INFO: {
            std::string mfgRaw;
            std::string mfgDate = "20210414";
            if (readSysfsString(joinPath(paths_.lcdPanelDir, "manufacture_date"), &mfgRaw) == 0) {
                mfgDate = extractDigitsDate(mfgRaw);
            }
            outInfo->push_back(mfgDate);
            return 0;
        }

        case FeatureId::BRIGHTNESS_TIME:
            outInfo->push_back("0");
            return 0;

        default:
            return -1;
    }
}

}  // namespace oplus_displaypanel
