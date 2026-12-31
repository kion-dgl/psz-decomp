// FUN_overlay_10__0211f0c4 - readable. matched: src/ov010/FUN_overlay_10__0211f0c4.c
/* Execute the currently highlighted keyboard key (character, space, backspace, diacritic, OK/Cancel). */
#define OV_SELF_0211F0C4
#include "psz_ov010.h"

struct KbConfirmState {
    int                mode;
    int                padHead[2];
    WifiMenuKbPageSlot pages[5];
    int                padMid[3];
    int                maxLen;
    int                padZone;
    int                pageIdx;
    int                padFlags;
    unsigned short     pendingChar;
    short              cursorPos;
    int                pendingAction;
};

static inline bool Kb_IsFullWidthMode(int inputMode)
{
    return inputMode == 0 || inputMode == 1 || inputMode == 3;
}

#ifdef __cplusplus
extern "C" {
#endif
int WifiMenu_Kb_ConfirmKey(KbConfirmState *kb)
{
    int action = 0;
    int keyCode = WifiMenu_Kb_GetSelectedKeyCode(kb);
    unsigned int converted;
    int charsetId;

    switch (keyCode) {
    case 50:
        action = 1;
        kb->pendingChar = Kb_IsFullWidthMode(kb->mode) ? 0x3000 : 0x20;
        if (kb->cursorPos >= kb->maxLen)
            kb->cursorPos--;
        break;
    case 51:
        if (kb->cursorPos > 0) {
            action = 1;
            kb->pendingChar = 0;
            kb->cursorPos--;
        }
        break;
    case 52:
        if (kb->cursorPos > 0) {
            converted = WifiMenu_Kb_ConvertCharVariant(kb, kb->pendingChar, 0, 2);
            if (converted != kb->pendingChar) {
                kb->pendingChar = converted;
                kb->cursorPos--;
                action = 1;
            }
        }
        break;
    case 53:
        if (kb->cursorPos > 0) {
            converted = WifiMenu_Kb_ConvertCharVariant(kb, kb->pendingChar, 0, 3);
            if (converted != kb->pendingChar) {
                kb->pendingChar = converted;
                kb->cursorPos--;
                action = 1;
            }
        }
        break;
    case 54:
        charsetId = WifiMenu_Kb_GetCurrentCharsetId(kb);
        if (charsetId == 2 || charsetId == 4) {
            WifiMenuKbPageSlot *slot = &kb->pages[kb->pageIdx];
            action = 4;
            if (slot->activeVariant == 0)
                slot->activeVariant = 1;
            else if (slot->activeVariant == 1)
                slot->activeVariant = 0;
        } else if (charsetId == 0 || charsetId == 1) {
            converted = WifiMenu_Kb_ConvertCharVariant(kb, kb->pendingChar, 0, 1);
            if (converted != kb->pendingChar) {
                kb->pendingChar = converted;
                kb->cursorPos--;
                action = 1;
            }
        }
        break;
    case 55:
        if (WifiMenu_Kb_HasNonSpaceText(kb))
            action = 2;
        break;
    case 56:
        action = 3;
        break;
    case 65535:
        break;
    default:
        action = 1;
        kb->pendingChar = WifiMenu_KbCharMap_GetKeyChar(WifiMenu_Kb_GetActiveCharMap(kb, -1), keyCode);
        if (kb->cursorPos >= kb->maxLen)
            kb->cursorPos--;
        break;
    }
    kb->pendingAction = action;
    if (action)
        return 1;
    return 0;
}
#ifdef __cplusplus
}
#endif
