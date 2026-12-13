// FUN_overlay_20__0219e1bc - readable. matched: src/ov020/FUN_overlay_20__0219e1bc.c
/* Launch a homing meteor trail aimed toward the specified target actor ID. */
#define OV_SELF_0219E1BC
#include "psz_ov020.h"

void BossReyburn_MeteorCtrlLaunch(int *actor_words, int target_id)
{
    BossReyburnMeteorFrame frame;
    int *meteor_words = OV_PTR(int *, actor_words[56]);
    unsigned int heading_angle;
    BossReyburn_MeteorCtrlReset(meteor_words);
    if (G10_ActorGetWorldPos(target_id, &frame.position)) {
        G10_Vec3Sub(&frame.difference, &frame.position, &g_BossReyburn_ZeroVec3);
        frame.difference.y = 0;
        if (BossReyburn_Vec3MagSqFx(&frame.difference) > 0) {
            G8Vec3_NormalizeInPlace(&frame.difference);
            heading_angle = FX_AcosIdx(frame.difference.z);
            if (frame.difference.x < 0)
                heading_angle = OV_U16(65536 - heading_angle);
        } else
            heading_angle = 0;
        OV_U16_AT(meteor_words, 12) = heading_angle;
        meteor_words[4] = target_id;
        meteor_words[7] = 1;
        meteor_words[8] = 1;
        meteor_words[9] = g_BossReyburn_MeteorParams[0];
        meteor_words[10] = 30720;
        meteor_words[11] = g_BossReyburn_MeteorParams[4];
        OV_U16_AT(meteor_words, 48) = 546;
    }
}
