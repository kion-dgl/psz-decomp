// FUN_overlay_12__0211eb48 - readable. matched: src/ov012/FUN_overlay_12__0211eb48.c
/* Encrypt consecutive 8-byte blocks in a buffer using Blowfish. */
#define OV_SELF_0211EB48
#define OV012A_V_CITYFACA_BLOWFISHENCRYPTBLOCK_1
#include "psz_ov012_a.h"

void CityFacA_BlowfishEncryptBuffer(void *ctx, unsigned char *buf, int len){int blocks=len/8,i;for(i=0;i<blocks;buf+=8,i++)CityFacA_BlowfishEncryptBlock(ctx,buf,buf+4);}
