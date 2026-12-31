// FUN_overlay_15__021206dc - readable. matched: src/ov015/FUN_overlay_15__021206dc.c
/* Receive a UDP datagram via SOC_RecvFrom with length-prefixed sockaddr. */
#define OV_SELF_021206DC
#include "psz_ov015_a.h"

int WifiPlayA_SockRecvFrom(void *socket,void *data,unsigned count,unsigned flags,unsigned char *address,unsigned *length){
    *address=(unsigned char)*length;
    return SOC_RecvFrom(socket,data,count,flags,address);
}
