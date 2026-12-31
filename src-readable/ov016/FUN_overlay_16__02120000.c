// FUN_overlay_16__02120000 - readable. matched: src/ov016/FUN_overlay_16__02120000.c
/* Update the FMV scene: check Start skip or completion, tick playback, and run credits or skip sprite. */
#define OV_SELF_02120000
#include "psz_ov016.h"

void MovieScene_Update(void)
{
    MovieSkipSpriteDraw sprite_draw;
    int sprite_handle;
    if (Pad_IsRepeatPressed(8) == 1) {
        QuestTransition_Commit(1);
        return;
    }
    if (!MoviePlayer_IsPlaying(MoviePlayer_GetInstance())) {
        QuestTransition_Commit(1);
        return;
    }
    MoviePlayer_Tick(MoviePlayer_GetInstance());
    if (g_MovieScene_State[0] == 1) {
        MovieCredits_Update(g_MovieCredits_Instance);
        return;
    }
    sprite_handle = g_MovieScene_State[2];
    if (sprite_handle == -1)
        return;
    sprite_draw.glyph = 0;
    sprite_draw.reserved_02 = 0;
    sprite_draw.depth = 0;
    sprite_draw.glyph = 0;
    sprite_draw.pos_y = 0x16c000;
    sprite_draw.pos_x = 0;
    G8Sprite_Draw2D(&sprite_draw, sprite_handle);
}
