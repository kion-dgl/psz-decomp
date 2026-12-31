// FUN_overlay_12__02121c1c - readable. matched: src/ov012/FUN_overlay_12__02121c1c.c
/* Destroy and free the optional NPC recruitment menu child if present. */
#define OV_SELF_02121C1C
#include "psz_ov012_a.h"

void CityFacA_GuildDestroyNpcMenu(char *p) {void *child=OV012A_DEREF_VPTR(p+3016);if(child){if(child){CityFacA_NpcMenuDtor(child);psz_delete(child);}OV012A_DEREF_VPTR(p+3016)=0;}}
