// FUN_overlay_12__0212b270 - readable. matched: src/ov012/FUN_overlay_12__0212b270.c
/* Handle an incoming trade invite packet, accepting or rejecting if busy. */
#define OV_SELF_0212B270
#include "psz_ov012_b.h"

void CityFacB_TradeNet_OnInvitePacket(const short *message) {
    int *self=g_CityFacB_TradeMgrPtr.field_0;
    int subject,sender;
    if(self && CityFacB_TradePacket_HasValidSlots(message)) {
        subject=message[3];
        sender=message[2];
        if(subject==G8NetMode_GetLocalSlot(OV_VPTR(g_Arm9_NetSessionCtx)) && sender!=G8NetMode_GetLocalSlot(OV_VPTR(g_Arm9_NetSessionCtx))) {
            if(self[16]==1 && self[111]==-1) {
                self[112]=1;
                self[111]=sender;
            } else if(self[111]!=sender)CityFacB_TradeNet_SendBusyReject(sender);
        }
    }
}
