// FUN_overlay_15__0212231c - readable. matched: src/ov015/FUN_overlay_15__0212231c.c
/* Send a UDP packet to a specified socket address via SOC_SendTo. */
#define OV_SELF_0212231C
#define OV015A_V_SOC_SENDTO_1
#include "psz_ov015_a.h"

int WifiPlayA_UdpSendToAddr(void *socket,const void *address,unsigned unused,const void *data,unsigned size){
    int status_code=SOC_SendTo(socket,data,size,0,address);
    if(status_code<0)status_code=-4;
    return status_code;
}
