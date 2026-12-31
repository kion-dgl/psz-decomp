// FUN_overlay_31__02198b24 - readable. matched: src/ov031/FUN_overlay_31__02198b24.c
/* Update Blade entry state: staggered descent, landing ring fx, and transition to idle. */
#define OV_SELF_02198B24
#include "psz_ov031.h"

void BossMother_BladeEntryUpdate(BossMotherEntryState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    int channel = blade->anim_channel, scale;
    unsigned int float_bits;
    BossMotherVec3 disp, next_pos;

    switch (state->step) {
    case 0:
        state->base_pos = blade->pos;
        state->base_pos.y = g_BossMother_EntryDropY;
        state->step = 1;
        state->countdown = g_BossMother_EntryDropDelays[blade->blade_slot];
        break;
    case 1:
        if (state->countdown == 0) {
            StageEvent_StartTrack(blade, channel, 2, BOSS_MOTHER_FX_ONE, 0);
            BossMother_BladePlayRiseSfx(blade);
            state->step = 2;
            state->countdown = 10;
        }
        --state->countdown;
        break;
    case 2:
        disp = g_BossMother_EntryDropOffset;
        if (state->countdown)
            float_bits = SoftFloat_Mul(BOSS_MOTHER_HALF_FLOAT_BITS, SoftFloat_FromUint(OV_U32(state->countdown) << 12));
        else
            float_bits = SoftFloat_Div(SoftFloat_FromUint(OV_U32(state->countdown) << 12), BOSS_MOTHER_HALF_FLOAT_BITS);
        scale = SoftFloat_ToInt(float_bits);
        disp.x = OV031_FX_MUL(disp.x, scale);
        disp.y = OV031_FX_MUL(disp.y, scale);
        disp.z = OV031_FX_MUL(disp.z, scale);
        vec3_set(&next_pos, state->base_pos.x + disp.x, state->base_pos.y + disp.y, state->base_pos.z + disp.z);
        blade->pos = next_pos;
        if (state->countdown == 0) {
            blade->pos = state->base_pos;
            BossMother_BladePlayLandSfx(blade);
            state->step = 3;
        }
        --state->countdown;
        break;
    case 3:
        if (OV_U32(state->elapsed) >= 170) {
            StageEvent_StartTrack(blade, channel, 3, BOSS_MOTHER_FX_ONE, 0);
            BossMother_BladeSpawnRingFx(blade);
            state->step = 4;
        }
        break;
    case 4:
        if (OV_U32(state->elapsed) >= 210) {
            BossMother_BladeAiQueueCmd(state->ai_ctrl, 1);
            state->step = 5;
        }
        break;
    case 5:
        break;
    }
    ++state->elapsed;
}
