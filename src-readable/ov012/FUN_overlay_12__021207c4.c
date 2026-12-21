// FUN_overlay_12__021207c4 - readable. matched: src/ov012/FUN_overlay_12__021207c4.c
/* Clear guild counter BG VRAM and destroy both background layer holders. */
#define OV_SELF_021207C4
#define OV012A_V_CRT_DESTROY_ARRAY_1
#define OV012A_V_UIV6_TOUCHMENUBASEDTOR_2
#include "psz_ov012_a.h"

void *CityFacA_GuildBgHolderDtor(void *p) {CityFacA_GuildBgClearVram(p);crt_destroy_array(p,2,4,OV_VPTR((unsigned int)UiV6_TouchMenuBaseDtor));return p;}
