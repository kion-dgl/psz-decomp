// FUN_overlay_15__02120760 - readable. matched: src/ov015/FUN_overlay_15__02120760.c
/* Bind a socket via SOC_Bind with length-prefixed sockaddr. */
#define OV_SELF_02120760
#include "psz_ov015_a.h"

int WifiPlayA_SockBind(void *socket,unsigned char *address,unsigned length){
    *address=(unsigned char)length;
    return SOC_Bind(socket,address);
}
