// FUN_overlay_22__0219f3e4 - readable. matched: src/ov022/FUN_overlay_22__0219f3e4.c
/* Compute a split/combine anchor coordinate, send packet opcode 5, and echo locally. */
#define OV_SELF_0219F3E4
#include "psz_ov022.h"

void BossMech_ActorSendSplitAnchor(unsigned char *self, int mode)
{
    BossMechVec3 pos;
    unsigned char packet[24];
    BossMechCoords4 coords;
    unsigned char mobius_cmd[4], chaos_cmd[4];
    unsigned char *owner;
    int local;
    BossMech_NetZeroCoords4(&coords);
    BossMech_NetCmd4Init(mobius_cmd);
    BossMech_NetCmd4InitU8(chaos_cmd);
    switch (mode) {
    case 1:
        if (*OV_PTR(void **, (self + 16))) BossMech_CtrlPickRandomTile(*OV_PTR(void **, (self + 16)), &coords.x, &coords.y);
        g_Prng64State.state = g_Prng64State.multiplier * g_Prng64State.state + g_Prng64State.increment;
        coords.z = (unsigned char)(((unsigned long long)(unsigned int)(g_Prng64State.state >> 32) * 256) >> 32);
        BossMech_MobiusPackPair(mobius_cmd, 5, -1);
        BossMech_ChaosPackPair(chaos_cmd, 5, -1);
        break;
    case 2:
        pos = g_ZeroVec3Const;
        owner = *OV_PTR(unsigned char **, (self + 16));
        if (owner && *(int *)(owner + 52)) pos = *(const BossMechVec3 *)(*OV_PTR(unsigned char **, (owner + 56)) + 16);
        local = (int)((unsigned)pos.x + 2048u);
        coords.x = local / 4096;
        local = (int)((unsigned)pos.z + 2048u);
        coords.y = local / 4096;
        coords.z = 0;
        BossMech_MobiusPackPair(mobius_cmd, 7, -1);
        BossMech_ChaosPackPair(chaos_cmd, 8, -1);
        break;
    case 3:
        break;
    }
    BossMech_NetPacketInitHdr(packet);
    BossMech_NetZeroCoords4(packet + 12);
    BossMech_NetCmd4Init(packet + 16);
    BossMech_NetCmd4InitU8(packet + 20);
    BossMech_NetPacketSetMeta(packet, 5, 24);
    *(int *)(packet + 4) = *(int *)(self + 12);
    packet[12] = coords.x;
    packet[13] = coords.y;
    packet[14] = coords.z;
    packet[15] = coords.w;
    BossMech_NetCopyCmd4A(packet + 16, mobius_cmd);
    BossMech_NetCopyCmd4B(packet + 20, chaos_cmd);
    NetSession_SendPacket(packet);
    if ((((GameConfig_GetMode(g_GameLinkConfig) == 1 && GameConfig_IsLocalPlayerContext(g_GameLinkConfig) == 1) ? BOSSMECH_E1 : BOSSMECH_E0)) == 1)
        BossMech_ActorRecvSplitAnchor(self, packet);
}
