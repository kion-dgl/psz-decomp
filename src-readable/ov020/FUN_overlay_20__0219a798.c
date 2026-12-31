// FUN_overlay_20__0219a798 - readable. matched: src/ov020/FUN_overlay_20__0219a798.c
/* Initialize a target range/cone query structure with default sentinel fields. */
#define OV_SELF_0219A798
#include "psz_ov020.h"

void BossReyburn_RangeQueryInit(unsigned int *query_words)
{
    query_words[0] = ~0U;
    query_words[1] = 0;
    query_words[2] = 0;
    *OV020_PTR_VEC3(query_words + 3) = g_BossReyburn_ZeroVec3;
    OV_U16_AT(query_words, 24) = 0;
    OV_U16_AT(query_words, 26) = 0;
    query_words[7] = 0;
}
