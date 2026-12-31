// FUN_overlay_11__02122a70 - readable. matched: src/ov011/FUN_overlay_11__02122a70.c
/* Construct the 3D preview stage, load its background, spawn the player preview actor and 5 starter Mag actors. */
#define OV_SELF_02122A70
#define OV011_ARM_ZERO_BYTES
#include "psz_ov011.h"

#pragma opt_propagation off
#pragma opt_common_subs off
void *CharCreate_PreviewCtor(int *preview)
{
    unsigned int mag_item[4];
    unsigned char mag_idx;
    int zero_val; char *mag_actor;

    preview[0] = OV_S32(g_CharCreate_PreviewVtable);
    G2dBgLayer_Ctor(preview + 1);
    preview[5] = 0;
    FbMem_ZeroBytes(preview + 6, 20);
    preview[11] = 0;
    preview[12] = 0;
    preview[13] = 0;
    CharCreate_PreviewSetupBg(preview, 0);
    CharCreate_PreviewSyncActor(preview, &g_CharCreate_Draft);
    CharCreate_AppearanceSnapshotCopy(preview + 2, &g_CharCreate_Draft);
    WeaponArchive_Acquire();
    mag_idx = 0;
    zero_val = 0;
    do {
        int byte_off = mag_idx * 4;
        OV_S32_AT(OV_CPTR(preview) + byte_off, 24) = zero_val;
        G8Item_InitBaseParams(mag_item, zero_val, mag_idx);
        {
            char *slot_base = OV_CPTR(preview) + byte_off;
            mag_actor = OV_CPTR(AuraFxBase_Create(mag_item, g_CharCreate_DefaultMagReq));
            OV_PTR_AT(char *, slot_base, 24) = mag_actor;
            OV_U32_AT(mag_actor, 228) |= 1u;
        }
        mag_idx++;
    } while (mag_idx < CHARCREATE_MAG_COLOR_COUNT);
    return preview;
}
