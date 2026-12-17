// FUN_overlay_4__02122eec - readable. matched: src/ov004/FUN_overlay_4__02122eec.c
/* Draw the Mag menu background frame sprite at its fixed sub-screen origin. */
#define OV_SELF_02122EEC
#include "psz_ov004.h"

void FieldHud_MagMenuDrawFrame(int *p)
{
    struct {
        short a, b, c, pad;
        int x, y;
    }
    record;
    vec16_zero(&record);
    record.a=14;
    record.x=65536;
    record.y=958464;
    SubHudSprite_Submit(&record, p[29]);
}
