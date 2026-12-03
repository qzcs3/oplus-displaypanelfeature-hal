# oplus-displaypanelfeature-hal

Native C++20 LL-NDK implementation of ColorOS 17 `vendor.oplus.hardware.displaypanelfeature.IDisplayPanelFeature/default` (V1, hash `39afca22ac77253421ad681eeb2bae0c6ff62c13`) adapted for **Samsung Galaxy A52s 5G (`a52sxq`, `SM7325`, `SDC_80000a` / S6E3FC3-class 120 Hz Super AMOLED)**.

## Key Features
- **100% ColorOS 17 V1 Wire Parity:** `@VintfStability` (`AIBinder_markVintfStability`), exact `out List<String>` wire layout for `getDisplayPanelInfo`, exact `FeatureId` bit-packing (`low 12 bits = dpId`, `upper 20 bits = displayId`), and donor-accurate `-1` array-length preservation for Java `Parcel.readIntArray`.
- **AIDL-First Dispatch:** Eliminates both AIDL and legacy HIDL `IDisplayPanelFeature` fallback AVCs in `system_server` (`OplusDisplayPanelFeatureHelper`) and `surfaceflinger`.
- **A52s Samsung Hardware Bindings:** Maps color seed (`OMMDPSEED`), panel identity (`OMMDPPANEL_ID`, `PANEL_INFO`, `SERIAL_NUMBER`, `PANEL_NAME`, `PANEL_BTBSN`, `DEMURA_MANUFACTURE_INFO`), AOD (`OMMDPAOD` → `/sys/class/lcd/panel/alpm`), HBM & optical FOD (`HBM`/`DIMLAY_HBM`/`FPPRESS` → `/sys/class/lcd/panel/mask_brightness` + `/sys/class/mdnie/mdnie/outdoor` with `dpms == On` screen-off guard and `ID_FP_TYPE = 0x4`), brightness (`panel0-backlight`), VRR (`vrr`), CABC (`power_reduce`), ESD (`conn_det`), Game Eye Care (`mdnie/night_mode`), and Reduce White Point (`mdnie/whiteRGB`).
- **Strict Treble & LL-NDK Hygiene:** Links strictly against `libbinder_ndk.so`, `liblog.so`, `libdl.so`, `libc.so` + static `libc++_static.a`. Zero `persist.sys.*`, zero `/system/bin/service`, zero donor OPlus kernel ioctls.

## Build & Verify
```bash
chmod +x standalone/build.sh standalone/verify.sh
./standalone/build.sh
```
