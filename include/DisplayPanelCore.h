#pragma once

#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace oplus_displaypanel {

// Feature IDs verified from ColorOS 17 donor vendor.oplus.hardware.displaypanelfeature-service
// and services.jar OplusDisplayPanelFeatureHelper.
namespace FeatureId {
constexpr uint32_t POWER_VDDI              = 1;    // 0x01
constexpr uint32_t POWER_VDDR              = 2;    // 0x02
constexpr uint32_t POWER_VGATE             = 3;    // 0x03
constexpr uint32_t SEED                    = 4;    // 0x04
constexpr uint32_t PANEL_ID                = 5;    // 0x05
constexpr uint32_t FFL                     = 6;    // 0x06
constexpr uint32_t AOD                     = 7;    // 0x07
constexpr uint32_t MAX_BRIGHTNESS          = 8;    // 0x08
constexpr uint32_t PANEL_INFO              = 9;    // 0x09 (getDisplayPanelInfo)
constexpr uint32_t CCD_CHECK               = 10;   // 0x0a
constexpr uint32_t SERIAL_NUMBER           = 11;   // 0x0b (getDisplayPanelInfo)
constexpr uint32_t HBM                     = 12;   // 0x0c
constexpr uint32_t DIM_ALPHA               = 13;   // 0x0d
constexpr uint32_t DIM_DC_ALPHA            = 14;   // 0x0e
constexpr uint32_t AUDIO_READY             = 15;   // 0x0f
constexpr uint32_t DUMP_INFO               = 16;   // 0x10
constexpr uint32_t PANEL_DSC               = 17;   // 0x11
constexpr uint32_t POWER_STATUS            = 18;   // 0x12
constexpr uint32_t REGULATOR_CONTROL       = 19;   // 0x13
constexpr uint32_t SAU_CLOSEBL             = 20;   // 0x14
constexpr uint32_t PANEL_REG               = 21;   // 0x15
constexpr uint32_t DIMLAY_HBM              = 22;   // 0x16
constexpr uint32_t DIMLAYER_BL_EN          = 23;   // 0x17
constexpr uint32_t PANEL_BLANK             = 24;   // 0x18
constexpr uint32_t SPR                     = 25;   // 0x19
constexpr uint32_t ROUND_CORNER            = 26;   // 0x1a
constexpr uint32_t DOC                     = 27;   // 0x1b
constexpr uint32_t FPPRESS                 = 28;   // 0x1c
constexpr uint32_t OBRIGHTNESS             = 29;   // 0x1d
constexpr uint32_t MAX_BRIGHTNESS_ALT      = 30;   // 0x1e
constexpr uint32_t ROUND_CORNER_EXT        = 32;   // 0x20
constexpr uint32_t LCD_MAX_BRIGHTNESS      = 33;   // 0x21
constexpr uint32_t PANEL_STAGE             = 34;   // 0x22
constexpr uint32_t PQMODE_STATUS           = 35;   // 0x23
constexpr uint32_t KERNEL_LOG_LEVEL        = 65;   // 0x41
constexpr uint32_t HWC_LOG_ENABLE          = 66;   // 0x42
constexpr uint32_t KERNEL_LOG_SWITCH       = 67;   // 0x43
constexpr uint32_t PQ_TRIGGER              = 68;   // 0x44
constexpr uint32_t PANEL_BPP               = 69;   // 0x45
constexpr uint32_t PANEL_NAME              = 70;   // 0x46 (getDisplayPanelInfo)
constexpr uint32_t SVI_ACTION              = 80;   // 0x50
constexpr uint32_t AD_OR_LTM               = 81;   // 0x51
constexpr uint32_t APOLLO_BL               = 177;  // 0xb1
constexpr uint32_t SOFT_IRIS_COLOR         = 179;  // 0xb3
constexpr uint32_t CWB_POST_PROCESS        = 182;  // 0xb6
constexpr uint32_t DP_DISPLAY_SUPPORT      = 183;  // 0xb7
constexpr uint32_t CABC_STATUS             = 184;  // 0xb8
constexpr uint32_t DRE_STATUS              = 185;  // 0xb9
constexpr uint32_t CWB_ENABLE              = 186;  // 0xba
constexpr uint32_t AOD_AREA                = 192;  // 0xc0
constexpr uint32_t VIDEO_MODE              = 193;  // 0xc1
constexpr uint32_t DYNAMIC_TE              = 194;  // 0xc2
constexpr uint32_t ULTRA_LOW_POWER_AOD     = 195;  // 0xc3
constexpr uint32_t DC_REAL_BRIGHTNESS      = 197;  // 0xc5
constexpr uint32_t IRIS_LOOPBACK_STATUS    = 198;  // 0xc6
constexpr uint32_t PWM_TURBO               = 199;  // 0xc7
constexpr uint32_t PWM_TURBO_90HZ          = 200;  // 0xc8
constexpr uint32_t PWM_PULSE               = 201;  // 0xc9
constexpr uint32_t NOOP_209                = 209;  // 0xd1
constexpr uint32_t SHUTDOWN_FLAG           = 210;  // 0xd2
constexpr uint32_t FP_TYPE                 = 211;  // 0xd3
constexpr uint32_t CWB_SUPPORT_STATUS      = 212;  // 0xd4
constexpr uint32_t FAKE_AOD                = 213;  // 0xd5
constexpr uint32_t PANEL_TYPE              = 214;  // 0xd6
constexpr uint32_t HWC_FRAME_DUMP          = 215;  // 0xd7
constexpr uint32_t HBM_MAX                 = 216;  // 0xd8
constexpr uint32_t LONGRUI_AOD             = 217;  // 0xd9
constexpr uint32_t MIPI_ERR_CHECK          = 218;  // 0xda
constexpr uint32_t COMPENSATE              = 219;  // 0xdb
constexpr uint32_t DCC_MONTH               = 220;  // 0xdc
constexpr uint32_t ESD_STATUS              = 221;  // 0xdd
constexpr uint32_t CRC_CHECK               = 222;  // 0xde
constexpr uint32_t FOSS_PARAM              = 225;  // 0xe1
constexpr uint32_t UIR_ENABLE              = 226;  // 0xe2
constexpr uint32_t UIR_MODE                = 227;  // 0xe3
constexpr uint32_t GAME_EYE_CARE           = 228;  // 0xe4
constexpr uint32_t PANEL_BTBSN             = 229;  // 0xe5 (getDisplayPanelInfo)
constexpr uint32_t ADFR2MINFPS_ENABLE      = 232;  // 0xe8
constexpr uint32_t ADFR2MINFPS_STATE       = 233;  // 0xe9
constexpr uint32_t RUS_UPDATE              = 234;  // 0xea
constexpr uint32_t DDIC_SCALEUP_STA        = 235;  // 0xeb
constexpr uint32_t DEMURA_GAIN             = 236;  // 0xec
constexpr uint32_t DEMURA_PLATFORM         = 238;  // 0xee (getDisplayPanelInfo)
constexpr uint32_t DEMURA_FEATURE          = 239;  // 0xef
constexpr uint32_t DEMURA_INIT             = 240;  // 0xf0
constexpr uint32_t DEMURA_STATE            = 241;  // 0xf1
constexpr uint32_t DEMURA_CONFIG           = 242;  // 0xf2
constexpr uint32_t DEMURA_BINS_NULL        = 243;  // 0xf3
constexpr uint32_t DEMURA_MANUFACTURE_INFO = 244;  // 0xf4 (getDisplayPanelInfo)
constexpr uint32_t AUTO_BRIGHTNESS         = 245;  // 0xf5
constexpr uint32_t AEEV_FATAL_UNDERRUN     = 246;  // 0xf6
constexpr uint32_t NORMAL_MAXBRIGHTNESS    = 247;  // 0xf7
constexpr uint32_t REDUCE_WHITE_POINT      = 249;  // 0xf9
constexpr uint32_t IGNORE_MODE             = 250;  // 0xfa
constexpr uint32_t BRIGHTNESS_TIME         = 251;  // 0xfb (getDisplayPanelInfo)
constexpr uint32_t DMR_ENABLE              = 252;  // 0xfc
constexpr uint32_t NOOP_253                = 253;  // 0xfd
constexpr uint32_t FCDMRSN                 = 254;  // 0xfe
constexpr uint32_t DSR_STATE               = 255;  // 0xff
constexpr uint32_t CWB_RGB_VALUE           = 259;  // 0x103
constexpr uint32_t DYNAMIC_FLOAT_TE        = 260;  // 0x104
constexpr uint32_t PRINT_XLOG              = 261;  // 0x105
constexpr uint32_t PCD_READ                = 262;  // 0x106
constexpr uint32_t PULSE_STATE             = 264;  // 0x108
constexpr uint32_t LGD_GET                 = 266;  // 0x10a
constexpr uint32_t LGD_SET                 = 267;  // 0x10b

constexpr int32_t FP_TYPE_HW_DIMLAYER      = 0x00000004;
}  // namespace FeatureId

struct SysfsPaths {
    std::string lcdPanelDir = "/sys/class/lcd/panel";
    std::string mdnieDir    = "/sys/class/mdnie/mdnie";
    std::string backlightDir = "/sys/class/backlight/panel0-backlight";
    std::string drmDir      = "/sys/class/drm/card0-DSI-1";
};

class DisplayPanelCore {
public:
    explicit DisplayPanelCore(SysfsPaths paths = {});

    int32_t getDisplayPanelFeatureValue(int32_t rawFeatureId,
                                        std::vector<int32_t>* outValues);

    int32_t setDisplayPanelFeatureValue(int32_t rawFeatureId,
                                        const std::vector<int32_t>& inValues);

    int32_t getDisplayPanelInfo(int32_t rawFeatureId,
                                std::vector<std::string>* outInfo);

    static bool isSupportedGetFeature(uint32_t dpId);
    static bool isSupportedSetFeature(uint32_t dpId);
    static bool isSupportedInfoFeature(uint32_t dpId);

    // Exposed for unit testing of translation curves.
    static int32_t mapOplusSeedToMdnieMode(int32_t oplusSeed);
    static int32_t mapMdnieModeStringToOplusSeed(const std::string& modeStr);
    static int32_t mapOplusAodToAlpm(int32_t oplusAod);
    static std::string mapReduceWhitePointToWhiteRgb(int32_t level);

private:
    bool isPanelOnLocked() const;
    int32_t readMaxBrightnessLocked() const;
    int32_t readActualBrightnessLocked() const;
    void applyEffectiveMaskBrightnessLocked();
    std::string extractDigitsDate(const std::string& raw) const;
    int32_t getFeatureValuesLocked(uint32_t dpId, std::vector<int32_t>* vals);
    int32_t setFeatureValuesLocked(uint32_t dpId, const std::vector<int32_t>& inValues);

    SysfsPaths paths_;
    mutable std::mutex mutex_;

    // Tracked panel states for clean read-back & mask arbitration.
    int32_t seedMode_ = 0;
    bool seedInitialized_ = false;
    int32_t hbmMode_ = 0;
    int32_t dimlayHbm_ = 0;
    int32_t dimlayerBlEn_ = 0;
    int32_t fpPress_ = 0;
    int32_t fpType_ = FeatureId::FP_TYPE_HW_DIMLAYER;
    int32_t aodMode_ = 0;
    int32_t gameEyeCare_ = 0;
    int32_t reduceWhitePoint_ = 0;
    std::unordered_map<uint32_t, std::vector<int32_t>> cachedValues_;
};

}  // namespace oplus_displaypanel
