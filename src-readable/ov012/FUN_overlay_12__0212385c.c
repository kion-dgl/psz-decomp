// FUN_overlay_12__0212385c - readable. matched: src/ov012/FUN_overlay_12__0212385c.c
/* Process the currently selected soft-keyboard key (character, space, OK, mode). */
#define OV_SELF_0212385C
#define OV012A_V_CITYFACA_SOFTKBDGETHOVEREDKEY_1
#include "psz_ov012_a.h"

static inline bool is_fullwidth(int m) {
    return m == 0 || m == 1 || m == 3;
}

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_SoftKbdCommitKey(struct CityFacA_Self_0212385c_0212385C *self) {
    int result = 0;
    int code = CityFacA_SoftKbdGetHoveredKey(self);
    unsigned replacement;
    int type;
    switch (code) {
    case 50:
        result = 1;
        self->ch = is_fullwidth(self->mode) ? 0x3000 : 0x20;
        if (self->cursor >= self->max_len) self->cursor--;
        break;
    case 51:
        if (self->cursor > 0) {
            result = 1;
            self->ch = 0;
            self->cursor--;
        }
        break;
    case 52:
        if (self->cursor > 0) {
            replacement = CityFacA_SoftKbdExt_HandleSpecialKey(self, self->ch, 0, 2);
            if (replacement != self->ch) {
                self->ch = replacement;
                self->cursor--;
                result = 1;
            }
        }
        break;
    case 53:
        if (self->cursor > 0) {
            replacement = CityFacA_SoftKbdExt_HandleSpecialKey(self, self->ch, 0, 3);
            if (replacement != self->ch) {
                self->ch = replacement;
                self->cursor--;
                result = 1;
            }
        }
        break;
    case 54:
        type = CityFacA_SoftKbdGetLayoutMode(self);
        if (type == 2 || type == 4) {
            struct CityFacA_Entry_0212385c_0212385C *e = &self->entries[self->cur];
            result = 4;
            if (e->toggle == 0) e->toggle = 1;
            else if (e->toggle == 1) e->toggle = 0;
        } else if (type == 0 || type == 1) {
            replacement = CityFacA_SoftKbdExt_HandleSpecialKey(self, self->ch, 0, 1);
            if (replacement != self->ch) {
                self->ch = replacement;
                self->cursor--;
                result = 1;
            }
        }
        break;
    case 55:
        if (CityFacA_SoftKbdGetCharCount(self)) result = 2;
        break;
    case 56:
        result = 3;
        break;
    case 65535:
        break;
    default:
        result = 1;
        self->ch = CityFacA_KeyGridGetCharCode(CityFacA_SoftKbdGetKeyRect(self, -1), code);
        if (self->cursor >= self->max_len) self->cursor--;
        break;
    }
    self->result = result;
    if (result) return 1;
    return 0;
}
#ifdef __cplusplus
}
#endif
