/* Clean-room NitroSDK NNS_Snd* Audio Shim for Phantasy Star Zero native port.
 *
 * Overrides ONLY the ~20 low-level NitroSDK NNS_Snd* functions (0x0200d460..0x020103d0)
 * so PSZ's own decompiled SndManager (FUN_020c14f0..FUN_020c1f10, including its 3D
 * distance/panning calculator FUN_020c1bd4, 3-slot loop cache FUN_020c1d7c, and ov015
 * event audio calls) runs 100% unmodified and drives the host SDAT audio engine.
 */
#include "port_host_api.h"

#define MAX_SND_ARCS    8
#define MAX_SND_HANDLES 32

static void *g_arc_ptrs[MAX_SND_ARCS];
static void *g_arc_heaps[MAX_SND_ARCS];
static u32   g_arc_count = 0;

/* Sentinel handle keys recognized by psz_audio_stop_handle() (zero WASM ABI change):
 * - 0xFFFFFFF0u | (slot & 7): stop all SFX players on SDAT slot
 * - 0xFFFFFFE0u | (slot & 7): stop all players (incl. BGM) on SDAT slot
 * - 0xFFFFFFDFu:              stop all SFX players across all SDAT slots */
#define PSZ_SND_STOP_SLOT_SFX(s) (0xFFFFFFF0u | ((u32)(s) & 7u))
#define PSZ_SND_STOP_SLOT_ALL(s) (0xFFFFFFE0u | ((u32)(s) & 7u))
#define PSZ_SND_STOP_ALL_SFX     0xFFFFFFDFu

static u32  *g_tracked_handles[MAX_SND_HANDLES];

static void track_handle(void *handle_ptr) {
    u32 *hp = (u32 *)handle_ptr;
    u32 i;
    if (!hp) return;
    *hp = (u32)(unsigned long)hp;
    for (i = 0; i < MAX_SND_HANDLES; i++) {
        if (g_tracked_handles[i] == hp) return;
    }
    for (i = 0; i < MAX_SND_HANDLES; i++) {
        if (!g_tracked_handles[i] || *g_tracked_handles[i] == 0) {
            g_tracked_handles[i] = hp;
            return;
        }
    }
}

static int find_or_alloc_arc_slot(void *arc) {
    u32 i;
    for (i = 0; i < g_arc_count; i++) {
        if (g_arc_ptrs[i] == arc) return (int)i;
    }
    if (g_arc_count < MAX_SND_ARCS) {
        int slot = (int)g_arc_count++;
        g_arc_ptrs[slot] = arc;
        return slot;
    }
    return 0;
}

/* ---- NNS_SndInit / NNS_SndMain / MasterVolume ---- */
void FUN_0200d460(void) { /* NNS_SndInit */
    u32 i;
    g_arc_count = 0;
    for (i = 0; i < MAX_SND_ARCS; i++) {
        g_arc_ptrs[i] = (void *)0;
        g_arc_heaps[i] = (void *)0;
    }
    for (i = 0; i < MAX_SND_HANDLES; i++) g_tracked_handles[i] = (u32 *)0;
    psz_host_snd_init();
}

void FUN_0200d4e8(void) { /* NNS_SndMain (called every frame by SndManager::Update) */
    u32 i;
    for (i = 0; i < MAX_SND_HANDLES; i++) {
        u32 *hp = g_tracked_handles[i];
        if (hp && *hp != 0) {
            if (!psz_host_snd_is_active((u32)(unsigned long)hp)) {
                *hp = 0;
            }
        }
    }
}

void FUN_0200d518(u32 vol) { /* NNS_SndSetMasterVolume */
    psz_host_snd_set_master_vol((s32)vol);
}

/* ---- NNS_SndHandle / NNS_SndPlayer* ---- */
void FUN_0200d7ac(void *handle) { /* NNS_SndHandleInit */
    if (handle) *(u32 *)handle = 0;
}

void FUN_0200d74c(void *handle, int fade_frames) { /* NNS_SndPlayerStopSeq */
    if (!handle) return;
    psz_host_snd_stop((u32)(unsigned long)handle, fade_frames);
    if (fade_frames <= 0) *(u32 *)handle = 0;
}

void FUN_0200d75c(u32 pause_or_stop) { /* NNS_SndPlayerPauseAll / StopAll */
    /* Called by FUN_020c1b6c(mute_flag): non-zero mutes/stops active playback */
    if (pause_or_stop != 0) {
        psz_host_snd_stop_all(0);
    }
}

void FUN_0200d7d8(void *handle, u32 vol) { /* NNS_SndPlayerSetVolume */
    if (!handle) return;
    psz_host_snd_set_vol((u32)(unsigned long)handle, (s32)vol, 0);
}

void FUN_0200d800(void *handle, int vol, int fade_frames) { /* NNS_SndPlayerMoveVolume */
    if (!handle) return;
    psz_host_snd_set_vol((u32)(unsigned long)handle, vol, fade_frames);
}

void FUN_0200d84c(void *handle, u32 track_mask, s32 pitch) { /* NNS_SndPlayerSetTrackPitch */
    (void)handle; (void)track_mask; (void)pitch;
}

void FUN_0200d86c(void *handle, u32 track_mask, s32 pan) { /* NNS_SndPlayerSetTrackPan */
    if (!handle) return;
    psz_host_snd_set_pan((u32)(unsigned long)handle, track_mask, pan);
}

/* ---- SSEQ Local & Global Variables (0..15 local, 16..31 global) ---- */
int FUN_0200d8dc(void *handle, u32 var_no, s16 *out) { /* NNS_SndPlayerReadVariable */
    if (!handle || !out) return 0;
    *out = (s16)psz_host_snd_var((u32)(unsigned long)handle, (s32)var_no, 0, 0);
    return 1;
}

u32 FUN_0200d928(u32 var_no, s16 *out) { /* NNS_SndPlayerReadGlobalVariable */
    if (!out) return 0;
    *out = (s16)psz_host_snd_var(0, (s32)(var_no + 16u), 0, 0);
    return 1;
}

u32 FUN_0200d940(void *handle, u32 var_no, s32 val) { /* NNS_SndPlayerWriteVariable */
    if (!handle) return 0;
    psz_host_snd_var((u32)(unsigned long)handle, (s32)var_no, 1, val);
    return 1;
}

u32 FUN_0200d968(u32 var_no, s32 val) { /* NNS_SndPlayerWriteGlobalVariable */
    psz_host_snd_var(0, (s32)(var_no + 16u), 1, val);
    return 1;
}

/* ---- NNS_SndArc* (SDAT archive open & active archive switching) ---- */
int FUN_0200e834(void *arc, const void *path, void *heap, int flag) { /* NNS_SndArcInit */
    (void)flag;
    if (!arc || !path) return 0;
    int slot = find_or_alloc_arc_slot(arc);
    if (slot >= 0 && slot < MAX_SND_ARCS) g_arc_heaps[slot] = heap;
    return psz_host_snd_open_sdat((u32)slot, (u32)(unsigned long)path);
}

void *FUN_0200eb60(void *arc) { /* NNS_SndArcSetCurrent */
    if (arc) {
        int slot = find_or_alloc_arc_slot(arc);
        psz_host_snd_select_sdat((u32)slot);
    }
    return arc;
}

static int find_slot_by_heap(void *heap) {
    u32 i;
    if (!heap) return -1;
    for (i = 0; i < g_arc_count && i < MAX_SND_ARCS; i++) {
        if (g_arc_heaps[i] == heap) return (int)i;
    }
    return -1;
}

/* ---- NNS_SndHeap* (lightweight level counter + NitroSDK DisposeCallback player stop) ---- */
void *FUN_0200f048(void *mem, u32 size) { /* NNS_SndHeapCreate */
    (void)size;
    if (mem) *(u32 *)mem = 0;
    return mem;
}

void FUN_0200f0d0(void *heap) { /* NNS_SndHeapClear */
    if (!heap) return;
    int slot = find_slot_by_heap(heap);
    if (slot >= 0) {
        psz_host_snd_stop(PSZ_SND_STOP_SLOT_ALL(slot), 0);
    }
    *(u32 *)heap = 0;
}

int FUN_0200f1f4(void *heap) { /* NNS_SndHeapSaveState */
    if (!heap) return 0;
    return (int)(++(*(u32 *)heap));
}

void FUN_0200f240(void *heap, int level) { /* NNS_SndHeapLoadState */
    if (!heap || level < 0) return;
    /* Retail NitroSDK invokes DisposeCallback (SND_InvalidateData) on unloaded heap blocks,
     * stopping any active SFX/PB players using that heap (e.g. Photon Blast despawn #82).
     * Note: NNS_SndArcLoadGroup does not bump *heap, so level <= *(u32 *)heap must trigger! */
    if ((u32)level <= *(u32 *)heap) {
        int slot = find_slot_by_heap(heap);
        if (slot >= 1) {
            /* Player heaps (1..4), enemy heap (5), BGM heap (6): stop SFX on this slot */
            psz_host_snd_stop(PSZ_SND_STOP_SLOT_SFX(slot), 0);
        } else if (slot == 0 && level <= 1) {
            psz_host_snd_stop(PSZ_SND_STOP_SLOT_SFX(0), 0);
        }
    }
    *(u32 *)heap = (u32)level;
}

int FUN_0200f314(void *heap) { /* NNS_SndHeapGetCurrentLevel */
    return heap ? (int)(*(u32 *)heap) : 0;
}

/* ---- NNS_SndArcLoad* (host streams/caches directly from ROM SDAT) ---- */
int FUN_0200f3c0(u32 group_no, void *heap) { (void)group_no; (void)heap; return 1; }
int FUN_0200f3d8(u32 seq_no, void *heap)   { (void)seq_no;   (void)heap; return 1; }
int FUN_0200f404(u32 arc_no, void *heap)   { (void)arc_no;   (void)heap; return 1; }

/* ---- NNS_SndArcPlayer* (BGM SSEQ + SFX SEQARC playback) ---- */
int FUN_0200fe0c(void *heap) { (void)heap; return 1; } /* NNS_SndArcPlayerSetup */

int FUN_0200fea8(void *handle, u32 seq_no) { /* NNS_SndArcPlayerStartSeq */
    if (!handle) return 0;
    int ok = psz_host_snd_play_seq((u32)(unsigned long)handle, seq_no);
    if (ok) track_handle(handle);
    return ok;
}

int FUN_0200fef0(void *handle, u32 arc_no, u32 idx) { /* NNS_SndArcPlayerStartSeqArc */
    if (!handle) return 0;
    int ok = psz_host_snd_play_seqarc((u32)(unsigned long)handle, arc_no, idx);
    if (ok) track_handle(handle);
    return ok;
}

/* ---- NNS_SndArcStrm* (Opening / Ending vocal STRM playback) ---- */
void FUN_02010130(int prio, void *heap) { (void)prio; (void)heap; } /* NNS_SndArcStrmInit */

void FUN_020103d0(void *strm_handle) { /* NNS_SndStrmHandleInit */
    if (strm_handle) *(u32 *)strm_handle = 0;
}

int FUN_02010378(void *strm_handle, u32 strm_no, u32 start_pos) { /* NNS_SndArcStrmStart */
    if (!strm_handle) return 0;
    int ok = psz_host_snd_play_strm((u32)(unsigned long)strm_handle, strm_no, start_pos);
    if (ok) track_handle(strm_handle);
    return ok;
}

void FUN_020103bc(void *strm_handle, u32 vol) { /* NNS_SndArcStrmSetVolume */
    if (!strm_handle) return;
    psz_host_snd_set_vol((u32)(unsigned long)strm_handle, (s32)vol, 0);
}

/* ---- Two unbanked SndManager helpers (StopSTRM + Reset/Select) ---- */
extern u8 *DAT_0211c85c;

void FUN_020c199c(int fade_frames) { /* SndManager::StopStrm */
    if (!DAT_0211c85c) return;
    void *strm_handle = (void *)(DAT_0211c85c + 0xc0);
    psz_host_snd_stop((u32)(unsigned long)strm_handle, fade_frames);
    if (fade_frames <= 0) *(u32 *)strm_handle = 0;
}

void FUN_020c1ef8(int slot) { /* SndManager::StopSlotSE (called on gamestate transitions) */
    if (slot < 0) {
        psz_host_snd_stop(PSZ_SND_STOP_ALL_SFX, 0);
    } else if (slot + 1 < MAX_SND_ARCS) {
        psz_host_snd_stop(PSZ_SND_STOP_SLOT_SFX(slot + 1), 0);
    }
}

/* ============================================================================
 * SoundBgmManager & Area BGM / Dynamic Global Variable Logic
 * Reconstructed from ARM9 0x020857a0, 0x02090c2c..0x020910b8, 0x02091234..0x02091588.
 * Drives BGM playback for Dairon City, Shops, Guild, Gate, Sewer, Fields 1..7,
 * Eternal Tower, Bosses, and per-frame dynamic music variables (18..24).
 * ============================================================================ */
extern u8   *DAT_02108c64;
extern u8   *DAT_0211a52c;
extern u16   DAT_0211a3b8[];
extern void *DAT_0211a51c;
extern void *DAT_0210e24c;
extern void *DAT_02108cf4;

extern void *FUN_0200d16c(void);
extern void  FUN_020316e8(void *dst, const void *src);
extern int   FUN_0207f45c(const void *a, const void *b);
extern void  FUN_020c1988(int fade);
extern int   FUN_02084bf8(void *mgr);
extern int   FUN_02085438(void);
extern void  FUN_02091694(void *self);
extern void  FUN_020c1ec4(int var_no, int val);
extern int   FUN_020513ec(void *mgr, int *out_kind);
extern int   FUN_020513dc(void *mgr);
extern int   FUN_020513b4(void *mgr, int arg);
extern u32   FUN_020bbf60(void);
extern int   FUN_0208546c(void);
extern void *FUN_020352a4(void *mgr, int idx);
extern u8   *FUN_02039200(void *actor);
extern int   FUN_0207f770(void *wpn);
extern int   FUN_020c1828(void);
extern void  FUN_020c183c(int level);
extern void *FUN_02070bfc(void);
extern void  FUN_02070e50(void *bgm_seq);
extern void  FUN_020910bc(void *self, int a, int b);
extern int   FUN_0206d428(const void *area);
extern int   FUN_0206d36c(const void *area, int *out_city);
extern int   FUN_0206d3dc(const void *area, int *out_sp);
extern int   FUN_020c1a78(u32 group, int index);
extern int   FUN_0209158c(void *self, const void *area);
extern void  FUN_020c1d7c(int arc, int id, int gain, u32 pan, int heap);
extern void *FUN_02096488(void);
extern int   FUN_0209685c(void *mgr, int idx);

int FUN_020857a0(void) {
    u8 cur_area[32];
    int count = 0;
    int i;
    if (!DAT_02108c64 || !DAT_0211a52c) return 1;
    FUN_020316e8(cur_area, DAT_02108c64 + 20);
    for (i = 0; i < 4; i++) {
        u8 *entry = DAT_0211a52c + i * 148;
        if (FUN_0207f45c(entry + 144, cur_area) != 0 || entry[148] == 3) {
            if (entry[149] != 1) {
                count++;
            }
        }
    }
    return count;
}

static void FUN_02091438(u8 *self) {
    if (!self) return;
    s32 arc = *(s32 *)(self + 36);
    if (arc == -1) return;
    s32 id = *(s32 *)(self + 40);
    if (id == -1) return;
    if (*(s32 *)(self + 44) != 0) return;
    if (*(s32 *)(self + 48) != 0) return;
    FUN_020c1d7c(arc, id, 0, 0u, -1);
}

static void FUN_02091468(u8 *self) {
    if (!self) return;
    s32 zone = *(s32 *)(self + 12);
    if (zone != -1) {
        FUN_020c183c(*(s32 *)(self + 24));
    }
    switch (zone) {
    case 0:  FUN_020c1a78(7,  -1); *(s32 *)(self + 36) = 7;  *(s32 *)(self + 40) = 0; break;
    case 1:  FUN_020c1a78(8,  -1); *(s32 *)(self + 36) = 8;  *(s32 *)(self + 40) = 0; break;
    case 2:  FUN_020c1a78(9,  -1); *(s32 *)(self + 36) = -1; *(s32 *)(self + 40) = -1; break;
    case 3:  FUN_020c1a78(10, -1); *(s32 *)(self + 36) = 10; *(s32 *)(self + 40) = 0; break;
    case 4:  FUN_020c1a78(11, -1); *(s32 *)(self + 36) = 11; *(s32 *)(self + 40) = 0; break;
    case 5:  FUN_020c1a78(12, -1); *(s32 *)(self + 36) = 12; *(s32 *)(self + 40) = 0; break;
    case 6:  FUN_020c1a78(13, -1); *(s32 *)(self + 36) = -1; *(s32 *)(self + 40) = -1; break;
    case 7:  FUN_020c1a78(14, -1); *(s32 *)(self + 36) = 14; *(s32 *)(self + 40) = 0; break;
    case 8:  FUN_020c1a78(15, -1); *(s32 *)(self + 36) = -1; *(s32 *)(self + 40) = -1; break;
    case 9:  FUN_020c1a78(16, -1); *(s32 *)(self + 36) = 16; *(s32 *)(self + 40) = 0; break;
    case 10: FUN_020c1a78(17, -1); *(s32 *)(self + 36) = 17; *(s32 *)(self + 40) = 0; break;
    default: *(s32 *)(self + 36) = -1; *(s32 *)(self + 40) = -1; break;
    }
}

static int FUN_02091234(u8 *self, const s32 *area, int arg2) {
    int changed = 0;
    int city_id = -1;
    int sp_id = -1;
    if (!self || !area) return 0;

    if (FUN_0206d36c(area, &city_id)) {
        if (city_id == 0) {
            if (*(s32 *)(self + 8) != 13) { *(s32 *)(self + 8) = 13; changed = 1; }
        } else if (city_id == 1 || city_id == 2) {
            if (*(s32 *)(self + 8) != 15) { *(s32 *)(self + 8) = 15; changed = 1; }
        } else if (city_id == 3) {
            if (*(s32 *)(self + 8) != 16) { *(s32 *)(self + 8) = 16; changed = 1; }
        }
        *(s32 *)(self + 4) = 0;
        return changed;
    }

    if (area[0] == 8) {
        if (*(s32 *)(self + 28) != area[0] || *(s32 *)(self + 32) != area[1]) {
            s32 bgm;
            switch (area[1]) {
            case 1:  bgm = 34; break;
            case 6:  bgm = 21; break;
            case 7:  bgm = 22; break;
            case 8:  bgm = 24; break;
            case 9:  bgm = 26; break;
            case 10: FUN_020c1ec4(18, 2); bgm = 27; break;
            case 11: bgm = 29; break;
            default: bgm = 28; break;
            }
            if (*(s32 *)(self + 8) != bgm) {
                *(s32 *)(self + 8) = bgm;
                changed = 1;
            }
            *(s32 *)(self + 4) = 2;
        }
        return changed;
    }

    if (FUN_0206d3dc(area, &sp_id)) {
        if (sp_id == 0) {
            *(s32 *)(self + 8) = 12; *(s32 *)(self + 4) = 4; changed = 1;
        } else if (sp_id == 4) {
            *(s32 *)(self + 8) = 16; *(s32 *)(self + 4) = 4; changed = 1;
        } else if (sp_id == 5) {
            *(s32 *)(self + 8) = 29; *(s32 *)(self + 4) = 4; changed = 1;
        }
    }
    if (changed) return changed;

    if (area[1] == 3) {
        int cleared = ((DAT_0211a3b8[0] & 2u) != 0u);
        if (!cleared && DAT_0210e24c) {
            cleared = (FUN_020513b4(DAT_0210e24c, arg2) != 0);
        }
        if (cleared) {
            *(s32 *)(self + 8) = 20;
            changed = 1;
        } else {
            switch (area[0]) {
            case 1: *(s32 *)(self + 8) = 30; break;
            case 2: *(s32 *)(self + 8) = 31; break;
            case 5: *(s32 *)(self + 8) = 32; break;
            case 6: *(s32 *)(self + 8) = 33; break;
            case 7: *(s32 *)(self + 8) = (area[4] == 1) ? 34 : 35; break;
            default: *(s32 *)(self + 8) = 29; break;
            }
            changed = 1;
        }
        *(s32 *)(self + 4) = 3;
        return changed;
    }

    if (*(s32 *)(self + 4) != 1 && area[0] != 8) {
        switch (area[0]) {
        case 1: *(s32 *)(self + 8) = 21; break;
        case 2: *(s32 *)(self + 8) = 23; break;
        case 3: *(s32 *)(self + 8) = 22; break;
        case 4: *(s32 *)(self + 8) = 25; break;
        case 5: *(s32 *)(self + 8) = 24; break;
        case 6: *(s32 *)(self + 8) = 26; break;
        case 7: *(s32 *)(self + 8) = 27; break;
        default: break;
        }
        changed = 1;
        *(s32 *)(self + 4) = 1;
    }
    return changed;
}

void FUN_02090c2c(u8 *self) {
    if (!self) return;
    u8 *gsm = (u8 *)FUN_0200d16c();
    if (!gsm || *(s32 *)(gsm + 12) != 1) return;

    FUN_02091438(self);

    if ((DAT_0211a3b8[0] & 2u) != 0u) {
        s32 area_sub = *(s32 *)(self + 32);
        int boss_clear = (area_sub == 3 && *(s32 *)(self + 8) != 20);
        int tower_top  = (area_sub == 11 && *(s32 *)(self + 8) != 0);
        if (boss_clear || tower_top) {
            s32 timer = *(s32 *)(self + 52);
            if (timer == -1) {
                FUN_020c1988(5);
                *(s32 *)(self + 52) = 5;
            } else if (timer == 0) {
                if (boss_clear) *(s32 *)(self + 8) = 20;
                else if (tower_top) *(s32 *)(self + 8) = 0;
                FUN_020910bc(self, 0, 1);
                *(s32 *)(self + 52) = -1;
            } else {
                *(s32 *)(self + 52) = timer - 1;
            }
        }
    }

    if (FUN_02084bf8(DAT_0211a51c)) {
        s16 pc = (s16)(FUN_02085438() - 1);
        if (*(s16 *)(self + 56) != pc) {
            FUN_02091694(self);
            *(s16 *)(self + 56) = pc;
        }
    }

    FUN_020c1ec4(19, (s16)(FUN_020857a0() - 1));

    {
        int kind = 0;
        int active = DAT_0210e24c ? FUN_020513ec(DAT_0210e24c, &kind) : 0;
        FUN_020c1ec4(21, active ? 0 : 1);
        FUN_020c1ec4(23, (active && kind == 1) ? 0 : 1);
    }

    {
        u32 pad = FUN_020bbf60();
        int dir = 0;
        if (pad & 0x40u) {
            if (pad & 0x20u) dir = 2;
            else if (pad & 0x10u) dir = 4;
            else dir = 3;
        } else if (pad & 0x80u) {
            if (pad & 0x20u) dir = 8;
            else if (pad & 0x10u) dir = 6;
            else dir = 7;
        } else if (pad & 0x20u) {
            dir = 1;
        } else if (pad & 0x10u) {
            dir = 5;
        }
        FUN_020c1ec4(20, dir);
    }

    {
        int wcls = 0;
        if (DAT_02108cf4) {
            void *actor = FUN_020352a4(DAT_02108cf4, FUN_0208546c());
            u8 *p = actor ? FUN_02039200(actor) : (u8 *)0;
            if (p) {
                int w = FUN_0207f770(p + 0x158);
                if (w >= 0 && w <= 5) wcls = w + 1;
            }
        }
        FUN_020c1ec4(22, wcls);
    }
}

void FUN_02090dfc(u8 *self) {
    if (!self) return;
    FUN_02091694(self);
    if (FUN_02084bf8(DAT_0211a51c)) {
        *(s16 *)(self + 56) = (s16)(FUN_02085438() - 1);
    }
    FUN_020c1ec4(19, (s16)(FUN_020857a0() - 1));
}

void FUN_02090e2c(u8 *self, const s32 *area, int arg2) {
    if (!self || !area) return;
    if (*(s32 *)(self + 28) == -1) {
        *(s32 *)(self + 20) = FUN_020c1828();
    }
    if (FUN_02091234(self, area, arg2)) {
        void *bgm_seq = FUN_02070bfc();
        if (bgm_seq) FUN_02070e50(bgm_seq);
        FUN_020c1988(0);
        int mode = 1;
        if (DAT_0210e24c && FUN_020513dc(DAT_0210e24c)) {
            mode = 2;
        }
        FUN_020910bc(self, 0, mode);
    }
    if (*(s32 *)(self + 28) != area[0]) {
        FUN_020c183c(*(s32 *)(self + 20));
        if (FUN_0206d428(area)) {
            FUN_020c1a78(2, -1);
            FUN_020c1a78(3, -1);
        } else if (FUN_0206d36c(area, (int *)0)) {
            FUN_020c1a78(6, -1);
        }
        *(s32 *)(self + 24) = FUN_020c1828();
    }
    if (FUN_0209158c(self, area)) {
        FUN_02091468(self);
    }
    if (area[0] == 7) {
        s32 v = (area[1] == 0) ? 0 : (area[1] == 1) ? 1 : (area[1] == 2) ? 2 : -1;
        FUN_020c1ec4(18, v);
    }
    *(s32 *)(self + 28) = area[0];
    *(s32 *)(self + 32) = area[1];
    if (*(s32 *)(self + 52) != -1) {
        *(s32 *)(self + 52) = -1;
    }
}

void FUN_02091040(void *self) {
    (void)self;
    void *m = FUN_02096488();
    if (!m) return;
    if (FUN_0209685c(m, 0) != -1) FUN_020c1a78(34, -1);
    if (FUN_0209685c(m, 1) != -1) FUN_020c1a78(35, -1);
    if (FUN_0209685c(m, 2) != -1 || FUN_0209685c(m, 3) != -1) FUN_020c1a78(37, -1);
    if (FUN_0209685c(m, 4) != -1) FUN_020c1a78(36, -1);
}
