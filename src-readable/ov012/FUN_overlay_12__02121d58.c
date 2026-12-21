// FUN_overlay_12__02121d58 - readable. matched: src/ov012/FUN_overlay_12__02121d58.c
/* Clear pending prompt state fields and synchronize the active flag. */
#define OV_SELF_02121D58
#include "psz_ov012_a.h"

void *CityFacA_GuildResetPromptState(char *self) { OV012A_DEREF_U32(self+ 3216)=0; OV012A_DEREF_U32(self+ 3224)=0; OV012A_DEREF_U32(self+ 88)=OV012A_DEREF_U32(self+ 3224); return self; }
