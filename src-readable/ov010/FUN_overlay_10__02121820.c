// FUN_overlay_10__02121820 - readable. matched: src/ov010/FUN_overlay_10__02121820.c
/* Confirm the selected friend-roster entry, emitting a friend-action event if the slot is valid. */
#define OV_SELF_02121820
#include "psz_ov010.h"

class FriendListVtableView {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual signed char *getRecord(unsigned int friendIdx);
};

#ifdef __cplusplus
extern "C" {
#endif
int WifiMenu_FriendList_Confirm(char *listMenu, WifiMenuEvent *outEvent)
{
    if (OV_S32_AT(listMenu, 96) > 0) {
        signed char *friendRecord = OV_PTR(FriendListVtableView *, listMenu)->getRecord(OV_U32_AT(listMenu, 4));
        if (friendRecord && !*friendRecord) {
            outEvent->type = 6;
            outEvent->kind = 2;
            outEvent->payload = OV_U32_AT(listMenu, 4);
            return 1;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
