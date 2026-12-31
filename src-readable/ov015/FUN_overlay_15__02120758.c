// FUN_overlay_15__02120758 - readable. matched: src/ov015/FUN_overlay_15__02120758.c
/* Open a network socket via SOC_Socket. */
#define OV_SELF_02120758
#include "psz_ov015_a.h"

int WifiPlayA_SockOpen(int family,int type,int unused_protocol) { return SOC_Socket(family,type); }
