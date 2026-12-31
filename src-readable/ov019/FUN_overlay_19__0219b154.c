// FUN_overlay_19__0219b154 - readable. matched: src/ov019/FUN_overlay_19__0219b154.c
/* Forward hits on parts 3-6 to the matching orbit orb and broadcast flinch/phase-threshold reactions on HP milestones. */
#define OV_SELF_0219B154
#include "psz_ov019.h"

void BossDarkFalz_AiOnDamaged(char *ai_ctrl, char *hit_info, signed char *hit_event)
{
    char *actor = OV_PTR_AT(char *, ai_ctrl, 4);
    int part_id = hit_event[9];
    int flinch_kind, max_hp;
    unsigned int cur_hp;
    void *orb_target;
    BossDarkFalzActionCmd flinch_cmd;

    if (part_id >= 3 && part_id <= 6) {
        int orb_slot = part_id - 3;
        flinch_kind = 2;
        if (OV_S8_AT(hit_info, 20) == 0 || OV_S8_AT(hit_info, 20) == 3)
            flinch_kind = 3;
        orb_target = BossDarkFalz_FindOrbitOrbBySlot(actor, orb_slot);
        if (orb_target)
            DF_VCALL_OWNER_INT(orb_target, 5, actor, flinch_kind);
    }
    if (!GameConfig_IsLocalPlayerContext(g_BossDarkFalz_GameConfig))
        return;
    actor = OV_PTR_AT(char *, ai_ctrl, 4);
    max_hp = OV_S16_AT(actor, 24);
    cur_hp = OV_U32_AT(actor, 52);
    flinch_kind = 1;
    if (max_hp > OV_S32(cur_hp << 2)) {
        if (!(OV_U32_AT(ai_ctrl, 0x88) & 4)) {
            flinch_kind = 3;
            OV_U32_AT(ai_ctrl, 0x88) |= 4;
        }
    } else if (max_hp > OV_S32(cur_hp << 1)) {
        if (!(OV_U32_AT(ai_ctrl, 0x88) & 2)) {
            flinch_kind = 2;
            OV_U32_AT(ai_ctrl, 0x88) |= 2;
        }
    }
    if (flinch_kind == 1) {
        OV_U32_AT(ai_ctrl, 0x8c) -= OV_S32(OV_S16_AT(hit_info, 0));
        if (max_hp > OV_S32(OV_U32_AT(ai_ctrl, 0x8c) << 4))
            return;
        OV_U32_AT(ai_ctrl, 0x8c) = 0;
    }
    if (flinch_kind != 1) {
        Mem_FillZeroBytes(&flinch_cmd, 0, 12);
        flinch_cmd.primary_target = -1;
        flinch_cmd.alternate_target = -1;
        Mem_FillZeroBytes(&flinch_cmd, 0, 12);
        flinch_cmd.primary_target = -1;
        flinch_cmd.alternate_target = -1;
        flinch_cmd.kind = flinch_kind;
        flinch_cmd.immediate = 1;
        BossDarkFalz_BroadcastActionCmd(OV_VPTR_AT(ai_ctrl, 4), &flinch_cmd);
    }
}
