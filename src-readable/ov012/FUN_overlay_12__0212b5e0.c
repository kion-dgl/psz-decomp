// FUN_overlay_12__0212b5e0 - readable. matched: src/ov012/FUN_overlay_12__0212b5e0.c
/* Poll D-pad directions to move the cursor across the trade offer grid. */
#define OV_SELF_0212B5E0
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_PollGridInput(int *self) {
    if(self[16]==2&&self[9]) {
        if(Pad_IsHeld(16))CityFacB_TradeCursor_MoveRight(self+108);
        else if(Pad_IsHeld(32))CityFacB_TradeCursor_MoveLeft(self+108);
        else if(Pad_IsHeld(128))CityFacB_TradeCursor_MoveDown(self+108);
        else if(Pad_IsHeld(64))CityFacB_TradeCursor_MoveUp(self+108);
    }
}
