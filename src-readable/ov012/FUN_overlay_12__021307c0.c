// FUN_overlay_12__021307c0 - readable. matched: src/ov012/FUN_overlay_12__021307c0.c
/* Construct the play-record viewer and validate stored friend record slots against the roster. */
#define OV_SELF_021307C0
#include "psz_ov012_c.h"

void *CityFacC_PlayRecord_Ctor(unsigned char *self, void *parent)
{
    int i, j, k;
    CityFacC_FacTask_Ctor(self, parent, 0);
    *OV012C_U32PTR(self)= (unsigned)g_CityFacC_PlayRecordVtable;
    *OV012C_S32PTR((self + 64))= 0;
    *OV012C_S32PTR((self + 68))= -1;
    *OV012C_S32PTR((self + 72))= 0;
    FbMem_ZeroBytes(self + 76, 48);
    *OV012C_S32PTR((self + 124))= 0;
    *OV012C_S32PTR((self + 128))= 0;
    CityFacC_ScrollList_Reset(self + 132);
    *OV012C_S32PTR((self + 148))= 1;
    for (i = 0; i < 12; i++) {
        unsigned char *entry = OV_U8PTR(PlayRecord_GetActive())+ 604 + 60 * i;
        for (j = 9; j >= 0; j--) {
            EntryWord *words = (EntryWord *)entry;
            unsigned flg = (words[j].flag != 0);
            if (!flg && (OV012C_VOL_PTR(EntryWord, words))[j].value && !FriendRoster_FindByFriendId(*OV012C_U16PTR((entry + 40 + 2 * j)), 0)) {
                for (k = j; k < 10; k++) {
                    if (k == 9) CityFacC_FriendRecord_ClearEntry(entry, 9);
                    else {
                        *OV012C_S32PTR((entry + 4 * k))= *OV012C_S32PTR((entry + 4 * k + 4));
                        *OV012C_U16PTR((entry + 40 + 2 * k))= *OV012C_U16PTR((entry + 42 + 2 * k));
                    }
                }
            }
        }
    }
    CityFacC_PlayRecord_EnterCategoryList(self);
    CityFacC_FacTask_StartFadeOut(self, 1);
    return self;
}
