// FUN_overlay_11__02122c54 - readable. matched: src/ov011/FUN_overlay_11__02122c54.c
/* Spawn or hot-reload the 3D character preview actor from the draft appearance, preserving animation frame. */
#define OV_SELF_02122C54
#include "psz_ov011.h"

void CharCreate_PreviewSyncActor(void **preview, CharCreateActorSpawnDesc *draft_desc)
{
    CharCreateActorSpawnDesc spawn_desc;

    PSZ_Str16_Init(&spawn_desc.name_primary);
    PSZ_Str16_Init(&spawn_desc.name_backup);
    CharCreate_AppearanceCopyBytes8(spawn_desc.appearance, draft_desc->appearance);
    spawn_desc.name_primary = draft_desc->name_primary;
    spawn_desc.name_backup = draft_desc->name_backup;
    spawn_desc.race_class[0] = draft_desc->race_class[0];
    spawn_desc.race_class[1] = draft_desc->race_class[1];
    spawn_desc.race_class[2] = draft_desc->race_class[2];
    spawn_desc.race_class[3] = draft_desc->race_class[3];
    if (!preview[5]) {
        preview[5] = QuestActorFx_Spawn(&spawn_desc, 0, 1);
        OV_PTR(unsigned int *, preview)[12] |= 1u;
        CharCreate_PreviewSetClassWeapons(preview, draft_desc->appearance[0]);
        FieldNpcObj_SelectModelVariant(preview[5], 0);
        CharCreate_PreviewApplyCameraScale(preview);
    } else {
        int cur_variant = OV_S32_AT(preview[5], 0xf8);
        void *model_obj = OV_VPTR_AT(preview[5], 0x8c);
        int anim_frame = 0;
        if (model_obj)
            anim_frame = Model_GetAnimFrame(model_obj, 0);
        EntityObj_ResetAndSeedTemplate(preview[5], &spawn_desc);
        FieldNpcObj_SelectModelVariant(preview[5], cur_variant);
        model_obj = OV_VPTR_AT(preview[5], 0x8c);
        if (model_obj)
            G9Model_SetAnimFrame(model_obj, 0, anim_frame);
        CharCreate_PreviewApplyCameraScale(preview);
    }
}
