// FUN_overlay_10__02120aa0 - readable. matched: src/ov010/FUN_overlay_10__02120aa0.c
/* Render the Friend Code keypad background, blinking digit caret, and active key highlight. */
#define OV_SELF_02120AA0
#include "psz_ov010.h"

int WifiMenu_FcInput_Render(char *fcInput)
{
    WifiMenuSpriteDesc bgSprite, caretSprite, keySprite;
    int digitCol;

    NNS_G2dPushMtx();
    vec16_zero(&bgSprite);
    G10_IconApplyDefaults(&bgSprite);
    bgSprite.x = 0x6c000;
    bgSprite.y = 0xf5000;
    bgSprite.glyph = 0;
    SubHudSprite_Submit(&bgSprite, OV_U32_AT(fcInput, 8));
    if (OV_U32_AT(fcInput, 72) == 0) {
        OV_U32_AT(fcInput, 84) += 1;
        if (OV_S32_AT(fcInput, 84) > 10) {
            digitCol = OV_S32_AT(fcInput, 76);
            if (digitCol >= 12)
                digitCol = 11;
            vec16_zero(&caretSprite);
            G10_IconApplyDefaults(&caretSprite);
            caretSprite.x = (OV_U32(digitCol) * 15 + 39) << 12;
            caretSprite.y = 0xc9000;
            caretSprite.glyph = 5;
            SubHudSprite_Submit(&caretSprite, OV_U32_AT(fcInput, 8));
            if (OV_S32_AT(fcInput, 84) > 20)
                OV_U32_AT(fcInput, 84) = 0;
        }
    }
    if (OV_U32_AT(fcInput, 72) == 0) {
        vec16_zero(&keySprite);
        G10_IconApplyDefaults(&keySprite);
        if (OV_S16_AT(fcInput, 82) < 4) {
            keySprite.x = (OV_U32(OV_S16_AT(fcInput, 80)) * 16 + 105) << 12;
            keySprite.y = (OV_U32(OV_S16_AT(fcInput, 82)) * 16 + 243) << 12;
            keySprite.glyph = 3;
        } else {
            keySprite.x = 0x69000;
            keySprite.y = ((OV_U32(OV_S16_AT(fcInput, 82)) - 4) * 16 + 308) << 12;
            keySprite.glyph = 1;
        }
        SubHudSprite_Submit(&keySprite, OV_U32_AT(fcInput, 8));
    }
    NNS_G2dPopMtx();
    return 0;
}
