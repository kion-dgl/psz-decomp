// FUN_overlay_12__0211ea40 - readable. matched: src/ov012/FUN_overlay_12__0211ea40.c
/* Initialize Blowfish P-array and S-boxes from the variable-length key. */
#define OV_SELF_0211EA40
#define OV012A_V_CRT_MEMCPY_1
#define OV012A_ARM_CRT_MEMCPY
#include "psz_ov012_a.h"

void CityFacA_BlowfishInitKey(unsigned int *self, const unsigned char *key, int length) {
    CityFacA_Word_0211EA40 w;
    unsigned int left, right;
    int i, offset, box;
    crt_memcpy(self + 1, g_CityFacA_BlowfishInitP, 72);
    crt_memcpy(self + 19, g_CityFacA_BlowfishInitS, 4096);
    for (i = 0, offset = 0; i < 18; i++) {
        w.u = 0;
        w.b.b0 = key[offset];
        w.b.b1 = key[(int)(FixedMath_Div(offset + 1, length) >> 32)];
        w.b.b2 = key[(int)(FixedMath_Div(offset + 2, length) >> 32)];
        w.b.b3 = key[(int)(FixedMath_Div(offset + 3, length) >> 32)];
        self[i + 1] ^= w.u;
        offset = (int)(FixedMath_Div(offset + 4, length) >> 32);
    }
    left = 0;
    right = 0;
    for (i = 0; i < 18; i += 2) {
        CityFacA_BlowfishEncryptBlock(self, &left, &right);
        self[i + 1] = left;
        self[i + 2] = right;
    }
    for (box = 0; box < 4; box++) {
        for (i = 0; i < 256; i += 2) {
            CityFacA_BlowfishEncryptBlock(self, &left, &right);
            self[19 + box * 256 + i] = left;
            self[20 + box * 256 + i] = right;
        }
    }
}
