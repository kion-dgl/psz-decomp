// FUN_overlay_12__0211ece8 - readable. matched: src/ov012/FUN_overlay_12__0211ece8.c
/* Encode encrypted bytes into 5-bit groups mapped to the voucher alphabet. */
#define OV_SELF_0211ECE8
#define OV012A_V_MEM_FILLZEROBYTES_2
#define OV012A_ARM_MEM_FILLZEROBYTES
#include "psz_ov012_a.h"

char *CityFacA_VoucherEncodeBase32(void *unused, const unsigned char *src, int len)
{
    unsigned int words[9]; char *out;
    unsigned int bit_idx; int i, j;

    Mem_FillZeroBytes(g_CityFacA_VoucherOutBuf, 0, 0x22);
    out = g_CityFacA_VoucherOutBuf;
    CityFacA_FillWordRange(words, words + 9, &g_CityFacA_Base32Alphabet);
    CityFacA_FillWordRange(words, words + 9, &g_CityFacA_Base32PadChar);
    if (!src || len != 0x21)
        return 0;
    bit_idx = 0;
    for (i = 0; i < len; i++, src++) {
        for (j = 0; j < 8; j++) {
            unsigned char mask = 0x80 >> j;
            if (mask & *src)
                CityFacA_BitVecSlice(words, bit_idx, 1);
            if (++bit_idx >= 0x102u)
                break;
        }
    }
    {
        int pos = 0;
        for (i = 0; i < 0x2b; i++) {
            int val = 0;
            for (j = 0; j < 6; j++, pos++) {
                CityFacA_View_0211ECE8 v;
                v.words = words;
                v.index = pos;
                if (CityFacA_BitVecReadBit(&v))
                    val |= 1 << (5 - j);
            }
            *out++ = g_CityFacA_Base32CharTable[val];
        }
    }
    if (g_CityFacA_VoucherOutBuf != out)
        return g_CityFacA_VoucherOutBuf;
    return 0;
}
