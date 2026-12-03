// On-device ARM64 verification probe for IDisplayPanelFeature V1.
// Runs in-process against DisplayPanelFeatureService over real libbinder_ndk
// (or --live against the registered ServiceManager instance) without mutating
// live display hardware state.
#include <aidl/vendor/oplus/hardware/displaypanelfeature/IDisplayPanelFeature.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

#include "DisplayPanelFeatureService.h"

using aidl::vendor::oplus::hardware::displaypanelfeature::DisplayPanelFeatureService;
using aidl::vendor::oplus::hardware::displaypanelfeature::IDisplayPanelFeature;
using namespace oplus_displaypanel;

static int gPass = 0;
static int gFail = 0;

static void check(bool ok, const char* name) {
    if (ok) {
        ++gPass;
        std::printf("PASS  %s\n", name);
    } else {
        ++gFail;
        std::printf("FAIL  %s\n", name);
    }
}

int main(int argc, char** argv) {
    bool live = (argc > 1 && std::strcmp(argv[1], "--live") == 0);

    std::shared_ptr<IDisplayPanelFeature> svc;
    std::shared_ptr<DisplayPanelFeatureService> localImpl;

    if (live) {
        const std::string inst = std::string(IDisplayPanelFeature::descriptor) + "/default";
        ndk::SpAIBinder binder(AServiceManager_checkService(inst.c_str()));
        svc = IDisplayPanelFeature::fromBinder(binder);
        check(svc != nullptr, "AServiceManager_checkService(IDisplayPanelFeature/default)");
    } else {
        ABinderProcess_setThreadPoolMaxThreadCount(2);
        ABinderProcess_startThreadPool();
        localImpl = ndk::SharedRefBase::make<DisplayPanelFeatureService>();
        ndk::SpAIBinder binder = localImpl->asBinder();
        svc = IDisplayPanelFeature::fromBinder(binder);
        check(svc != nullptr, "local DisplayPanelFeatureService binder creation");
    }

    if (!svc) {
        std::printf("SUMMARY: %d passed, %d failed\n", gPass, gFail);
        return 1;
    }

    int32_t ver = 0;
    auto st = svc->getInterfaceVersion(&ver);
    check(st.isOk() && ver == 1, "getInterfaceVersion == 1");

    std::string hash;
    st = svc->getInterfaceHash(&hash);
    check(st.isOk() && hash == "39afca22ac77253421ad681eeb2bae0c6ff62c13",
          "getInterfaceHash == 39afca22ac77253421ad681eeb2bae0c6ff62c13");

    // Read-only live A52s panel telemetry probes (zero hardware mutation).
    int32_t ret = -1;
    std::vector<int32_t> panelId(5, 0);
    st = svc->getDisplayPanelFeatureValue(FeatureId::PANEL_ID, &panelId, &ret);
    check(st.isOk() && ret == 0 && panelId.size() == 5 && panelId[0] == 0x80 && panelId[2] == 0x0a,
          "getDisplayPanelFeatureValue(PANEL_ID=5) -> 0x80,0x00,0x0a (SDC_80000a)");

    std::vector<int32_t> val(1, -1);
    st = svc->getDisplayPanelFeatureValue(FeatureId::MAX_BRIGHTNESS, &val, &ret);
    check(st.isOk() && ret == 0 && val.size() == 1 && val[0] == 486,
          "getDisplayPanelFeatureValue(MAX_BRIGHTNESS=8) == 486");

    st = svc->getDisplayPanelFeatureValue(FeatureId::FP_TYPE, &val, &ret);
    check(st.isOk() && ret == 0 && val.size() == 1 && val[0] == FeatureId::FP_TYPE_HW_DIMLAYER,
          "getDisplayPanelFeatureValue(FP_TYPE=211) == 0x4 (BIT_HW_DIMLAYER)");

    st = svc->getDisplayPanelFeatureValue(FeatureId::PANEL_BPP, &val, &ret);
    check(st.isOk() && ret == 0 && val[0] == 24, "getDisplayPanelFeatureValue(PANEL_BPP=69) == 24");

    st = svc->getDisplayPanelFeatureValue(FeatureId::PANEL_TYPE, &val, &ret);
    check(st.isOk() && ret == 0 && val[0] == 1, "getDisplayPanelFeatureValue(PANEL_TYPE=214) == 1");

    st = svc->getDisplayPanelFeatureValue(FeatureId::ESD_STATUS, &val, &ret);
    check(st.isOk() && ret == 0 && val[0] == 0, "getDisplayPanelFeatureValue(ESD_STATUS=221) == 0 (connected)");

    st = svc->getDisplayPanelFeatureValue(FeatureId::ADFR2MINFPS_STATE, &val, &ret);
    check(st.isOk() && ret == 0 && (val[0] == 60 || val[0] == 120),
          "getDisplayPanelFeatureValue(ADFR2MINFPS_STATE=233) in {60,120}");

    st = svc->getDisplayPanelFeatureValue(FeatureId::SEED, &val, &ret);
    check(st.isOk() && ret == 0 && val[0] >= 0 && val[0] <= 4,
          "getDisplayPanelFeatureValue(SEED=4) valid");

    st = svc->getDisplayPanelFeatureValue(FeatureId::CABC_STATUS, &val, &ret);
    check(st.isOk() && ret == 0 && (val[0] == 0 || val[0] == 1),
          "getDisplayPanelFeatureValue(CABC_STATUS=184) in {0,1}");

    // getDisplayPanelInfo probes (all 7 donor info IDs).
    std::vector<std::string> info;
    st = svc->getDisplayPanelInfo(FeatureId::PANEL_INFO, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && info[0].find("SDC_80000a") != std::string::npos,
          "getDisplayPanelInfo(PANEL_INFO=9) contains SDC_80000a");

    st = svc->getDisplayPanelInfo(FeatureId::SERIAL_NUMBER, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && !info[0].empty(),
          "getDisplayPanelInfo(SERIAL_NUMBER=11) non-empty cell_id");

    st = svc->getDisplayPanelInfo(FeatureId::PANEL_NAME, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && info[0] == "SDC_80000a",
          "getDisplayPanelInfo(PANEL_NAME=70) == SDC_80000a");

    st = svc->getDisplayPanelInfo(FeatureId::PANEL_BTBSN, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && !info[0].empty(),
          "getDisplayPanelInfo(PANEL_BTBSN=229) non-empty octa_id");

    st = svc->getDisplayPanelInfo(FeatureId::DEMURA_PLATFORM, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && info[0] == "SM7325",
          "getDisplayPanelInfo(DEMURA_PLATFORM=238) == SM7325");

    st = svc->getDisplayPanelInfo(FeatureId::DEMURA_MANUFACTURE_INFO, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && info[0] == "20210414",
          "getDisplayPanelInfo(DEMURA_MANUFACTURE_INFO=244) == 20210414");

    st = svc->getDisplayPanelInfo(FeatureId::BRIGHTNESS_TIME, &info, &ret);
    check(st.isOk() && ret == 0 && info.size() == 1 && info[0] == "0",
          "getDisplayPanelInfo(BRIGHTNESS_TIME=251) == 0");

    // Error & boundary checks.
    std::vector<int32_t> badOut(2, 77);
    st = svc->getDisplayPanelFeatureValue(0, &badOut, &ret);
    check(st.isOk() && ret == -1 && badOut.size() == 2 && badOut[0] == -1 && badOut[1] == -1,
          "invalid featureId=0 returns -1 and preserves out array length");

    st = svc->setDisplayPanelFeatureValue(FeatureId::SEED, {}, &ret);
    check(st.isOk() && ret == -1, "empty setDisplayPanelFeatureValue returns -1");

    // Cached no-op round-trip (does not touch live display sysfs).
    st = svc->setDisplayPanelFeatureValue(FeatureId::DIM_ALPHA, {128}, &ret);
    check(st.isOk() && ret == 0, "setDisplayPanelFeatureValue(DIM_ALPHA=13, {128}) == 0");
    st = svc->getDisplayPanelFeatureValue(FeatureId::DIM_ALPHA, &val, &ret);
    check(st.isOk() && ret == 0 && val[0] == 128,
          "getDisplayPanelFeatureValue(DIM_ALPHA=13) == 128");

    std::printf("SUMMARY: %d passed, %d failed\n", gPass, gFail);
    return gFail == 0 ? 0 : 1;
}
