// FUN_overlay_4__02126460 - readable. matched: src/ov004/FUN_overlay_4__02126460.c
/* Draw the inventory row cursor badge appropriate for the current menu state. */
#define OV_SELF_02126460
#include "psz_ov004.h"

typedef struct {
    int state;
    int pad0[12];
    int field_34;
    int arr1[4];
    int field_48;
    int arr2[6];
    int idx;
    int pad1[7];
    short shorts[6];
    int field_90;
    int field_94;
} FieldHud_ItemMenuDrawCursor_State;
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} FieldHud_ItemMenuDrawCursor_Draw;

void FieldHud_ItemMenuDrawCursor(FieldHud_ItemMenuDrawCursor_State *p) {
    FieldHud_ItemMenuDrawCursor_Draw d;
    int enabled;
    int a, b, delta;
    vec16_zero(&d);
    enabled = 0;
    if (p->state == 10) {
        a = p->field_34;
        b = p->field_48;
    } else {
        a = p->arr1[p->idx];
        b = p->arr2[p->idx];
    }
    delta = a - b;
    switch (p->state) {
        case 3:
            if (p->shorts[p->idx] > 0) {
                enabled = 1;
                d.a = 0;
            }
            break;
        case 10:
            if (p->field_90 > 0) {
                enabled = 1;
                d.a = 0;
            }
            break;
        case 7:
        case 9:
            enabled = 1;
            d.a = 1;
            break;
        default:
            return;
    }
    if (enabled) {
        d.x = 5 << 12;
        d.y = (delta * 13 + 250) << 12;
        SubHudSprite_Submit(&d, p->field_94);
    }
}
