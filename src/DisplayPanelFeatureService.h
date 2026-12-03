#pragma once

#include <aidl/vendor/oplus/hardware/displaypanelfeature/BnDisplayPanelFeature.h>

#include "DisplayPanelCore.h"

namespace aidl::vendor::oplus::hardware::displaypanelfeature {

class DisplayPanelFeatureService final : public BnDisplayPanelFeature {
public:
    explicit DisplayPanelFeatureService(oplus_displaypanel::SysfsPaths paths = {});
    ~DisplayPanelFeatureService() override = default;

    ::ndk::ScopedAStatus getDisplayPanelFeatureValue(
        int32_t in_FeatureId,
        std::vector<int32_t>* out_FeatureValues,
        int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus setDisplayPanelFeatureValue(
        int32_t in_FeatureId,
        const std::vector<int32_t>& in_FeatureValues,
        int32_t* _aidl_return) override;

    ::ndk::ScopedAStatus getDisplayPanelInfo(
        int32_t in_FeatureId,
        std::vector<std::string>* out_PanelInfo,
        int32_t* _aidl_return) override;

private:
    oplus_displaypanel::DisplayPanelCore core_;
};

}  // namespace aidl::vendor::oplus::hardware::displaypanelfeature
