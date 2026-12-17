// FUN_overlay_7__0211e700 - readable. matched: src/ov007/FUN_overlay_7__0211e700.c
/* Reset all session fields, clear the three 64-entry tables, and release the embedded sub-state. */
#define OV_SELF_0211E700
#include "psz_ov007.h"

void ResultScreen_ResetSession(ResultScreenSession *session)
{
    int slot_idx;

    session->mode = 0;
    session->action_cursor = 0;
    session->roster_cursor = 0;
    session->reserved_0c = 0;
    session->reserved_10 = 0;
    session->active_slot = -1;
    session->entry_count = 0;
    slot_idx = 0;
    do {
        session->roster_ids[slot_idx] = 0;
        session->entry_kinds[slot_idx] = 0;
        session->entry_flags[slot_idx] = 0;
        slot_idx++;
    } while (slot_idx < 64);
    session->toggle_state[0] = 0;
    session->toggle_state[1] = 0;
    session->toggle_state[2] = 0;
    session->toggle_state[3] = 0;
    ResultScreen_ReleaseSubState(&session->sub_state_head);
}
