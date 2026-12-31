// FUN_overlay_20__02197f98 - readable. matched: src/ov020/FUN_overlay_20__02197f98.c
/* Allocate and construct the BossReyburn AI state host. */
#define OV_SELF_02197F98
#include "psz_ov020.h"

void * BossReyburn_CreateAiHost(void) { void *p=psz_new(300);if(p)p=BossReyburn_AiHostCtor(p);return p; }
