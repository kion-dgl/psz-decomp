// FUN_overlay_15__0213627c - readable. matched: src/ov015/FUN_overlay_15__0213627c.c
/* Compute font direction and draw aligned wrapped text onto a text canvas. */
#define OV_SELF_0213627C
#include "psz_ov015_b.h"

void WifiPlayB_DrawAlignedCanvasText(char *self, int a, int b, int c, int d, int e, int f, int g) {
    char **font = *OV015B_CPPPPTR((self + 28));
    WifiPlayB_0213627C_Direction direction;
    signed char *dp = OV_S8PTR(&direction);
    dp[0] = 0;
    dp[1] = 0;
    switch (OV_U8((*OV015B_CPPPTR((*font + 8)))[7])) {
    case 0: case 7: direction.x = 1; break;
    case 1: case 2: direction.y = 1; break;
    case 3: case 4: direction.x = -1; break;
    case 5: case 6: direction.y = -1; break;
    }
    NNSi_G2dTextCanvasDrawAlignedText(self + 24, a, b, c, d, e, f, g, direction);
}
