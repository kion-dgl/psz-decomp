// FUN_overlay_12__02121834 - readable. matched: src/ov012/FUN_overlay_12__02121834.c
/* Request game state transition 11 once screen fades and events are idle. */
#define OV_SELF_02121834
#include "psz_ov012_a.h"

int CityFacA_GuildRequestFieldExit(void *unused_receiver) {if(!ScreenFade_IsAnyActive()&&GameStateManager_GetInstance()[2]==-1) {GameStateManager_RequestTransition(GameStateManager_GetInstance(),11,1);return 1;}return 0;}
