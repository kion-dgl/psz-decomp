// FUN_overlay_12__0212c27c - readable. matched: src/ov012/FUN_overlay_12__0212c27c.c
/* Construct a confirmation dialog task from its descriptor and register sprites. */
#define OV_SELF_0212C27C
#include "psz_ov012_b.h"

void *CityFacB_ConfirmDlg_Ctor(char *obj, void *parent, const Descriptor *desc) {
    CityFac_Task_Ctor(obj,parent,0);
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_ConfirmDlgVtbl);
    *OV_U32PTR((obj+64))=desc->word[3];
    *OV_U32PTR((obj+68))=0;
    *OV_PTR(Descriptor *, (obj+72))=*desc;
    FbMem_ZeroBytes(obj+96,256);
    PSZ_Str16_Init(obj+352);
    if(desc->word[0])TaggedName_Copy(obj+352,OV_CVPTR(desc->word[0]));
    CityFacB_ConfirmDlg_CopyString(obj+96,OV_CVPTR(desc->word[1]));
    CityFac_GfxBank_RegisterTable(OV012B_SYM_VPTR(g_CityFacB_ConfirmDlgGfxRecs),42);
    return obj;
}
