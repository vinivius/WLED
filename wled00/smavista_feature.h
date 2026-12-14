#pragma once
/*
 * NeoPixelBus feature for SMAVISTA Permanent Outdoor Lights S2 (36V, SL36 controller)
 *
 * Each bulb carries two daisy-chained 3-channel driver ICs, so the strip expects
 * 6 bytes per bulb in this order (determined by channel probing):
 *
 *   byte 0: cool white
 *   byte 1: warm white
 *   byte 2: unused
 *   byte 3: red
 *   byte 4: blue
 *   byte 5: green
 *
 * WLED's FW1906 type already models "RGB + WW + CW in 6 bytes", but its
 * NeoGrbcwxFeature emits G,R,B,CW,WW,0 and can never drive byte 5 (green here).
 * When built with -D WLED_FW1906_SMAVISTA the FW1906 LED type uses this feature
 * instead, so each bulb becomes one proper RGB+CCT pixel.
 */

#include "NeoPixelBus.h"

class NeoSmavistaCwWwXRbgFeature :
    public NeoByteElements<6, RgbwwColor, uint16_t>,
    public NeoElementsNoSettings
{
public:
    static void applyPixelColor(uint8_t* pPixels, uint16_t indexPixel, ColorObject color)
    {
        uint8_t* p = getPixelAddress(pPixels, indexPixel);

        *p++ = color.CW;
        *p++ = color.WW;
        *p++ = 0x00;
        *p++ = color.R;
        *p++ = color.B;
        *p   = color.G;
    }

    static ColorObject retrievePixelColor(const uint8_t* pPixels, uint16_t indexPixel)
    {
        ColorObject color;
        const uint8_t* p = getPixelAddress(pPixels, indexPixel);

        color.CW = *p++;
        color.WW = *p++;
        p++;
        color.R  = *p++;
        color.B  = *p++;
        color.G  = *p;
        return color;
    }

    static ColorObject retrievePixelColor_P(PGM_VOID_P pPixels, uint16_t indexPixel)
    {
        ColorObject color;
        const uint8_t* p = getPixelAddress(reinterpret_cast<const uint8_t*>(pPixels), indexPixel);

        color.CW = pgm_read_byte(p++);
        color.WW = pgm_read_byte(p++);
        p++;
        color.R  = pgm_read_byte(p++);
        color.B  = pgm_read_byte(p++);
        color.G  = pgm_read_byte(p);
        return color;
    }
};
