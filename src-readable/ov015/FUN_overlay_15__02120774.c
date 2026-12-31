// FUN_overlay_15__02120774 - readable. matched: src/ov015/FUN_overlay_15__02120774.c
/* Convert a 32-bit integer from host to network byte order. */
#define OV_SELF_02120774
#include "psz_ov015_a.h"

unsigned int WifiPlayA_Htonl(unsigned int v) {return ((v>>24)&255)|((v>>8)&0xff00)|((v<<8)&0xff0000)|((v<<24)&0xff000000);}
