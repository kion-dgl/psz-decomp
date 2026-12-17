// FUN_overlay_15__02122334 - readable. matched: src/ov015/FUN_overlay_15__02122334.c
/* Broadcast a UDP packet on port 25000 with the local host IP prefix. */
#define OV_SELF_02122334
#include "psz_ov015_a.h"

int WifiPlayA_UdpBroadcast(void *socket,const void *data,unsigned size){
    WifiPlayA_Local_02122334 local;
    local.address.length=8;local.address.family=2;local.address.ip=~0u;local.address.port=0x1e6;
    SOC_U32to4U8(SOCL_GetHostID(),&local.ip);
    return WifiPlayA_UdpSendToAddr(socket,&local.address,(unsigned)&local.ip,data,size);
}
