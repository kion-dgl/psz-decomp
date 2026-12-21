// FUN_overlay_12__0212cd24 - readable. matched: src/ov012/FUN_overlay_12__0212cd24.c
/* Evaluate play-record stat, enemy, quest, and completion title conditions. */
#define OV_SELF_0212CD24
#include "psz_ov012_b.h"

int CityFacB_TitleCond_CheckRecordStat(const int *condition)
{
    const unsigned char *profile = OV012B_CU8PTR(PlayRecord_GetActive()) + 236;
    int kind = condition[1], index;
    unsigned char value, limit;
    if (kind == 0) return (*OV012B_CU16PTR((profile + 4 + 2u * (OV_UINT(condition[2]) + 61))) & 32767) >= OV_S16(condition[3]);
    if (kind == 1) {
        index = condition[2];
        if (OV_UINT(index) < 8) {
            if ((*OV012B_CU16PTR((profile + 4 + 2 * (index + 61))) & 32767) > 0) {
                index = g_CityFacB_TitleStatThresholdTbl[index];
                if (index >= 10 && index <= 14) {
                    const unsigned char *ptr = profile + index + 153;
                    limit = OV_U8(condition[3]);
                    value = *ptr;
                    return value != 0 && value <= limit;
                }
            }
        }
        return 0;
    }
    if (kind == 2) return *OV012B_CS32PTR(profile) >= condition[3];
    if (kind == 7) return *OV012B_CS32PTR((profile + 144)) >= OV_S16(condition[3]);
    if (kind == 8) return *OV012B_CS32PTR((profile + 148)) >= OV_S16(condition[3]);
    if (kind == 13)
        return (profile[152] & (1 << condition[2])) != 0;
    if (kind == 21) {
        const int *table = g_CityFacB_EnemyCatalogTable;
        int i;
        for (i = 0; i < 66; i++) if ((*OV012B_CU16PTR((profile + 4 + 2u * OV_UINT(table[i]))) & 32767) == 0) return 0;
        return 1;
    }
    if (kind == 23) return *OV012B_CS16PTR((profile + 142 + 2u * OV_UINT(condition[2]))) >= OV_S16(condition[3]);
    if (kind == 24) return *(profile + condition[2] + 153) >= OV_U8(condition[3]);
    return 0;
}
