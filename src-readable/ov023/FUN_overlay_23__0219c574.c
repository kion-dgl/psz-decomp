// FUN_overlay_23__0219c574 - readable. matched: src/ov023/FUN_overlay_23__0219c574.c
/* Free all dynamically allocated Mother state-transition queue tables. */
#define OV_SELF_0219C574
#include "psz_ov023.h"

void EnemyTower_MotherQueueDtor(int *p) {int slot_idx;void **a;if(p[57]){for(slot_idx=0;slot_idx<p[58];slot_idx++){a=OV_PTR(void **, p[57]);if(a[slot_idx*2]){psz_delete_buf(a[slot_idx*2]);(OV_PTR(void **, p[57]))[slot_idx*2]=0;}}if(p[57]){psz_delete_buf(OV_VPTR(p[57]));p[57]=0;}}}
