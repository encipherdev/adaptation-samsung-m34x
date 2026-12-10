# Droidian Adaptation for Samsung Galaxy M34 5G (`m34x`)

Official-style Droidian (`api32`, `arm64`, Phosh) device adaptation package for the **Samsung Galaxy M34 5G** (`SM-M346B` / `s5e8825`, Exynos 1280).

## Included Fixes
- **Display & GPU (Mali-G68, 1080x2340 @ 120Hz):** `70-m34x.rules` (`/dev/dma_heap/*` & `/dev/mali0` permissions), `GSK_RENDERER=gl`, `WLR_EGL_NO_MODIFIERS=1`, `phoc.ini` (`scale = 2.5`).
- **Android 12 LXC Container:** Empty `tmpfs` mount on `/odm` (resolves `/odm/etc -> /vendor/odm/etc` VINTF symlink loop), disabled `bpfloader.rc` (`reboot_on_failure` fix), `vndservicemanager.rc`, disabled TEE/VaultKeeper overrides, and `lxc.cap.drop = sys_boot`.
- **Wi-Fi (`slsi`):** `NetworkManager.conf` (`wifi.scan-rand-mac-address=no`, unmanaged `p2p0`/`wlan1`/`wifi-aware0`).
- **Cellular & Voice Calls:** `ofono/binder.conf` (`radioInterface = 1.4`), ABOX ALSA mixer (`init-abox-alsa.sh`), Android 32-bit Audio HIDL HAL (`m34x-android-audio-hal.service`), and oFono CP-Call HIDL audio router (`m34x-call-audio.py`).
- **Audio:** Direct ABOX ALSA PulseAudio configuration (`hw:0,0` speaker, `hw:0,13` microphone).
