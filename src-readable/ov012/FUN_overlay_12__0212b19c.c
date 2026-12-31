// FUN_overlay_12__0212b19c - readable. matched: src/ov012/FUN_overlay_12__0212b19c.c
/* Replace any open confirmation dialog with a new localized trade dialog. */
#define OV_SELF_0212B19C
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_ShowDialog(char *self, int index, int mode, int value, void (*first)(void), void (*second)(void)) { unsigned int config[6];void *resource,*owner;
CityFacB_ConfirmDlg_CloseById(*OV_S32PTR((self+ 88)),self);
*OV_S32PTR((self+ 88))=-1;
resource=TextTable_LookupEntry(self+ 92,0,index);
FbMem_ZeroBytes(config,24);
config[1]=OV_U32(resource);config[2]=mode;config[3]=value;config[4]=OV_U32(first);config[5]=OV_U32(second);
owner=g_CityFacB_ItemListViewPtr;if(!owner)owner=self;
*OV_S32PTR((self+ 88))=CityFacB_ConfirmDlg_Create(owner,config); }
