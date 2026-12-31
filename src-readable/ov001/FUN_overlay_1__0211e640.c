// FUN_overlay_1__0211e640 - readable. matched: src/ov001/FUN_overlay_1__0211e640.c
/* Allocate and draw the boot notice text box, blank main display layers, and start the screen fade. */
#include "psz_ov_boot.h"

void BootNotice_Enter(void)
{
    BootNoticeTemplate setup;
    void *obj = OvBoot_AllocObj(60);
    unsigned int layer_bits;

    if (obj)
        obj = OvBoot_TextBoxCtor(obj);
    g_BootNotice_TextBox = obj;
    if (obj) {
        void *msg_mgr;
        OvBoot_TextBoxSetEngine(obj, 1);
        setup = g_BootNotice_TextTemplate;
        OvBoot_TextBoxApplySetup(g_BootNotice_TextBox, &setup);
        OvBoot_TextBoxSetVisible(g_BootNotice_TextBox, 0);
        msg_mgr = OvBoot_GetMsgMgr();
        if (msg_mgr) {
            int archive_id = OvBoot_OpenMsgArchive(msg_mgr, g_BootNotice_MsgPath, 13);
            g_BootNotice_MsgArchiveId = archive_id;
            OvBoot_TextBoxDrawText(g_BootNotice_TextBox,
                                   OvBoot_GetMsgString(msg_mgr, archive_id, 0, g_OvBoot_DefaultLangId),
                                   8, 80, 3);
        }
    }
    layer_bits = (OV_REG_DISPCNT_MAIN & 0x1f00) >> 8;
    OV_REG_DISPCNT_MAIN = (OV_REG_DISPCNT_MAIN & 0xffffe0ff) | ((layer_bits & ~31U) << 8);
    OvBoot_StartScreenFade(1, 2, 1);
    obj = OvBoot_GetWifiPeerTable();
    if (obj)
        OV_VCALL0_VOID(obj, 2);
}
