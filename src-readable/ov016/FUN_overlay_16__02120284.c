// FUN_overlay_16__02120284 - readable. matched: src/ov016/FUN_overlay_16__02120284.c
/* Construct the movie scene state by clearing mode fields and setting the sprite handle to -1. */
#define OV_SELF_02120284
#include "psz_ov016.h"

void MovieSceneState_Ctor(unsigned int *scene_state)
{
    scene_state[0] = 0;
    scene_state[1] = 0;
    scene_state[2] = ~0u;
}
