// FUN_overlay_23__021999fc - readable. matched: src/ov023/FUN_overlay_23__021999fc.c
/* Allocate and construct a Mother mini-boss actor. */
#define OV_SELF_021999FC
#include "psz_ov023.h"

void *EnemyTower_MotherCreate(unsigned int a,unsigned int b) { void *slot_ptr=psz_new(232); if(slot_ptr)return EnemyTower_MotherCtor(slot_ptr,a,b); return slot_ptr; }
