// FUN_overlay_20__0219b9f4 - readable. matched: src/ov020/FUN_overlay_20__0219b9f4.c
/* Teleport Reyburn to the sky-orbit entry point and start high-speed flight animation. */
#define OV_SELF_0219B9F4
#include "psz_ov020.h"

void BossReyburn_SkyOrbitEnter(unsigned char *state_bytes)
{
    unsigned char *host_bytes = OV_PTR(unsigned char *, OV_VPTR_AT(state_bytes, 8));
    unsigned char *cmd_cfg = host_bytes + 48;
    unsigned char *owner_actor = OV_PTR(unsigned char *, OV_VPTR_AT(state_bytes, 4));
    unsigned short heading;
    if (OV_S8_AT(cmd_cfg, 28)) {
        OV020_VEC3_AT(owner_actor, 56) = g_BossReyburn_SkyOrbitStartVec;
        heading = 32768;
    } else {
        BossReyburnVec3 mirrored = g_BossReyburn_SkyOrbitStartVec;
        mirrored.z = -mirrored.z;
        OV020_VEC3_AT(owner_actor, 56) = mirrored;
        heading = 0;
    }
    OV_U16_AT(owner_actor, 68) = heading;
    OV_S32_AT(state_bytes, 16) = OV_S32_AT(cmd_cfg, 4);
    BossReyburn_SetAirborneFlag(owner_actor, 1);
    BossReyburn_FlightSetAutoRoll(owner_actor, 1);
    StageEvent_StartTrack(owner_actor, 0, 18, 5120, 0);
    OV_S32_AT(state_bytes, 12) = 2;
    OV_S32_AT(host_bytes, 144) = 1;
}
