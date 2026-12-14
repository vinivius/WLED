# SMAVISTA S2 permanent outdoor lights on GLEDOPTO GL-C-619WL

Fork of Gledopto's WLED 16.0.1 build with support for **SMAVISTA Permanent Outdoor Lights S2**
(36 V, 3-pin, SL36 Tuya controller replaced by a GL-C-619WL).

Each bulb has two daisy-chained 3-channel ICs and takes 6 bytes: `CW, WW, unused, R, B, G`.
Built with `-D WLED_FW1906_SMAVISTA`, the **FW1906** LED type (shown as "SMAVISTA S2 RGBCCT")
emits that order, so every bulb is one RGB+CCT pixel. See `wled00/smavista_feature.h`.

## Build

    pio run -e GL-C-619WL-smavista

CI (GitHub Actions → WLED CI) builds only this env; the firmware is in the run's artifacts.

## WLED LED settings

- Output 1: GPIO16, type "SMAVISTA S2 RGBCCT", 24 LEDs, color order GRB
- Output 2: GPIO14, type "SMAVISTA S2 RGBCCT", 24 LEDs, color order GRB
- Auto brightness limiter off
