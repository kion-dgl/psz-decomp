// FUN_overlay_21__0219a340 - readable. matched: src/ov021/FUN_overlay_21__0219a340.c
/* Record incoming damage by hit category and accumulate player aggro weights. */
#define OV_SELF_0219A340
#include "psz_ov021.h"

void BossOctoDiablo_AiOnDamage(unsigned int *p, const short *amount, const signed char *event) {
    unsigned int *owner = OV_PTR(unsigned int *, p[1]);
    int category;
    if (!owner[53]) {
        int half = (OV_PTR(short *, owner))[12] / 2;
        int *slot = (int *)(owner + 13);
        if (half > *slot) *slot = half;
    }
    category = *OV_PTR(const int *, event);
    if (category >= 0 && category <= 3) {
        ++OV_OFF_T(unsigned int, p, 0x90)[category];
        ++p[40];
    }
    switch (event[9]) {
    case 0: {
        unsigned ok = (p[21] == p[2]);
        if (ok) p[41] -= *amount;
        break;
    }
    case 1:
        if (event[11] == 1) {
            ++p[46];
            if ((int)p[46] >= 3) {
                unsigned ok = (p[14] == p[2]);
                if (ok) p[47] = 1;
            }
        }
        break;
    case 11:
    case 13:
        (OV_PTR(unsigned int *, owner[59]))[30] -= *amount;
        break;
    case 12:
    case 14:
        (OV_PTR(unsigned int *, owner[59]))[77] -= *amount;
        break;
    }
}
