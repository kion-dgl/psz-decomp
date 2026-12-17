// FUN_overlay_4__02123ea8 - readable. matched: src/ov004/FUN_overlay_4__02123ea8.c
/* Update the equip candidate list, handling navigation, equip confirm, and cancel. */
#define OV_SELF_02123EA8
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_EquipMenuUpdateCandidates(char *menu)
{
    FieldHudDraw sprite;
    int slot_ctx;
    void *info_win;
    FieldHudEquipActor *actor = 0;
    FieldHudEquipCandCpp *cand;

    BattleItemEntry_Copy(g_FieldHud_EquipSelectedItem, &g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)]);
    g_FieldHud_EquipSelectedBagIdx[0] = g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)].bag_index;
    FieldHud_EquipMenuDrawCandRows(menu);
    FieldHud_EquipMenuMoveCandCursor(menu, OV_OFF_T(int, menu, 224), OV_S32_AT(menu, 244));
    FieldHud_EquipMenuDrawCandCursor(menu, OV_OFF_T(int, menu, 224), OV_S32_AT(menu, 244));
    vec16_zero(&sprite);
    sprite.h[0] = 5;
    G8Minimap_CopyBasePos(sprite.xy, g_FieldHud_EquipDetailOrigin);
    SubHudSprite_Submit(&sprite, OV_S32_AT(menu, 0));

    cand = &g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)];
    info_win = ItemInfoWin_GetInstance();
    slot_ctx = FieldHud_EquipMenuGetSlotCategory(menu, OV_S32_AT(menu, 220));
    ItemInfoSlot_CopyAndSetMeta(info_win, cand, g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)].kind, slot_ctx);

    if (Pad_IsRepeatPressed(2048)) {
        if (OV_S32_AT(menu, 244) > 0 && g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)].kind == 0)
            FieldHud_EquipMenuEnterSubState(menu, 5);
        else
            StageAudio_PlayCue(0, 5, 0, 0, -1);
    }

    if (Pad_IsRepeatPressed(1) && !OV_S32_AT(menu, 248)) {
        if (OV_S32_AT(menu, 244) > 0) {
            if (Item_CanActiveCharEquip(ItemInfoWin_GetInstance(), cand) == 1) {
                StageAudio_PlayCue(0, 0, 0, 0, -1);
                actor = g_FieldHud_LocalPlayerRef;
                if (actor) {
                    if (!FieldHud_EquipMenuIsUnitSlot(menu, OV_S32_AT(menu + 20, OV_S32_AT(menu, 220) * 28))) {
                        cand = &g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)];
                        if (cand->apply_with_idx)
                            (actor->*cand->apply_with_idx)(cand->bag_index);
                        else if (cand->apply_no_idx)
                            (actor->*cand->apply_no_idx)();
                    } else {
                        cand = &g_FieldHud_EquipCandidates[OV_S32_AT(menu, 224)];
                        if (cand->kind == 1)
                            PlayerActor_TriggerShortcut(actor, OV_U8(FieldHud_EquipMenuGetSlotCategory(menu, OV_S32_AT(menu, 220))));
                        else {
                            slot_ctx = FieldHud_EquipMenuGetSlotCategory(menu, OV_S32_AT(menu, 220));
                            ActionActor_EquipSlotItem(actor, cand->bag_index, OV_U8(slot_ctx));
                        }
                    }
                }
                OV_S32_AT(menu, 208) = 1;
            } else
                StageAudio_PlayCue(0, 5, 0, 0, -1);
        } else
            StageAudio_PlayCue(0, 5, 0, 0, -1);
    } else if (Pad_IsRepeatPressed(2)) {
        StageAudio_PlayCue(0, 1, 0, 0, -1);
        OV_S32_AT(menu, 208) = 1;
    }
}

#ifdef __cplusplus
}
#endif
