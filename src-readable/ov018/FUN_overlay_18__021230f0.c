// FUN_overlay_18__021230f0 - readable. matched: src/ov018/FUN_overlay_18__021230f0.c
/* Position the selected Mag model at the preview character's shoulder joint and toggle visibility. */
#define OV_SELF_021230F0
#include "psz_ov018.h"

void WirelessMenu_StageAttachMag(unsigned char *stage, unsigned char *profile_bytes)
{
    unsigned int mag_idx = stage[16];
    unsigned char *mag_fx, *actor_obj, *model_comp;
    WirelessMenuVec3 attach_off;
    int joint_mtx[12], joint_rot[9];
    WirelessMenuVec3 world_pos;
    int pos_x, pos_y, pos_z;
    if (mag_idx < 5) {
        mag_fx = OV_OFF_T(unsigned char *, stage, 24)[mag_idx];
        if (mag_fx)
            OV_U32_AT(mag_fx, 228) |= 1;
    }
    mag_idx = profile_bytes[44];
    if (mag_idx >= 5)
        return;
    if (!OV_OFF_T(unsigned char *, stage, 24)[mag_idx])
        return;
    OV_U32_AT(stage, 48) |= 1;
    actor_obj = OV_PTR_AT(unsigned char *, stage, 20);
    if (!actor_obj)
        return;
    model_comp = OV_PTR_AT(unsigned char *, actor_obj, 140);
    if (!model_comp)
        return;
    if (OV_BOOL_TEST(OV_U32_AT(model_comp, 24) & 2) == 0)
        return;
    MagParamDB_GetAttachOffset(&attach_off, 0);
    pos_x = 0;
    pos_y = 4096;
    pos_z = 0;
    if (G10_ModelGetJointTransform(model_comp, 9, joint_mtx, joint_rot)) {
        pos_x = joint_mtx[9];
        pos_y = joint_mtx[10];
        pos_z = joint_mtx[11];
    }
    if (pos_x > 2048)
        return;
    world_pos.x = pos_x + attach_off.x;
    world_pos.y = pos_y + attach_off.y;
    world_pos.z = pos_z + attach_off.z;
    mag_fx = OV_OFF_T(unsigned char *, stage, 24)[profile_bytes[44]];
    *OV_OFF_T(WirelessMenuVec3, mag_fx, 92) = world_pos;
    mag_fx = OV_OFF_T(unsigned char *, stage, 24)[profile_bytes[44]];
    OV_U32_AT(mag_fx, 228) &= ~1u;
    if (g_WirelessMenu_OptionsFlags.flags[1] == 1) {
        mag_fx = OV_OFF_T(unsigned char *, stage, 24)[profile_bytes[44]];
        OV_U32_AT(mag_fx, 228) |= 1;
    }
    OV_U32_AT(stage, 48) &= ~1u;
}
