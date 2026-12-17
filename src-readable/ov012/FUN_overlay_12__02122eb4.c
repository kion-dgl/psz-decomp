// FUN_overlay_12__02122eb4 - readable. matched: src/ov012/FUN_overlay_12__02122eb4.c
/* Free the backing halfword array of a keycode grid and clear its pointer. */
#define OV_SELF_02122EB4
#include "psz_ov012_a.h"

void *CityFacA_KeyGridFree(void **self) { if(self[0]) { psz_delete_buf(self[0]); self[0]=0; } return self; }
