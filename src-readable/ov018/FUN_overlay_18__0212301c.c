// FUN_overlay_18__0212301c - readable. matched: src/ov018/FUN_overlay_18__0212301c.c
/* Spawn or re-seed the 3D character preview actor with class models and refresh HUD scale. */
#define OV_SELF_0212301C
#include "psz_ov018.h"

void WirelessMenu_StageSpawnActor(void **stage, WirelessMenuProfileSpawnDesc *src_profile)
{
    WirelessMenuProfileSpawnDesc spawn_desc;
    PSZ_Str16_Init(&spawn_desc.primary_name);
    PSZ_Str16_Init(&spawn_desc.secondary_name);
    WirelessMenu_AppearanceCopyFields(spawn_desc.select, src_profile->select);
    spawn_desc.primary_name = src_profile->primary_name;
    spawn_desc.secondary_name = src_profile->secondary_name;
    spawn_desc.flags[0] = src_profile->flags[0];
    spawn_desc.flags[1] = src_profile->flags[1];
    spawn_desc.flags[2] = src_profile->flags[2];
    spawn_desc.flags[3] = src_profile->flags[3];
    if (!stage[5]) {
        stage[5] = QuestActorFx_Spawn(&spawn_desc, 0, 1);
        OV_PTR(unsigned int *, stage)[12] |= 1;
        QuestActorFx_SetSlotModel(stage[5], 0,
                                  ShopStateArray_Get(g_WirelessMenu_ClassModelTable, src_profile->select[0] * 2));
        QuestActorFx_SetSlotModel(stage[5], 1,
                                  ShopStateArray_Get(g_WirelessMenu_ClassModelTable, src_profile->select[0] * 2 + 1));
        FieldNpcObj_SelectModelVariant(stage[5], 0);
        WirelessMenu_StageUpdateHudScale(stage);
    } else {
        EntityObj_ResetAndSeedTemplate(stage[5], &spawn_desc);
        FieldNpcObj_SelectModelVariant(stage[5], 0);
        WirelessMenu_StageUpdateHudScale(stage);
    }
}
