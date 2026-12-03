#include "DisplayPanelFeatureService.h"

namespace aidl::vendor::oplus::hardware::displaypanelfeature {

DisplayPanelFeatureService::DisplayPanelFeatureService(oplus_displaypanel::SysfsPaths paths)
    : core_(std::move(paths)) {}

::ndk::ScopedAStatus DisplayPanelFeatureService::getDisplayPanelFeatureValue(
    int32_t in_FeatureId,
    std::vector<int32_t>* out_FeatureValues,
    int32_t* _aidl_return) {
    int32_t rc = core_.getDisplayPanelFeatureValue(in_FeatureId, out_FeatureValues);
    if (_aidl_return) {
        *_aidl_return = rc;
    }
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus DisplayPanelFeatureService::setDisplayPanelFeatureValue(
    int32_t in_FeatureId,
    const std::vector<int32_t>& in_FeatureValues,
    int32_t* _aidl_return) {
    int32_t rc = core_.setDisplayPanelFeatureValue(in_FeatureId, in_FeatureValues);
    if (_aidl_return) {
        *_aidl_return = rc;
    }
    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus DisplayPanelFeatureService::getDisplayPanelInfo(
    int32_t in_FeatureId,
    std::vector<std::string>* out_PanelInfo,
    int32_t* _aidl_return) {
    int32_t rc = core_.getDisplayPanelInfo(in_FeatureId, out_PanelInfo);
    if (_aidl_return) {
        *_aidl_return = rc;
    }
    return ::ndk::ScopedAStatus::ok();
}

}  // namespace aidl::vendor::oplus::hardware::displaypanelfeature
