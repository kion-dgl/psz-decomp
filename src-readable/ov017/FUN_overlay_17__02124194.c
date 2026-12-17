// FUN_overlay_17__02124194 - readable. matched: src/ov017/FUN_overlay_17__02124194.c
/* Look up a 32-byte key in the 1000-slot linear-probing symbol table, inserting it if absent. */
#define OV_SELF_02124194
#define OV17_THUMB_CALLS_ARM
#include "psz_ov017.h"

void *StoryScriptSymTable_FindOrInsert(StoryScriptSymTable *sym_table, char *sym_key)
{
    int base_slot = StoryScriptSymTable_HashKey(sym_table, sym_key);
    int probe_step = 0;
    StoryScriptSymEntry *slots = sym_table->entries;

    for (; probe_step < 1000; probe_step++) {
        int slot_idx = (base_slot + probe_step) % 1000;

        if (!sym_table->entries[slot_idx].name[0]) {
            Upper5_StrNCpy(sym_table->entries[slot_idx].name, sym_key, 32);
            sym_table->entries[slot_idx].name[31] = 0;
            return &sym_table->entries[slot_idx];
        }
        if (MSL_StrNCmp(slots[slot_idx].name, sym_key, 32) == 0)
            return &sym_table->entries[slot_idx];
    }
    return 0;
}
