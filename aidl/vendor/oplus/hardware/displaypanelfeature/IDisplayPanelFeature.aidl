package vendor.oplus.hardware.displaypanelfeature;

@VintfStability
interface IDisplayPanelFeature {
    int getDisplayPanelFeatureValue(in int FeatureId, out int[] FeatureValues);
    int setDisplayPanelFeatureValue(in int FeatureId, in int[] FeatureValues);
    int getDisplayPanelInfo(in int FeatureId, out List<String> PanelInfo);
}
