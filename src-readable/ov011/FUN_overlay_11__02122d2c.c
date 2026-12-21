// FUN_overlay_11__02122d2c - readable. matched: src/ov011/FUN_overlay_11__02122d2c.c
/* Switch the visible starter Mag preview actor, positioning it relative to the character's shoulder joint. */
#define OV_SELF_02122D2C
#include "psz_ov011.h"

void CharCreate_PreviewSyncMag(unsigned char *preview, CharCreateDraft *draft)
{
    void *prev_anim = 0;
    unsigned char *mag_actor, *char_model;
    int attach_off[3], joint_mtx[12], joint_rot[9];
    CharCreateVec3 mag_pos;
    int jx, jy, jz;
    unsigned int mag_slot = preview[16];

    if (mag_slot < CHARCREATE_MAG_COLOR_COUNT
        && (mag_actor = OV_PTR_AT(unsigned char *, preview + 24, mag_slot * 4u)) != 0) {
        OV_U32_AT(mag_actor, 228) |= 1u;
        mag_actor = OV_PTR_AT(unsigned char *, preview + 24, preview[16] * 4u);
        if (OV_VPTR_AT(mag_actor, 48))
            prev_anim = OV_VPTR(Model_GetAnimFrame(OV_VPTR_AT(mag_actor, 48), 0));
    }

    mag_slot = draft->mag_and_pad[0];
    if (mag_slot < CHARCREATE_MAG_COLOR_COUNT && OV_VPTR_AT(preview + 24, mag_slot * 4u)) {
        OV_U32_AT(preview, 48) |= 1u;
        mag_slot = draft->mag_and_pad[0];
        if (!(OV_U32_AT(preview, 44) & (1u << mag_slot)) && OV_VPTR_AT(preview, 20)) {
            char_model = OV_PTR_AT(unsigned char *, OV_VPTR_AT(preview, 20), 140);
            if (char_model && OV011_ENUM_TEST(OV_U32_AT(char_model, 24) & 2u)) {
                MagParamDB_GetAttachOffset(attach_off, 0);
                jx = 0;
                jy = 4096;
                jz = 0;
                if (G10_ModelGetJointTransform(char_model, 9, joint_mtx, joint_rot)) {
                    jx = joint_mtx[9];
                    jy = joint_mtx[10];
                    jz = joint_mtx[11];
                }
                if (jx <= 2048) {
                    mag_pos.x = OV_U32(jx) + attach_off[0];
                    mag_pos.y = OV_U32(jy) + attach_off[1];
                    mag_pos.z = OV_U32(jz) + attach_off[2];
                    mag_actor = OV_PTR_AT(unsigned char *, preview + 24, draft->mag_and_pad[0] * 4u);
                    OV_PTR_AT(CharCreateVec3, mag_actor, 92) = mag_pos;
                    OV_U32_AT(preview, 44) |= 1u << draft->mag_and_pad[0];
                }
            }
        }
        if (OV_U32_AT(preview, 44) & (1u << draft->mag_and_pad[0])) {
            mag_actor = OV_PTR_AT(unsigned char *, preview + 24, draft->mag_and_pad[0] * 4u);
            OV_U32_AT(mag_actor, 228) &= ~1u;
            if (g_CharCreate_ModeFlags[1] == 1) {
                mag_actor = OV_PTR_AT(unsigned char *, preview + 24, draft->mag_and_pad[0] * 4u);
                OV_U32_AT(mag_actor, 228) |= 1u;
            }
            OV_U32_AT(preview, 48) &= ~1u;
            AuraFxBase_SetAllAnimFrames(OV_VPTR_AT(preview + 24, draft->mag_and_pad[0] * 4u), prev_anim);
        }
    }
}
