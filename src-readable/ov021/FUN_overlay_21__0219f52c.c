// FUN_overlay_21__0219f52c - readable. matched: src/ov021/FUN_overlay_21__0219f52c.c
/* Bind the captured player actor and notify party state on entering Grab Hold. */
#define OV_SELF_0219F52C
#include "psz_ov021.h"

typedef void (*Action)(void *);
void BossOctoDiablo_State09GrabHoldEnter(unsigned int *self) {
    char *owner = OV_CPTR(self[2]);
    void *sub = OV_VPTR(self[1]);
    void *player;
    self[7] = OV_U32_AT(owner, 0x8c);
    OV_U32_AT(owner, 0xa4) = 0;
    BossOctoDiablo_SetCoreHitFlags(sub, 0);
    OV_U32_AT(owner, 0xf8) = 0;
    player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, self[7]));
    if (player) {
        G10_ActorGetWorldPos(self[7], self + 4);
        G8Actor_BeginWarp(player);
        PartyActor_NotifyLeave(self[7], 1);
        if (self[7] == G10_LocalPlayerGetId()) {
            void *global = g_BossOctoDiablo_FieldPropMgr;
            OV021_CALL_VT_SLOT(global, 45);
        }
    }
    self[3] = 0;
    self[8] = 0;
}
