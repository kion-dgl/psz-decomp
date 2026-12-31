// FUN_overlay_18__021218f4 - readable. matched: src/ov018/FUN_overlay_18__021218f4.c
/* Process a confirm press on the currently selected soft keyboard key. */
#define OV_SELF_021218F4
#include "psz_ov018.h"

#ifdef __cplusplus
struct WirelessMenuKbPressPage {
    int pad[5];
    int variant_toggle;
};

struct WirelessMenuKbPressState {
    int mode;
    int pad0[2];
    WirelessMenuKbPressPage pages[5];
    int pad1[3];
    int max_len;
    int pad2;
    int page_idx;
    int pad3;
    unsigned short pending_ch;
    short caret;
    int pending_action;
};

static inline bool WirelessMenu_KbModeIsWide(int kb_mode)
{
    return kb_mode == 0 || kb_mode == 1 || kb_mode == 3;
}

extern "C" {
#endif

int WirelessMenu_KbPressSelectedKey(WirelessMenuKbPressState *kb)
{
    int action = 0;
    int key_code = WirelessMenu_KbGetSelectedKeyCode(kb);
    unsigned int transformed;
    int layout_id;
    switch (key_code) {
    case WIRELESSMENU_KB_KEY_SPACE:
        action = 1;
        kb->pending_ch = WirelessMenu_KbModeIsWide(kb->mode) ? 0x3000 : 0x20;
        if (kb->caret >= kb->max_len)
            kb->caret--;
        break;
    case WIRELESSMENU_KB_KEY_BACKSPACE:
        if (kb->caret > 0) {
            action = 1;
            kb->pending_ch = 0;
            kb->caret--;
        }
        break;
    case WIRELESSMENU_KB_KEY_DAKUTEN:
        if (kb->caret > 0) {
            transformed = WirelessMenu_KbTransformChar(kb, kb->pending_ch, 0, 2);
            if (transformed != kb->pending_ch) {
                kb->pending_ch = transformed;
                kb->caret--;
                action = 1;
            }
        }
        break;
    case WIRELESSMENU_KB_KEY_HANDAKUTEN:
        if (kb->caret > 0) {
            transformed = WirelessMenu_KbTransformChar(kb, kb->pending_ch, 0, 3);
            if (transformed != kb->pending_ch) {
                kb->pending_ch = transformed;
                kb->caret--;
                action = 1;
            }
        }
        break;
    case WIRELESSMENU_KB_KEY_SHIFT:
        layout_id = WirelessMenu_KbGetLayoutId(kb);
        if (layout_id == 2 || layout_id == 4) {
            WirelessMenuKbPressPage *cur_page = &kb->pages[kb->page_idx];
            action = 4;
            if (cur_page->variant_toggle == 0)
                cur_page->variant_toggle = 1;
            else if (cur_page->variant_toggle == 1)
                cur_page->variant_toggle = 0;
        } else if (layout_id == 0 || layout_id == 1) {
            transformed = WirelessMenu_KbTransformChar(kb, kb->pending_ch, 0, 1);
            if (transformed != kb->pending_ch) {
                kb->pending_ch = transformed;
                kb->caret--;
                action = 1;
            }
        }
        break;
    case WIRELESSMENU_KB_KEY_CONFIRM:
        if (WirelessMenu_KbHasNonSpaceChar(kb))
            action = 2;
        break;
    case WIRELESSMENU_KB_KEY_CANCEL:
        action = 3;
        break;
    case WIRELESSMENU_KB_KEY_NONE:
        break;
    default:
        action = 1;
        kb->pending_ch = WirelessMenu_KbCharTableGetGlyph(WirelessMenu_KbGetActiveCharTable(kb, -1), key_code);
        if (kb->caret >= kb->max_len)
            kb->caret--;
        break;
    }
    kb->pending_action = action;
    if (action)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
