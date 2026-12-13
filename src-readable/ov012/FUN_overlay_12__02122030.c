// FUN_overlay_12__02122030 - readable. matched: src/ov012/FUN_overlay_12__02122030.c
/* Reset the shared text overlay when destroying the NPC recruitment menu. */
#define OV_SELF_02122030
#define OV012A_V_CITYFACA_OVERLAYTEXT_CLEAR_1
#include "psz_ov012_a.h"

char *CityFacA_NpcMenuDtor(char *self)
{
    CityFacA_OverlayText_Clear(self);
    return self;
}
