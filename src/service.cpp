#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/binder_stability.h>
#include <android/log.h>

#include <csignal>
#include <string>

#include "DisplayPanelFeatureService.h"

#define LOG_TAG "OplusDisplayPanelFeatureHal"

using aidl::vendor::oplus::hardware::displaypanelfeature::DisplayPanelFeatureService;
using aidl::vendor::oplus::hardware::displaypanelfeature::IDisplayPanelFeature;

int main() {
    std::signal(SIGPIPE, SIG_IGN);

    ABinderProcess_setThreadPoolMaxThreadCount(4);
    ABinderProcess_startThreadPool();

    auto service = ndk::SharedRefBase::make<DisplayPanelFeatureService>();
    auto binder = service->asBinder();
    if (binder.get() == nullptr) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, "Failed to create binder");
        return 1;
    }

    static constexpr const char kInstance[] =
        "vendor.oplus.hardware.displaypanelfeature.IDisplayPanelFeature/default";
    binder_exception_t status = AServiceManager_addService(binder.get(), kInstance);
    if (status != EX_NONE) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
                            "AServiceManager_addService(%s) failed: %d",
                            kInstance, static_cast<int>(status));
        return 1;
    }

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
                        "Registered %s (V1, A52s SM7325)", kInstance);
    ABinderProcess_joinThreadPool();
    return 0;
}
