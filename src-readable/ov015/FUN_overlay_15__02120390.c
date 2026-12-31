// FUN_overlay_15__02120390 - readable. matched: src/ov015/FUN_overlay_15__02120390.c
/* Initialize an RC4 S-box context from the provided key bytes. */
#define OV_SELF_02120390
#include "psz_ov015_a.h"

void WifiPlayA_Rc4Init(struct WifiPlayA_Rc4Ctx_02120390 *p, const unsigned char *key, unsigned int keylen, unsigned int n) {
    unsigned char *s = p->s;
    unsigned int i, j, k;
    p->j = 0;
    p->i = 0;
    p->n = n;
    for (i = 0; i < n; i++)
        s[i] = (unsigned char)i;
    j = 0;
    k = 0;
    for (i = 0; i < n; i++) {
        unsigned char a = s[i];
        unsigned char b;
        j = (j + key[k] + a) % p->n;
        b = s[j];
        s[j] = a;
        s[i] = b;
        if (++k >= keylen) k = 0;
    }
}
