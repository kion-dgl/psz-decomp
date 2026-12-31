// FUN_overlay_22__021a027c - readable. matched: src/ov022/FUN_overlay_22__021a027c.c
/* Destroy all phase states and sub-actors, run base host dtor, and free memory. */
#define OV_SELF_021A027C
#include "psz_ov022.h"

void *BossMech_CtrlDeletingDtor(unsigned *self)
{
    self[0]=((unsigned int)g_BossMech_CtrlVtable);
    if(self[28]) {
        if(self[28])BOSSMECH_VCALL0(OV_VPTR(self[28]), 4);
        self[28]=0;
    }
    if(self[27]) {
        if(self[27])BOSSMECH_VCALL0(OV_VPTR(self[27]), 4);
        self[27]=0;
    }
    if(self[26]) {
        if(self[26])BOSSMECH_VCALL0(OV_VPTR(self[26]), 4);
        self[26]=0;
    }
    if(self[25]) {
        if(self[25])BOSSMECH_VCALL0(OV_VPTR(self[25]), 4);
        self[25]=0;
    }
    if(self[12]) {
        if(self[12])BOSSMECH_VCALL0(OV_VPTR(self[12]), 1);
        self[12]=0;
    }
    if(self[13]) {
        if(self[13])BOSSMECH_VCALL0(OV_VPTR(self[13]), 1);
        self[13]=0;
    }
    if(self[14]) {
        if(self[14])BOSSMECH_VCALL0(OV_VPTR(self[14]), 1);
        self[14]=0;
    }
    StageStateHost_DtorB(self);
    psz_delete(self);
    return self;
}
