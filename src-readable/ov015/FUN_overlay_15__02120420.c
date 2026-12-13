// FUN_overlay_15__02120420 - readable. matched: src/ov015/FUN_overlay_15__02120420.c
/* Advance the RC4 state and return the next keystream byte. */
#define OV_SELF_02120420
#include "psz_ov015_a.h"

unsigned int WifiPlayA_Rc4NextByte(unsigned int *p) {
    unsigned int n = p[3];
    unsigned char *s = OV_PTR(unsigned char *, p[2]);
    unsigned int i = (unsigned char)((p[0] + 1) % n);
    unsigned int a = s[i];
    unsigned int j = (unsigned char)((a + p[1]) % n);
    unsigned int b = s[j];
    p[0] = i;
    p[1] = j;
    s[j] = a;
    s[i] = b;
    return s[(a + b) % p[3]];
}
