// FUN_overlay_15__02120574 - readable. matched: src/ov015/FUN_overlay_15__02120574.c
/* XOR the first half of a buffer with a key-derived byte stream. */
#define OV_SELF_02120574
#include "psz_ov015_a.h"

void WifiPlayA_AossXorHalfKey(int seed,signed char *out,int length,const signed char *key,int keylen) {
    int half=length/2,index=seed%keylen,i;
    for(i=0;i<half;i++) {
        out[i]=i;
        out[i]^=key[index++];
        if(index>=keylen)index=0;
    }
}
