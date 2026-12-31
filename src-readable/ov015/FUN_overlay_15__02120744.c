// FUN_overlay_15__02120744 - readable. matched: src/ov015/FUN_overlay_15__02120744.c
/* Send a UDP datagram via SOC_SendTo with length-prefixed sockaddr. */
#define OV_SELF_02120744
#include "psz_ov015_a.h"

int WifiPlayA_SockSendTo(void *socket,void *data,unsigned count,unsigned flags,unsigned char *address,unsigned length){
    *address=(unsigned char)length;
    return SOC_SendTo(socket,data,count,flags,address);
}
