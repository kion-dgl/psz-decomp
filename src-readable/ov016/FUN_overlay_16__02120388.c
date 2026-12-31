// FUN_overlay_16__02120388 - readable. matched: src/ov016/FUN_overlay_16__02120388.c
/* Construct the MoviePlayer singleton by zeroing counters, handles, and the 1024-byte scratch buffer. */
#define OV_SELF_02120388
#include "psz_ov016.h"

void *MoviePlayer_Ctor(unsigned char *player)
{
    OV_U32_AT(player, 0) = 0;
    OV_U32_AT(player, 4) = 0;
    OV_U32_AT(player, 8) = 0;
    OV_U32_AT(player, 12) = 0;
    OV_U32_AT(player, 16) = 0;
    OV_U32_AT(player, 20) = 0;
    OV_U32_AT(player, 24) = 0;
    OV_U32_AT(player, 1096) = 0;
    OV_U32_AT(player, 1172) = 0;
    OV_U32_AT(player, 1176) = 0;
    OV_U32_AT(player, 1180) = 0;
    OV_U32_AT(player, 1184) = 0;
    OV_U32_AT(player, 1188) = 0;
    OV_U32_AT(player, 1192) = 0;
    OV_U32_AT(player, 1196) = 0;
    OV_U32_AT(player, 1200) = 0;
    OV_U32_AT(player, 1204) = 0;
    OV_U32_AT(player, 1208) = 0;
    OV_U32_AT(player, 1212) = 0;
    OV_U32_AT(player, 1216) = 0;
    OV_U32_AT(player, 1220) = 0;
    Mem_FillZeroBytes(player + 72, 0, 1024);
    return player;
}
