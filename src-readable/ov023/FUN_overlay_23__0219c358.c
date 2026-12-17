// FUN_overlay_23__0219c358 - readable. matched: src/ov023/FUN_overlay_23__0219c358.c
/* Choose a randomized Mother maneuver command and broadcast it. */
#define OV_SELF_0219C358
#define OV023_CUSTOM_MOVE_DURS
#define OV023_CUSTOM_RAND_RANGE
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherPickNextMove(int *ai_host)
{
    void *actor_obj = OV_VPTR(ai_host[1]);
    int *move_ctx = OV_PTR(int *, OV023_PTR_ADD(ai_host, 140));
    EnemyTowerMovePayloadU8 cmd_pkt;

    EnemyTower_MotherResetMoveCmd(&cmd_pkt);
    cmd_pkt.words[0] = move_ctx[18];
    cmd_pkt.words[1] = move_ctx[20];
    cmd_pkt.words[2] = SaveUtil_RandInRange(&g_EnemyTower_MotherMoveDur5, &g_EnemyTower_MotherMoveDur4);
    cmd_pkt.words[3] = SaveUtil_RandInRange(&g_EnemyTower_MotherMoveDur3, &g_EnemyTower_MotherMoveDur2);
    cmd_pkt.words[4] = SaveUtil_RandInRange(&g_EnemyTower_MotherMoveDur1, &g_EnemyTower_MotherMoveDur0);
    cmd_pkt.bytes[0] = OV_U8(g_EnemyTower_MotherMoveWeightTable[FieldRand_Mod(5)]);
    cmd_pkt.bytes[1] = OV_U8(FieldRand_Mod(3) + 1);
    EnemyTower_MotherSendMovePkt(actor_obj, &cmd_pkt);
}

#ifdef __cplusplus
}
#endif
