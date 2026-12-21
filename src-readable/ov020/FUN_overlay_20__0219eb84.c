// FUN_overlay_20__0219eb84 - readable. matched: src/ov020/FUN_overlay_20__0219eb84.c
/* Choose left or right tail-whip animation based on target side relative to heading. */
#define OV_SELF_0219EB84
#include "psz_ov020.h"

void BossReyburn_TailWhipEnter(int *state_words)
{
    BossReyburnDirFrame frame;
    int *host_words = OV_PTR(int *, state_words[2]);
    int *owner_actor = OV_PTR(int *, state_words[1]);
    int use_right_anim = 1;
    if (G10_ActorGetWorldPos(host_words[13], &frame.target)) {
        BossReyburnVec3 *actor_pos = OV020_PTR_VEC3(owner_actor + 14);
        unsigned short target_yaw;
        vec3_set(&frame.direction, frame.target.x - actor_pos->x, frame.target.y - actor_pos->y, frame.target.z - actor_pos->z);
        frame.direction.y = 0;
        if (frame.direction.x || frame.direction.y || frame.direction.z)
            StageVec3_NormalizeHw(&frame.direction, &frame.direction);
        target_yaw = FX_AcosIdx(frame.direction.z);
        if (frame.direction.x < 0)
            target_yaw = OV_U16(65536 - target_yaw);
        if (OV_U16(target_yaw - OV_U16_AT(owner_actor, 68)) >= 32768u)
            use_right_anim = 0;
    }
    StageEvent_StartTrack(owner_actor, 0, use_right_anim ? 15 : 14, 4096, 10);
    state_words[3] = 0;
    state_words[4] = 0;
}
