// FUN_overlay_15__021203f4 - readable. matched: src/ov015/FUN_overlay_15__021203f4.c
/* XOR-transform an input buffer using the RC4 keystream. */
#define OV_SELF_021203F4
#include "psz_ov015_a.h"

void WifiPlayA_Rc4Crypt(unsigned int *p, unsigned char *out, const unsigned char *in, unsigned int count) {
    unsigned int i;
    for (i = 0; i < count; i++) {
        unsigned char b = (unsigned char)WifiPlayA_Rc4NextByte(p);
        out[i] = in[i] ^ b;
    }
}
