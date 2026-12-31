// FUN_overlay_12__0211e640 - readable. matched: src/ov012/FUN_overlay_12__0211e640.c
/* Encrypt one 64-bit block in place with 16-round Blowfish Feistel network. */
#define OV_SELF_0211E640
#include "psz_ov012_a.h"

void CityFacA_BlowfishEncryptBlock(const CityFacA_Blowfish_0211E640 *self, unsigned int *xl, unsigned int *xr) {
    CityFacA_Word_0211E640 Xl, Xr;
    Xl.u = *xl;
    Xr.u = *xr;

    Xl.u ^= self->p[0];
    CITYFACA_BF_ROUND(Xr, Xl, 1);
    CITYFACA_BF_ROUND(Xl, Xr, 2);
    CITYFACA_BF_ROUND(Xr, Xl, 3);
    CITYFACA_BF_ROUND(Xl, Xr, 4);
    CITYFACA_BF_ROUND(Xr, Xl, 5);
    CITYFACA_BF_ROUND(Xl, Xr, 6);
    CITYFACA_BF_ROUND(Xr, Xl, 7);
    CITYFACA_BF_ROUND(Xl, Xr, 8);
    CITYFACA_BF_ROUND(Xr, Xl, 9);
    CITYFACA_BF_ROUND(Xl, Xr, 10);
    CITYFACA_BF_ROUND(Xr, Xl, 11);
    CITYFACA_BF_ROUND(Xl, Xr, 12);
    CITYFACA_BF_ROUND(Xr, Xl, 13);
    CITYFACA_BF_ROUND(Xl, Xr, 14);
    CITYFACA_BF_ROUND(Xr, Xl, 15);
    CITYFACA_BF_ROUND(Xl, Xr, 16);
    Xr.u ^= self->p[17];

    *xl = Xr.u;
    *xr = Xl.u;
}
