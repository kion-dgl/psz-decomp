// FUN_overlay_29__02199a8c - readable. matched: src/ov029/FUN_overlay_29__02199a8c.c
/* Assign follower formation slot and mirror Akorse's broadcast squad command. */
#define OV_SELF_02199A8C
#include "psz_ov029.h"

void EnemyArca_KorseAiSyncFollowerOrder(EnemyArcaKorseAi *ai)
{
    void *state_map[6];
    if (ai->formation_slot == ENEMY_ARCA_HANDLE_NONE) {
        ai->formation_slot = g_EnemyArca_KorseOrder.next_slot % 4;
        g_EnemyArca_KorseOrder.next_slot++;
    }
    if (ai->last_synced_order != g_EnemyArca_KorseOrder.command) {
        FbMem_ZeroBytes(state_map, 24u);
        state_map[1] = ai->state_strafe;
        state_map[2] = ai->state_strafe;
        state_map[3] = ai->state_shoot;
        state_map[4] = ai->state_flinch;
        state_map[5] = ai->state_panic;
        if (state_map[g_EnemyArca_KorseOrder.command]) {
            StageStateMachine_QueueNext(ai, state_map[g_EnemyArca_KorseOrder.command]);
            ai->last_synced_order = g_EnemyArca_KorseOrder.command;
        }
    }
}
