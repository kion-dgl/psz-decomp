// FUN_overlay_17__02124254 - readable. matched: src/ov017/FUN_overlay_17__02124254.c
/* Compute the base-137 reverse polynomial hash of a symbol key modulo 1000. */
#define OV_SELF_02124254
#define OV17_THUMB_CALLS_ARM
#include "psz_ov017.h"

int StoryScriptSymTable_HashKey(void *sym_table, const signed char *sym_key)
{
    int hash_val = 0;
    int char_idx = OV_S32(G10_StrLen(OV17_CCHAR_PTR(sym_key))) - 1;

    for (; char_idx >= 0; char_idx--)
        hash_val = hash_val * 137 + sym_key[char_idx];
    if (hash_val <= 0)
        hash_val = -hash_val;
    return hash_val % 1000;
}
