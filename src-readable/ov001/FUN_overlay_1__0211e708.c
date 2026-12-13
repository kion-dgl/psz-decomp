// FUN_overlay_1__0211e708 - readable. matched: src/ov001/FUN_overlay_1__0211e708.c
/* Restore main display layers, close the boot notice message archive, and destroy the text box. */
#include "psz_ov_boot.h"

void BootNotice_Exit(void)
{
    unsigned int layer_bits;
    void *obj;

    layer_bits = (OV_REG_DISPCNT_MAIN & 0x1f00) >> 8;
    OV_REG_DISPCNT_MAIN = (OV_REG_DISPCNT_MAIN & 0xffffe0ff) | ((layer_bits | 31) << 8);
    obj = OvBoot_GetMsgMgr();
    if (obj) {
        int archive_id = g_BootNotice_MsgArchiveId;
        if (archive_id >= 0)
            OvBoot_CloseMsgArchive(obj, archive_id);
    }
    g_BootNotice_MsgArchiveId = -1;
    obj = g_BootNotice_TextBox;
    if (obj) {
        OvBoot_TextBoxSetVisible(obj, 0);
        obj = g_BootNotice_TextBox;
        if (obj)
            OV_VCALL0_VOID(obj, 1);
        g_BootNotice_TextBox = 0;
    }
}
