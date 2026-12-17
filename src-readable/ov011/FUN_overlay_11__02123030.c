// FUN_overlay_11__02123030 - readable. matched: src/ov011/FUN_overlay_11__02123030.c
/* Look up the preview sound cue ID for the draft's class and voice option index (0..7), or -1. */
#define OV_SELF_02123030
#include "psz_ov011.h"

int CharCreate_DraftLookupVoiceCue(CharCreateDraft *draft, int voice_idx)
{
    if (voice_idx >= 0 && OV_U32(voice_idx) < CHARCREATE_VOICE_COUNT) {
        unsigned int class_id = draft->appearance[0];
        if (class_id < CHARCREATE_CLASS_COUNT)
            return g_CharCreate_VoiceCueTable[class_id][voice_idx].voice_id;
    }
    return -1;
}
