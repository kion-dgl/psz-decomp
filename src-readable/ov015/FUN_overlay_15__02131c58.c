// FUN_overlay_15__02131c58 - readable. matched: src/ov015/FUN_overlay_15__02131c58.c
/* Copy active working profile back to its NVRAM slot and flush to flash. */
#define OV_SELF_02131C58
#include "psz_ov015_b.h"

void WifiPlayB_CommitActiveProfile(void){
    unsigned char *base=g_WifiPlayB_NvramCtx;
    unsigned char *source=base+1024;
    unsigned offset=OV_U32(source[244])<<8;
    unsigned char *destination=base+offset;
    unsigned i;
    *(WifiPlayB_02131C58_Copy_overlay_15__02131c58_1_240 *)(destination)=*(const WifiPlayB_02131C58_Copy_overlay_15__02131c58_1_240 *)(source);
    if(source[245]){
        AT1_MI_CpuFill8(destination+192,0,4);
        AT1_MI_CpuFill8(destination+196,0,4);
        destination[208]=0;
    }else{
        AT1_MI_CpuCopy8(source+192,destination+192,4);
        AT1_MI_CpuCopy8(source+196,destination+196,4);
        destination[208]=OV_U8(DwcNet_CountMaskBits(source+240));
    }
    if(source[246])AT1_MI_CpuFill8(destination+200,0,8);
    else AT1_MI_CpuCopy8(source+200,destination+200,8);
    WifiPlayB_FlushNvramSlot(source[244]);
}
