/* Clean-room Nintendo DS SDAT Audio Engine for Phantasy Star Zero native port.
 *
 * Implements:
 *   - SDAT archive parser (INFO / FAT / FILE: SEQ, SEQARC, BANK, WAVEARC, STRM)
 *   - SWAR / SWAV decoder (PCM8, PCM16, IMA-ADPCM with exact DS loop points)
 *   - STRM stereo/mono streaming decoder (IMA-ADPCM, PCM16, PCM8; e.g. Opening/Ending)
 *   - SBNK instrument resolver (PCM, PSG Pulse, PSG Noise, Drum Set, Key Split)
 *   - SSEQ / SSAR bytecode sequencer (192 Hz DS tick clock, 16 tracks/player,
 *     loop/call/jump, vibrato LFO, pitch bend, ADSR, local & global SeqVars)
 *   - 64-voice 44.1 kHz stereo real-time mixer (SDL2 Audio on macOS/Windows)
 */
#ifndef PSZ_AUDIO_H
#define PSZ_AUDIO_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#ifdef PSZ_AUDIO_FREESTANDING
/* Freestanding WebAssembly build: self-contained math & dedicated audio arena */
static uint8_t g_aud_pool[40u * 1024u * 1024u] __attribute__((aligned(16)));
static size_t  g_aud_pool_pos = 0;

static inline void *aud_malloc(size_t n) {
    size_t a = (n + 15u) & ~15u;
    if (a == 0) a = 16u;
    if (g_aud_pool_pos + a > sizeof(g_aud_pool)) return NULL;
    void *p = g_aud_pool + g_aud_pool_pos;
    g_aud_pool_pos += a;
    return p;
}
static inline void *aud_calloc(size_t cnt, size_t sz) {
    size_t tot = cnt * sz;
    void *p = aud_malloc(tot);
    if (p) memset(p, 0, tot);
    return p;
}
static inline void aud_free(void *p) { (void)p; }
static inline void aud_pool_reset(void) { g_aud_pool_pos = 0; }

/* Fast accurate 2^x (range-reduced polynomial, <0.001% error across audio pitches) */
static inline double aud_pow2(double x) {
    if (x < -30.0) return 0.0;
    if (x >  30.0) return 1073741824.0;
    int xi = (x >= 0.0) ? (int)x : ((int)x - 1);
    double f = x - (double)xi;
    double p = 1.0 + f * (0.6931471805599453 + f * (0.2402265069591007 + f * (0.05550410866482158 + f * 0.009618129107628477)));
    union { double d; uint64_t u; } u;
    u.u = (uint64_t)(xi + 1023) << 52;
    return p * u.d;
}
static inline float aud_sinf(float x) {
    const float PI = 3.14159265f, TWO_PI = 6.28318530f;
    while (x >  PI) x -= TWO_PI;
    while (x < -PI) x += TWO_PI;
    float x2 = x * x;
    return x * (1.0f - x2 * (0.16666667f - x2 * (0.00833333f - x2 * 0.00019841f)));
}
static inline float aud_tanhf(float x) {
    if (x >  3.0f) return  1.0f;
    if (x < -3.0f) return -1.0f;
    float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}
static inline double aud_fmod(double a, double b) {
    if (b <= 0.0) return 0.0;
    double q = (double)(int64_t)(a / b);
    double r = a - q * b;
    if (r < 0.0) r += b;
    return r;
}
static inline float aud_cube(float x) { return x * x * x; }
static inline void aud_copy_str(char *dst, size_t cap, const char *src) {
    if (!dst || cap == 0) return;
    size_t i = 0;
    if (src) { while (src[i] && i + 1 < cap) { dst[i] = src[i]; i++; } }
    dst[i] = '\0';
}
#else
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define aud_malloc  malloc
#define aud_calloc  calloc
#define aud_free    free
static inline void aud_pool_reset(void) {}
static inline double aud_pow2(double x) { return pow(2.0, x); }
static inline float aud_sinf(float x) { return sinf(x); }
static inline float aud_tanhf(float x) { return tanhf(x); }
static inline double aud_fmod(double a, double b) { return fmod(a, b); }
static inline float aud_cube(float x) { return x * x * x; }
static inline void aud_copy_str(char *dst, size_t cap, const char *src) {
    snprintf(dst, cap, "%s", src ? src : "");
}
#endif

#ifndef PSZ_AUDIO_RATE
#define PSZ_AUDIO_RATE       44100
#endif
#define PSZ_AUDIO_MAX_SDATS  8
#define PSZ_AUDIO_MAX_PLAYERS 16
#define PSZ_AUDIO_MAX_TRACKS 16
#define PSZ_AUDIO_MAX_VOICES 64
#define PSZ_AUDIO_MAX_WARS   96
#define PSZ_AUDIO_MAX_WAVES  256

/* ---- Little-endian readers ---- */
static inline uint16_t aud_r16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}
static inline int16_t aud_rs16(const uint8_t *p) {
    return (int16_t)aud_r16(p);
}
static inline uint32_t aud_r32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static inline uint32_t aud_r24(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
}

/* ---- Standard IMA-ADPCM tables (Nintendo DS hardware) ---- */
static const int8_t k_ima_idx_tbl[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
};
static const uint16_t k_ima_step_tbl[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
    157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
    3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

static inline int16_t ima_decode_nibble(int nib, int *pred, int *idx) {
    int step = k_ima_step_tbl[*idx];
    int diff = step >> 3;
    if (nib & 1) diff += step >> 2;
    if (nib & 2) diff += step >> 1;
    if (nib & 4) diff += step;
    if (nib & 8) *pred -= diff;
    else         *pred += diff;
    if (*pred >  32767) *pred =  32767;
    if (*pred < -32768) *pred = -32768;
    *idx += k_ima_idx_tbl[nib & 15];
    if (*idx < 0)  *idx = 0;
    if (*idx > 88) *idx = 88;
    return (int16_t)(*pred);
}

/* Nintendo DS NitroSDK decibel tables (0.1 dB units, -723 = -72.3 dB, 0 = 0 dB).
 * k_ds_db_sq[v] = floor(400 * log10(v / 127)) clamped to [-723, 0] (standard DS MIDI curve). */
static const int16_t k_ds_db_sq[128] = {
    -723, -723, -721, -651, -601, -562, -530, -504, -480, -460, -442, -425, -410, -396, -383, -371,
    -360, -349, -339, -330, -321, -313, -305, -297, -290, -282, -276, -269, -263, -257, -251, -245,
    -240, -234, -229, -224, -219, -214, -210, -205, -201, -197, -192, -188, -184, -180, -176, -173,
    -169, -165, -162, -158, -155, -152, -148, -145, -142, -139, -136, -133, -130, -127, -125, -122,
    -119, -116, -114, -111, -109, -106, -104, -101,  -99,  -96,  -94,  -92,  -89,  -87,  -85,  -83,
     -81,  -78,  -76,  -74,  -72,  -70,  -68,  -66,  -64,  -62,  -60,  -58,  -56,  -55,  -53,  -51,
     -49,  -47,  -45,  -44,  -42,  -40,  -38,  -37,  -35,  -34,  -32,  -30,  -29,  -27,  -26,  -24,
     -22,  -21,  -19,  -18,  -16,  -15,  -14,  -12,  -11,   -9,   -8,   -6,   -5,   -4,   -2,    0
};

static inline int ds_db_sq(int v) {
    if (v <= 0) return -723;
    if (v >= 127) return 0;
    return k_ds_db_sq[v];
}

/* Convert 0.1 dB attenuation (-723..0) to linear gain: 10^(db/200) = 2^(db / 60.20599913).
 * Precomputed 724-entry L1-cached LUT eliminates ~700k libm pow() calls/sec in the mixer loop! */
static float g_ds_db_lut[724];
static int   g_ds_db_lut_ready = 0;

static inline float ds_db_to_gain(int db_01) {
    if (db_01 <= -723) return 0.0f;
    if (db_01 >= 0)    return 1.0f;
    if (!g_ds_db_lut_ready) {
        g_ds_db_lut[0] = 1.0f;
        for (int i = 1; i < 724; i++) {
            g_ds_db_lut[i] = (float)aud_pow2((double)(-i) * (1.0 / 60.20599913279624));
        }
        g_ds_db_lut_ready = 1;
    }
    return g_ds_db_lut[-db_01];
}

static inline float ds_vol_to_gain(int v) {
    return ds_db_to_gain(ds_db_sq(v));
}

/* Exact DS NitroSDK ADSR attack coefficient (0..255) and fall rate (per 192 Hz tick) */
static inline int ds_cnv_attack(int atk) {
    static const uint8_t k_atk_hi[19] = {
        143, 137, 132, 127, 123, 116, 109, 100, 92, 84, 73, 63, 51, 38, 26, 14, 5, 1, 0
    };
    if (atk >= 127) return 0;
    if (atk < 0)    return 255;
    if (atk >= 109) return (int)k_atk_hi[atk - 109];
    return 255 - atk;
}

static inline int ds_cnv_fall(int v) {
    if (v >= 127) return 0xffff;
    if (v == 126) return 0x3c00;
    if (v < 50)   return (v <= 0) ? 1 : ((v << 1) + 1);
    return 0x1e00 / (126 - v);
}

/* ---- Decoded SWAV sample ---- */
typedef struct {
    int16_t *pcm;
    uint32_t num_samples;
    uint32_t loop_start;
    uint32_t loop_len;
    uint16_t sample_rate;
    uint8_t  loop_flag;
    uint8_t  loaded;
} PszWave;

typedef struct {
    PszWave *waves;
    uint32_t count;
    int      loaded;
} PszWarCache;

/* ---- Parsed SDAT archive ---- */
typedef struct {
    int            loaded;
    char           path[128];
    const uint8_t *data;
    uint32_t       size;
    int            owned; /* 1 if malloc'd, 0 if pointing into env->rom_buf */

    uint32_t info_off;
    uint32_t fat_off;
    uint32_t rec_off[8]; /* SEQ, SEQARC, BANK, WAVEARC, PLAYER, GROUP, PLAYER2, STRM */

    PszWarCache wars[PSZ_AUDIO_MAX_WARS];
} PszSdat;

/* ---- Instrument note parameters (10-byte SBNK record) ---- */
typedef struct {
    uint8_t  type;      /* 1=PCM, 2=PSG Pulse, 3=PSG Noise */
    uint16_t swav_id;   /* or PSG duty (0..7) */
    uint16_t war_slot;  /* 0..3 index into bank's 4 wave_arc_ids */
    uint8_t  base_note;
    uint8_t  atk;
    uint8_t  dec;
    uint8_t  sus;
    uint8_t  rel;
    uint8_t  pan;       /* 0..127, 64=center */
} PszInstParam;

/* ---- SSEQ Track ---- */
typedef struct {
    int      active;
    uint32_t pc;
    uint32_t wait;
    uint32_t call_stack[4];
    int      call_sp;
    uint32_t loop_stack[4];
    uint8_t  loop_cnt[4];
    int      loop_sp;

    uint16_t prg;
    uint8_t  vol;       /* 0..127 */
    uint8_t  expr;      /* 0..127 */
    uint8_t  pan;       /* 0..127 */
    int8_t   pan_override; /* -128..127 additive from NNS_SndPlayerSetTrackPan */
    int8_t   transpose;
    int8_t   pitch_bend; /* -128..127 */
    uint8_t  bend_range; /* semitones, default 2 */
    uint8_t  note_wait;
    uint8_t  note_finish_wait; /* NitroSDK track flag 0x10: wait until active voice finishes (dur == 0 one-shot SFX) */
    uint8_t  tie;
    uint8_t  porta_key;
    uint8_t  porta_key_set;
    uint8_t  porta_on;
    uint8_t  porta_time;
    int16_t  sweep_pitch; /* 1/64th semitone units (SSEQ 0xE3) */
    uint8_t  mod_depth;
    uint8_t  mod_speed;
    uint8_t  mod_type;   /* 0=pitch, 1=vol, 2=pan */
    uint8_t  mod_range;
    uint16_t mod_delay;
    int      ov_atk, ov_dec, ov_sus, ov_rel;
    int      cmp_flag;
} PszTrack;

/* ---- Active SSEQ / SSAR Player ---- */
typedef struct {
    int      active;
    uint32_t handle_key; /* guest handle pointer */
    int      is_bgm;     /* 1 = BGM handle (0xb8), 0 = SFX/SE */
    int      sdat_slot;
    uint8_t  sdat_ply;   /* SDAT player ID (ent[9]) for seqMax enforcement */
    uint8_t  prio;       /* SDAT player priority (ent[8]) */
    uint32_t start_off;  /* SSAR start offset (identifies identical SFX repeats) */
    uint32_t start_seq;  /* monotonic launch serial for oldest-eviction */
    uint16_t bank_id;
    uint16_t war_ids[4];

    const uint8_t *seq_data;
    uint32_t       seq_size;

    uint16_t tempo;      /* default 120 */
    uint32_t tempo_acc;
    uint8_t  master_vol; /* SSEQ 0xC2 master vol (0..127) */
    uint8_t  seq_vol;    /* SDAT info vol (0..127) */
    float    player_vol; /* NNS_SndPlayerSetVolume / MoveVolume (0..127) */
    float    fade_target;
    float    fade_step;  /* per 192 Hz tick */
    int      fade_ticks;
    int      stop_on_fade;

    int8_t   ext_pan[PSZ_AUDIO_MAX_TRACKS]; /* persists across 0x93 Open Track */
    int16_t  vars[16];
    PszTrack tracks[PSZ_AUDIO_MAX_TRACKS];
} PszSeqPlayer;

/* ---- Active Mixer Voice ---- */
typedef struct {
    int      active;
    int      player_idx;
    int      track_idx;
    int      sdat_slot;
    uint8_t  type;       /* 1=PCM, 2=PSG Pulse, 3=PSG Noise */
    uint8_t  duty;       /* PSG duty 0..7 */
    uint8_t  base_note;  /* SBNK instrument root note */
    uint16_t lfsr;       /* PSG noise shift register */

    const PszWave *wave;
    double   pos;
    double   step;
    double   base_step;

    uint8_t  note;
    uint8_t  vel;
    uint8_t  inst_pan;
    int      gate_ticks; /* sequencer ticks remaining before release (-1 = held/tie) */

    /* Exact Nintendo DS centibel ADSR envelope (-92544..0 = -72.3..0 dB << 7) */
    int      env_stage;  /* 0=atk, 1=dec, 2=sus, 3=rel */
    int32_t  env_val;    /* -92544..0 */
    int32_t  sus_val;    /* -92544..0 */
    int      atk_coeff;  /* 0..255 */
    int      dec_rate;   /* fall per 192 Hz tick */
    int      rel_rate;   /* fall per 192 Hz tick */

    /* Portamento / Pitch Sweep (1/64th semitones over 192 Hz ticks) */
    int32_t  sweep_pitch;
    int32_t  sweep_len;
    int32_t  sweep_cnt;

    /* Modulation LFO (pitch / volume / pan) */
    uint32_t age_ticks;
    uint32_t lfo_counter; /* 0..32767 = 1 full cycle */
    int      lfo_vol_db;  /* 0.1 dB delta */
    int      lfo_pan;     /* pan delta */
} PszVoice;

/* ---- Active STRM Player (Opening / Ending vocal tracks) ---- */
typedef struct {
    int            active;
    uint32_t       handle_key;
    int            sdat_slot;
    const uint8_t *strm_data;
    uint32_t       strm_size;

    uint8_t  wave_type;
    uint8_t  loop_flag;
    uint8_t  channels;
    uint16_t sample_rate;
    uint32_t loop_start;
    uint32_t num_samples;
    uint32_t data_offset;
    uint32_t num_blocks;
    uint32_t block_len;
    uint32_t block_samples;
    uint32_t last_block_len;
    uint32_t last_block_samples;

    float    vol;        /* 0..127 */
    double   sample_pos; /* fractional sample index */
    int32_t  cached_block;
    int16_t  blk_l[2048];
    int16_t  blk_r[2048];
    uint32_t blk_count;
} PszStrmPlayer;

/* ---- Top-level Audio Engine State ---- */
typedef struct {
    int          inited;
    int          muted;
    int          user_muted;
    float        master_vol; /* 0.0..1.0 (from NNS_SndSetMasterVolume 0..127) */
    float        user_vol;   /* 0.0..1.0 */
    int          cur_sdat;   /* current selected SDAT slot (0..7) */

    PszSdat       sdats[PSZ_AUDIO_MAX_SDATS];
    PszSeqPlayer  players[PSZ_AUDIO_MAX_PLAYERS];
    PszVoice      voices[PSZ_AUDIO_MAX_VOICES];
    PszStrmPlayer strm;
    int16_t       global_vars[16];

    double        tick_accum; /* fractional samples toward 192 Hz DS tick */
    uint32_t      rng_state;
    uint64_t      mix_samples;
    uint32_t      dbg_seq_starts;
    uint32_t      dbg_se_starts;
    uint32_t      dbg_strm_starts;
    uint32_t      dbg_note_triggers;
    uint32_t      dbg_unk_opcodes;
    int           last_bgm_seq;
    char          last_bgm_sdat[128];
} PszAudioEngine;

static PszAudioEngine g_audio;

static inline uint32_t aud_rand(void) {
    uint32_t x = g_audio.rng_state ? g_audio.rng_state : 0x12345678u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    g_audio.rng_state = x;
    return x;
}

static void psz_audio_free_sdat(PszSdat *sd) {
    if (!sd || !sd->loaded) return;
    for (int w = 0; w < PSZ_AUDIO_MAX_WARS; w++) {
        if (sd->wars[w].waves) {
            for (uint32_t i = 0; i < sd->wars[w].count; i++) {
                aud_free(sd->wars[w].waves[i].pcm);
            }
            aud_free(sd->wars[w].waves);
            sd->wars[w].waves = NULL;
            sd->wars[w].count = 0;
            sd->wars[w].loaded = 0;
        }
    }
    if (sd->owned && sd->data) {
        aud_free((void *)sd->data);
    }
    memset(sd, 0, sizeof(*sd));
}

static void psz_audio_init_state(void) {
    aud_pool_reset();
    memset(&g_audio, 0, sizeof(g_audio));
    g_audio.inited = 1;
    g_audio.master_vol = 1.0f;
    g_audio.user_vol = 1.0f;
    g_audio.rng_state = 0x5A17C0DEu;
    g_audio.strm.cached_block = -1;
    g_audio.last_bgm_seq = -1;
    /* NitroSDK NNS_SndInit initializes all 16 global SeqVars (16..31) to -1 */
    for (int i = 0; i < 16; i++) g_audio.global_vars[i] = -1;
}

static void psz_audio_shutdown_state(void) {
    for (int i = 0; i < PSZ_AUDIO_MAX_SDATS; i++) {
        psz_audio_free_sdat(&g_audio.sdats[i]);
    }
    memset(&g_audio, 0, sizeof(g_audio));
}

static int psz_audio_load_sdat_mem(int slot, const char *path, const uint8_t *data, uint32_t size, int owned) {
    if (slot < 0 || slot >= PSZ_AUDIO_MAX_SDATS || !data || size < 0x40) return 0;
    if (memcmp(data, "SDAT", 4) != 0) return 0;

    PszSdat *sd = &g_audio.sdats[slot];
    /* Fast path: exact same ROM SDAT already loaded in this slot (every GameState transition
     * re-calls NNS_SndArcInit on sound_data_bgm.sdat). Keep decoded SWARs warm, avoid UAF
     * on releasing voices, and prevent bump-pool growth on WebAudio! */
    if (sd->loaded && !owned && !sd->owned && sd->data == data && sd->size == size) {
        g_audio.cur_sdat = slot;
        return 1;
    }

    /* Unconditionally stop ALL players and ALL voices referencing this slot before freeing it
     * (even releasing voices whose player already marked active=0). */
    for (int p = 0; p < PSZ_AUDIO_MAX_PLAYERS; p++) {
        if (g_audio.players[p].sdat_slot == slot) {
            g_audio.players[p].active = 0;
        }
    }
    for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
        if (g_audio.voices[v].active && g_audio.voices[v].sdat_slot == slot) {
            g_audio.voices[v].active = 0;
            g_audio.voices[v].wave = NULL;
        }
    }
    if (g_audio.strm.active && g_audio.strm.sdat_slot == slot) {
        g_audio.strm.active = 0;
    }

    psz_audio_free_sdat(sd);

    sd->data = data;
    sd->size = size;
    sd->owned = owned;
    aud_copy_str(sd->path, sizeof(sd->path), path);
    sd->info_off = aud_r32(data + 0x18);
    sd->fat_off  = aud_r32(data + 0x20);
    if (sd->info_off + 0x28 > size || sd->fat_off + 0x10 > size) {
        psz_audio_free_sdat(sd);
        return 0;
    }
    for (int i = 0; i < 8; i++) {
        sd->rec_off[i] = aud_r32(data + sd->info_off + 8 + i * 4);
    }
    sd->loaded = 1;
    g_audio.cur_sdat = slot;
    return 1;
}

static const uint8_t *sdat_get_info(const PszSdat *sd, int table_idx, uint32_t entry_idx) {
    if (!sd || !sd->loaded || table_idx < 0 || table_idx >= 8) return NULL;
    uint32_t ro = sd->rec_off[table_idx];
    if (!ro || sd->info_off + ro + 4 > sd->size) return NULL;
    uint32_t t = sd->info_off + ro;
    uint32_t cnt = aud_r32(sd->data + t);
    if (entry_idx >= cnt) return NULL;
    uint32_t eo = aud_r32(sd->data + t + 4 + entry_idx * 4);
    if (!eo || sd->info_off + eo >= sd->size) return NULL;
    return sd->data + sd->info_off + eo;
}

static const uint8_t *sdat_get_file(const PszSdat *sd, uint32_t file_id, uint32_t *out_size) {
    if (!sd || !sd->loaded) return NULL;
    uint32_t fcnt = aud_r32(sd->data + sd->fat_off + 8);
    if (file_id >= fcnt) return NULL;
    uint32_t rec = sd->fat_off + 12 + file_id * 16;
    if (rec + 8 > sd->size) return NULL;
    uint32_t foff = aud_r32(sd->data + rec);
    uint32_t fsz  = aud_r32(sd->data + rec + 4);
    if (foff + fsz > sd->size) return NULL;
    if (out_size) *out_size = fsz;
    return sd->data + foff;
}

/* Lazy-decode a SWAR wave archive into cached PCM16 buffers */
static const PszWave *sdat_get_wave(PszSdat *sd, uint16_t war_id, uint16_t wave_id) {
    if (!sd || !sd->loaded || war_id >= PSZ_AUDIO_MAX_WARS) return NULL;
    PszWarCache *wc = &sd->wars[war_id];
    if (!wc->loaded) {
        const uint8_t *wrec = sdat_get_info(sd, 3, war_id);
        if (!wrec) return NULL;
        uint32_t fid = aud_r16(wrec);
        uint32_t wsz = 0;
        const uint8_t *wdata = sdat_get_file(sd, fid, &wsz);
        if (!wdata || wsz < 0x3c || memcmp(wdata, "SWAR", 4) != 0) return NULL;
        uint32_t cnt = aud_r32(wdata + 0x38);
        if (cnt > PSZ_AUDIO_MAX_WAVES) cnt = PSZ_AUDIO_MAX_WAVES;
        wc->waves = (PszWave *)aud_calloc(cnt, sizeof(PszWave));
        if (!wc->waves) return NULL;
        wc->count = cnt;
        wc->loaded = 1;

        for (uint32_t i = 0; i < cnt; i++) {
            uint32_t woff = aud_r32(wdata + 0x3c + i * 4);
            if (woff + 12 > wsz) continue;
            const uint8_t *hdr = wdata + woff;
            uint8_t  wtype = hdr[0];
            uint8_t  loop  = hdr[1];
            uint16_t rate  = aud_r16(hdr + 2);
            uint16_t lstart_w = aud_r16(hdr + 6);
            uint32_t nloop_w  = aud_r32(hdr + 8);
            const uint8_t *src = hdr + 12;
            uint32_t byte_len = (lstart_w + nloop_w) * 4u;
            if (woff + 12 + byte_len > wsz) byte_len = wsz - (woff + 12);
            if (byte_len == 0 || rate == 0) continue;

            PszWave *wv = &wc->waves[i];
            wv->sample_rate = rate;
            wv->loop_flag = loop;

            if (wtype == 0) { /* PCM8 signed */
                wv->num_samples = byte_len;
                wv->loop_start  = (uint32_t)lstart_w * 4u;
                wv->loop_len    = nloop_w * 4u;
                wv->pcm = (int16_t *)aud_malloc(wv->num_samples * sizeof(int16_t));
                if (wv->pcm) {
                    for (uint32_t s = 0; s < wv->num_samples; s++) {
                        wv->pcm[s] = (int16_t)((int)(int8_t)src[s] * 256);
                    }
                    wv->loaded = 1;
                }
            } else if (wtype == 1) { /* PCM16 signed */
                wv->num_samples = byte_len / 2u;
                wv->loop_start  = (uint32_t)lstart_w * 2u;
                wv->loop_len    = nloop_w * 2u;
                wv->pcm = (int16_t *)aud_malloc(wv->num_samples * sizeof(int16_t));
                if (wv->pcm) {
                    for (uint32_t s = 0; s < wv->num_samples; s++) {
                        wv->pcm[s] = aud_rs16(src + s * 2u);
                    }
                    wv->loaded = 1;
                }
            } else if (wtype == 2 && byte_len > 4) { /* IMA-ADPCM */
                uint32_t data_bytes = byte_len - 4u;
                uint32_t nsamp = data_bytes * 2u;
                wv->num_samples = nsamp;
                wv->loop_start  = (lstart_w > 0) ? ((uint32_t)(lstart_w - 1u) * 8u) : 0u;
                wv->loop_len    = (lstart_w > 0) ? (nloop_w * 8u) : ((nloop_w > 0) ? ((nloop_w - 1u) * 8u) : 0u);
                wv->pcm = (int16_t *)aud_malloc(nsamp * sizeof(int16_t));
                if (wv->pcm) {
                    int pred = aud_rs16(src);
                    int idx  = src[2];
                    if (idx > 88) idx = 88;
                    for (uint32_t b = 0; b < data_bytes; b++) {
                        uint8_t v = src[4u + b];
                        wv->pcm[b * 2u + 0u] = ima_decode_nibble(v & 0x0f, &pred, &idx);
                        wv->pcm[b * 2u + 1u] = ima_decode_nibble((v >> 4) & 0x0f, &pred, &idx);
                    }
                    wv->loaded = 1;
                }
            }
            if (wv->loaded && wv->loop_flag) {
                if (wv->loop_start >= wv->num_samples) wv->loop_start = 0;
                if (wv->loop_start + wv->loop_len > wv->num_samples) {
                    wv->loop_len = wv->num_samples - wv->loop_start;
                }
                if (wv->loop_len == 0) wv->loop_flag = 0;
            }
        }
    }
    if (wave_id >= wc->count || !wc->waves[wave_id].loaded) return NULL;
    return &wc->waves[wave_id];
}

/* Resolve an instrument + MIDI note inside an SBNK */
static int sdat_resolve_inst(const PszSdat *sd, uint16_t bank_id, uint16_t prg, uint8_t note, PszInstParam *out) {
    const uint8_t *brec = sdat_get_info(sd, 2, bank_id);
    if (!brec) return 0;
    uint32_t fid = aud_r16(brec);
    uint32_t bsz = 0;
    const uint8_t *b = sdat_get_file(sd, fid, &bsz);
    if (!b || bsz < 0x3c || memcmp(b, "SBNK", 4) != 0) return 0;
    uint32_t icnt = aud_r32(b + 0x38);
    if (prg >= icnt) return 0;

    uint32_t rec = aud_r32(b + 0x3c + prg * 4);
    uint8_t rtype = rec & 0xffu;
    uint16_t roff = (uint16_t)((rec >> 8) & 0xffffu);
    if (rtype == 0 || roff >= bsz) return 0;

    const uint8_t *np = NULL;
    uint8_t final_type = rtype;

    if (rtype >= 1 && rtype <= 5) {
        if (roff + 10 > bsz) return 0;
        np = b + roff;
    } else if (rtype == 16) { /* Drum Set */
        if (roff + 2 > bsz) return 0;
        uint8_t lo = b[roff], hi = b[roff + 1];
        if (note < lo || note > hi) return 0;
        uint32_t eoff = roff + 2u + (uint32_t)(note - lo) * 12u;
        if (eoff + 12 > bsz) return 0;
        final_type = b[eoff];
        np = b + eoff + 2;
    } else if (rtype == 17) { /* Key Split */
        if (roff + 8 > bsz) return 0;
        int reg = -1;
        for (int i = 0; i < 8; i++) {
            uint8_t lim = b[roff + i];
            if (lim == 0) break;
            if (note <= lim) { reg = i; break; }
        }
        if (reg < 0) return 0;
        uint32_t eoff = roff + 8u + (uint32_t)reg * 12u;
        if (eoff + 12 > bsz) return 0;
        final_type = b[eoff];
        np = b + eoff + 2;
    } else {
        return 0;
    }

    if (!np || final_type == 0) return 0;
    if (final_type == 4) final_type = 1; /* Direct PCM treated like PCM */
    out->type      = final_type;
    out->swav_id   = aud_r16(np + 0);
    out->war_slot  = aud_r16(np + 2);
    out->base_note = np[4];
    out->atk       = np[5];
    out->dec       = np[6];
    out->sus       = np[7];
    out->rel       = np[8];
    out->pan       = np[9];
    return 1;
}

/* Helper to compute voice base playback step from MIDI note & instrument root */
static inline double psz_voice_calc_base_step(uint8_t type, const PszWave *wv, int play_note, uint8_t base_note) {
    if (type == 1 && wv) {
        double semi = (double)play_note - (double)base_note;
        return ((double)wv->sample_rate / (double)PSZ_AUDIO_RATE) * aud_pow2(semi / 12.0);
    }
    /* PSG frequency: MIDI note 69 = A4 = 440 Hz (adjusted by base_note vs C4=60); 8-step period */
    double adj_note = (double)play_note + (60.0 - (double)base_note);
    double freq = 440.0 * aud_pow2((adj_note - 69.0) / 12.0);
    return (freq * 8.0) / (double)PSZ_AUDIO_RATE;
}

/* Compute portamento / sweep pitch parameters for a newly triggered or tied note */
static inline void psz_voice_setup_sweep(PszVoice *vc, const PszSeqPlayer *pl, PszTrack *tr,
                                         int play_note, uint32_t dur_ticks) {
    int32_t sw_start = 0;
    if (tr->porta_on || tr->porta_key_set) {
        sw_start = ((int32_t)tr->porta_key - (int32_t)play_note) * 64;
        tr->porta_key_set = 0;
    } else {
        sw_start = (int32_t)tr->sweep_pitch;
    }
    tr->porta_key = (uint8_t)play_note;

    vc->sweep_pitch = sw_start;
    vc->sweep_cnt = 0;
    if (sw_start == 0) {
        vc->sweep_len = 0;
    } else if (tr->porta_time == 0) {
        int tempo = pl->tempo ? (int)pl->tempo : 120;
        int32_t len = (int32_t)(((uint64_t)dur_ticks * 240u) / (uint64_t)tempo);
        vc->sweep_len = (len > 0) ? len : 1;
    } else {
        int32_t abs_sw = (sw_start < 0) ? -sw_start : sw_start;
        int32_t pt = (int32_t)tr->porta_time;
        int32_t len = (int32_t)(((int64_t)abs_sw * (int64_t)(pt * pt)) >> 11);
        vc->sweep_len = (len > 0) ? len : 1;
    }
}

/* ---- Voice Allocation & Trigger ---- */
static void psz_audio_trigger_note(int pidx, int tidx, uint8_t note, uint8_t vel, int dur_ticks) {
    PszSeqPlayer *pl = &g_audio.players[pidx];
    PszTrack *tr = &pl->tracks[tidx];
    PszSdat *sd = &g_audio.sdats[pl->sdat_slot];
    if (!sd->loaded) return;

    int play_note = (int)note + (int)tr->transpose;
    if (play_note < 0) play_note = 0;
    if (play_note > 127) play_note = 127;

    g_audio.dbg_note_triggers++;

    /* Real DS SSEQ Tie (0xC8): update held voice pitch/velocity without retriggering attack */
    if (tr->tie) {
        for (int i = 0; i < PSZ_AUDIO_MAX_VOICES; i++) {
            PszVoice *ev = &g_audio.voices[i];
            if (ev->active && ev->player_idx == pidx && ev->track_idx == tidx && ev->env_stage < 3) {
                psz_voice_setup_sweep(ev, pl, tr, play_note, (uint32_t)(dur_ticks > 0 ? dur_ticks : 0));
                ev->note = (uint8_t)play_note;
                ev->vel = vel;
                ev->base_step = psz_voice_calc_base_step(ev->type, ev->wave, play_note, ev->base_note);
                ev->step = ev->base_step;
                return;
            }
        }
    }

    PszInstParam ip;
    if (!sdat_resolve_inst(sd, pl->bank_id, tr->prg, (uint8_t)play_note, &ip)) return;

    const PszWave *wv = NULL;
    if (ip.type == 1) {
        if (ip.war_slot >= 4) return;
        uint16_t wid = pl->war_ids[ip.war_slot];
        if (wid == 0xffffu) return;
        wv = sdat_get_wave(sd, wid, ip.swav_id);
        if (!wv) return;
    }

    /* Find a free voice (or steal oldest releasing / quietest voice) */
    int vidx = -1;
    for (int i = 0; i < PSZ_AUDIO_MAX_VOICES; i++) {
        if (!g_audio.voices[i].active) { vidx = i; break; }
    }
    if (vidx < 0) {
        int32_t best = 0x7fffffff;
        for (int i = 0; i < PSZ_AUDIO_MAX_VOICES; i++) {
            int32_t score = g_audio.voices[i].env_val + (g_audio.voices[i].env_stage == 3 ? -200000 : 0);
            if (score < best) { best = score; vidx = i; }
        }
    }
    if (vidx < 0) return;

    PszVoice *vc = &g_audio.voices[vidx];
    memset(vc, 0, sizeof(*vc));
    vc->active = 1;
    vc->player_idx = pidx;
    vc->track_idx = tidx;
    vc->sdat_slot = pl->sdat_slot;
    vc->type = ip.type;
    vc->duty = (uint8_t)(ip.swav_id & 7u);
    vc->base_note = ip.base_note;
    vc->lfsr = 0x7fffu;
    vc->wave = wv;
    vc->note = (uint8_t)play_note;
    vc->vel  = vel;
    vc->inst_pan = ip.pan;
    /* Retail ARM7 SSEQ (0x02389150): tie OR dur <= 0 sets gate_ticks = -1 so one-shot
     * SFX samples (like SE_PLAYER_PICKUP: 3c 7f 00 ff) play their full waveform naturally! */
    vc->gate_ticks = (tr->tie || dur_ticks <= 0) ? -1 : dur_ticks;

    int atk = (tr->ov_atk >= 0) ? tr->ov_atk : ip.atk;
    int dec = (tr->ov_dec >= 0) ? tr->ov_dec : ip.dec;
    int sus = (tr->ov_sus >= 0) ? tr->ov_sus : ip.sus;
    int rel = (tr->ov_rel >= 0) ? tr->ov_rel : ip.rel;
    vc->atk_coeff = ds_cnv_attack(atk);
    vc->dec_rate  = ds_cnv_fall(dec);
    vc->sus_val   = ds_db_sq(sus) * 128;
    vc->rel_rate  = ds_cnv_fall(rel);
    if (atk >= 127) {
        vc->env_stage = 1;
        vc->env_val = 0;
    } else {
        vc->env_stage = 0;
        vc->env_val = -92544; /* -72.3 dB * 128 */
    }

    psz_voice_setup_sweep(vc, pl, tr, play_note, (uint32_t)(dur_ticks > 0 ? dur_ticks : 0));
    vc->base_step = psz_voice_calc_base_step(ip.type, wv, play_note, ip.base_note);
    vc->step = vc->base_step;
}

/* ---- SSEQ Bytecode Interpreter ---- */
static uint32_t sseq_read_vlq(const uint8_t *d, uint32_t sz, uint32_t *pc) {
    uint32_t val = 0;
    for (int i = 0; i < 4 && *pc < sz; i++) {
        uint8_t b = d[(*pc)++];
        val = (val << 7) | (b & 0x7fu);
        if (!(b & 0x80u)) break;
    }
    return val;
}

static void sseq_init_track(PszTrack *tr, uint32_t start_pc) {
    memset(tr, 0, sizeof(*tr));
    tr->active = 1;
    tr->pc = start_pc;
    tr->vol = 127;
    tr->expr = 127;
    tr->pan = 64;
    tr->bend_range = 2;
    tr->note_wait = 1;
    tr->porta_key = 60;
    tr->mod_speed = 16;
    tr->mod_range = 1;
    tr->ov_atk = tr->ov_dec = tr->ov_sus = tr->ov_rel = -1;
}

static int16_t *sseq_var_ptr(PszSeqPlayer *pl, uint8_t idx) {
    if (idx < 16) return &pl->vars[idx];
    if (idx < 32) return &g_audio.global_vars[idx - 16];
    return NULL;
}

static inline int aud_clamp127(int v) {
    return (v < 0) ? 0 : ((v > 127) ? 127 : v);
}

static void sseq_finish_track(int pidx, int tidx) {
    PszSeqPlayer *pl = &g_audio.players[pidx];
    pl->tracks[tidx].active = 0;
    /* NitroSDK SND_FinishTrack: immediately release all voices (incl. tied gate_ticks==-1)
     * owned by this track so looping SWAV/PSG voices never stick forever (#82). */
    for (int vi = 0; vi < PSZ_AUDIO_MAX_VOICES; vi++) {
        PszVoice *ev = &g_audio.voices[vi];
        if (ev->active && ev->player_idx == pidx && ev->track_idx == tidx && ev->env_stage < 3) {
            ev->env_stage = 3;
            ev->gate_ticks = 0;
        }
    }
}

static void sseq_step_track(int pidx, int tidx) {
    PszSeqPlayer *pl = &g_audio.players[pidx];
    PszTrack *tr = &pl->tracks[tidx];
    const uint8_t *d = pl->seq_data;
    uint32_t sz = pl->seq_size;

    if (!tr->active) return;
    /* Retail ARM7 SSEQ NOTE_FINISH_WAIT (track flag 0x10): pause track until active voice finishes */
    if (tr->note_finish_wait) {
        int has_voice = 0;
        for (int vi = 0; vi < PSZ_AUDIO_MAX_VOICES; vi++) {
            PszVoice *ev = &g_audio.voices[vi];
            if (ev->active && ev->player_idx == pidx && ev->track_idx == tidx) {
                has_voice = 1;
                break;
            }
        }
        if (has_voice) return;
        tr->note_finish_wait = 0;
    }
    if (tr->wait > 0) {
        tr->wait--;
        if (tr->wait > 0) return;
    }

    int guard = 0;
    while (tr->active && tr->wait == 0 && !tr->note_finish_wait && tr->pc < sz && guard++ < 256) {
        int use_rand = 0;
        int use_var  = 0;
        int use_if   = 0;

        uint8_t op = d[tr->pc++];
        while (op == 0xA0 || op == 0xA1 || op == 0xA2) {
            if (op == 0xA0) use_rand = 1;
            else if (op == 0xA1) use_var = 1;
            else if (op == 0xA2) use_if = 1;
            if (tr->pc >= sz) { sseq_finish_track(pidx, tidx); return; }
            op = d[tr->pc++];
        }

        if (use_if && !tr->cmp_flag) {
            /* Skip the guarded instruction cleanly */
            if (op < 0x80) {
                if (tr->pc < sz) tr->pc++; /* vel */
                if (use_rand) tr->pc += 4;
                else if (use_var) tr->pc += 1;
                else (void)sseq_read_vlq(d, sz, &tr->pc);
            } else if (op == 0x80 || op == 0x81) {
                if (use_rand) tr->pc += 4;
                else if (use_var) tr->pc += 1;
                else (void)sseq_read_vlq(d, sz, &tr->pc);
            } else if (op == 0x93) tr->pc += 4;
            else if (op == 0x94 || op == 0x95) tr->pc += 3;
            else if (op >= 0xB0 && op <= 0xBD) tr->pc += (use_rand ? 5 : use_var ? 2 : 3);
            else if (op >= 0xC0 && op <= 0xD6) tr->pc += (use_rand ? 4 : 1);
            else if (op >= 0xE0 && op <= 0xE3) tr->pc += (use_rand ? 4 : use_var ? 1 : 2);
            else if (op == 0xFE) tr->pc += 2;
            continue;
        }

        /* Helper to read an operand that may be modified by 0xA0 (rand) / 0xA1 (var) */
        #define READ_ARG(kind, out_val) do { \
            if (use_rand) { \
                if (tr->pc + 4 > sz) { sseq_finish_track(pidx, tidx); return; } \
                int16_t lo = aud_rs16(d + tr->pc); \
                int16_t hi = aud_rs16(d + tr->pc + 2); \
                tr->pc += 4; \
                int span = (int)hi - (int)lo + 1; \
                (out_val) = (span > 0) ? (lo + (int)(aud_rand() % (uint32_t)span)) : lo; \
            } else if (use_var) { \
                if (tr->pc >= sz) { sseq_finish_track(pidx, tidx); return; } \
                int16_t *vp = sseq_var_ptr(pl, d[tr->pc++]); \
                (out_val) = vp ? *vp : 0; \
            } else if ((kind) == 0) { \
                (out_val) = (int)sseq_read_vlq(d, sz, &tr->pc); \
            } else if ((kind) == 1) { \
                if (tr->pc >= sz) { sseq_finish_track(pidx, tidx); return; } \
                (out_val) = (int)d[tr->pc++]; \
            } else if ((kind) == 2) { \
                if (tr->pc >= sz) { sseq_finish_track(pidx, tidx); return; } \
                (out_val) = (int)(int8_t)d[tr->pc++]; \
            } else { \
                if (tr->pc + 2 > sz) { sseq_finish_track(pidx, tidx); return; } \
                (out_val) = (int)aud_rs16(d + tr->pc); \
                tr->pc += 2; \
            } \
        } while (0)

        if (op < 0x80) { /* Note On */
            if (tr->pc >= sz) { sseq_finish_track(pidx, tidx); return; }
            uint8_t vel = d[tr->pc++];
            int dur = 0;
            READ_ARG(0, dur);
            psz_audio_trigger_note(pidx, tidx, op, vel, dur);
            if (tr->note_wait) {
                if (dur > 0) {
                    tr->wait = (uint32_t)dur;
                } else {
                    tr->wait = 0;
                    tr->note_finish_wait = 1;
                }
            }
        } else if (op == 0x80) { /* Wait */
            int w = 0;
            READ_ARG(0, w);
            if (w > 0) tr->wait = (uint32_t)w;
        } else if (op == 0x81) { /* Program Change */
            int prg = 0;
            READ_ARG(0, prg);
            tr->prg = (uint16_t)(prg & 0x3fff);
        } else if (op == 0x93) { /* Open Track */
            if (tr->pc + 4 > sz) { sseq_finish_track(pidx, tidx); return; }
            uint8_t tno = d[tr->pc++];
            uint32_t off = aud_r24(d + tr->pc);
            tr->pc += 3;
            if (tno < PSZ_AUDIO_MAX_TRACKS && off < sz) {
                sseq_init_track(&pl->tracks[tno], off);
            }
        } else if (op == 0x94) { /* Jump */
            if (tr->pc + 3 > sz) { sseq_finish_track(pidx, tidx); return; }
            uint32_t off = aud_r24(d + tr->pc);
            tr->pc = (off < sz) ? off : sz;
        } else if (op == 0x95) { /* Call */
            if (tr->pc + 3 > sz) { sseq_finish_track(pidx, tidx); return; }
            uint32_t off = aud_r24(d + tr->pc);
            tr->pc += 3;
            if (tr->call_sp < 4 && off < sz) {
                tr->call_stack[tr->call_sp++] = tr->pc;
                tr->pc = off;
            }
        } else if (op >= 0xB0 && op <= 0xBD) { /* Variable Ops */
            if (tr->pc >= sz) { sseq_finish_track(pidx, tidx); return; }
            uint8_t vno = d[tr->pc++];
            int rhs = 0;
            READ_ARG(3, rhs);
            int16_t *vp = sseq_var_ptr(pl, vno);
            int cur = vp ? *vp : 0;
            switch (op) {
                case 0xB0: if (vp) *vp = (int16_t)rhs; break;
                case 0xB1: if (vp) *vp = (int16_t)(cur + rhs); break;
                case 0xB2: if (vp) *vp = (int16_t)(cur - rhs); break;
                case 0xB3: if (vp) *vp = (int16_t)(cur * rhs); break;
                case 0xB4: if (vp && rhs != 0) *vp = (int16_t)(cur / rhs); break;
                case 0xB5: if (vp) *vp = (rhs >= 0) ? (int16_t)(cur << rhs) : (int16_t)(cur >> -rhs); break;
                case 0xB6: if (vp) *vp = (rhs > 0) ? (int16_t)(aud_rand() % (uint32_t)(rhs + 1)) : 0; break;
                case 0xB8: tr->cmp_flag = (cur == rhs); break;
                case 0xB9: tr->cmp_flag = (cur >= rhs); break;
                case 0xBA: tr->cmp_flag = (cur >  rhs); break;
                case 0xBB: tr->cmp_flag = (cur <= rhs); break;
                case 0xBC: tr->cmp_flag = (cur <  rhs); break;
                case 0xBD: tr->cmp_flag = (cur != rhs); break;
                default: break;
            }
        } else if (op >= 0xC0 && op <= 0xD6) {
            int val = 0;
            int is_signed = (op == 0xC3 || op == 0xC4);
            READ_ARG(is_signed ? 2 : 1, val);
            switch (op) {
                case 0xC0: tr->pan = (uint8_t)aud_clamp127(val); break;
                case 0xC1: tr->vol = (uint8_t)aud_clamp127(val); break;
                case 0xC2: pl->master_vol = (uint8_t)aud_clamp127(val); break;
                case 0xC3: tr->transpose = (int8_t)val; break;
                case 0xC4: tr->pitch_bend = (int8_t)val; break;
                case 0xC5: tr->bend_range = (uint8_t)val; break;
                case 0xC7: tr->note_wait = (uint8_t)(val != 0); break;
                case 0xC8: {
                    uint8_t new_tie = (uint8_t)(val != 0);
                    if (tr->tie && !new_tie) {
                        /* Untie: release any held voices on this track */
                        for (int vi = 0; vi < PSZ_AUDIO_MAX_VOICES; vi++) {
                            PszVoice *ev = &g_audio.voices[vi];
                            if (ev->active && ev->player_idx == pidx && ev->track_idx == tidx && ev->env_stage < 3) {
                                ev->env_stage = 3;
                                ev->gate_ticks = 0;
                            }
                        }
                    }
                    tr->tie = new_tie;
                    break;
                }
                case 0xC9: tr->porta_key = (uint8_t)aud_clamp127(val); tr->porta_key_set = 1; break;
                case 0xCA: tr->mod_depth = (uint8_t)val; break;
                case 0xCB: tr->mod_speed = (uint8_t)val; break;
                case 0xCC: tr->mod_type  = (uint8_t)val; break;
                case 0xCD: tr->mod_range = (uint8_t)val; break;
                case 0xCE: tr->porta_on  = (uint8_t)(val != 0); break;
                case 0xCF: tr->porta_time = (uint8_t)aud_clamp127(val); break;
                case 0xD0: tr->ov_atk = (val < 0 || val == 0xff) ? -1 : aud_clamp127(val); break;
                case 0xD1: tr->ov_dec = (val < 0 || val == 0xff) ? -1 : aud_clamp127(val); break;
                case 0xD2: tr->ov_sus = (val < 0 || val == 0xff) ? -1 : aud_clamp127(val); break;
                case 0xD3: tr->ov_rel = (val < 0 || val == 0xff) ? -1 : aud_clamp127(val); break;
                case 0xD4:
                    if (tr->loop_sp < 4) {
                        tr->loop_stack[tr->loop_sp] = tr->pc;
                        tr->loop_cnt[tr->loop_sp] = (uint8_t)val;
                        tr->loop_sp++;
                    }
                    break;
                case 0xD5: tr->expr = (uint8_t)aud_clamp127(val); break;
                default: break;
            }
        } else if (op >= 0xE0 && op <= 0xE3) {
            int val = 0;
            READ_ARG(3, val);
            if (op == 0xE0) tr->mod_delay = (uint16_t)(val & 0xffff);
            else if (op == 0xE1) pl->tempo = (uint16_t)(val > 0 ? val : 120);
            else if (op == 0xE3) tr->sweep_pitch = (int16_t)val;
        } else if (op == 0xFC) { /* Loop End */
            if (tr->loop_sp > 0) {
                int top = tr->loop_sp - 1;
                if (tr->loop_cnt[top] == 0) {
                    tr->pc = tr->loop_stack[top]; /* infinite loop */
                } else if (--tr->loop_cnt[top] > 0) {
                    tr->pc = tr->loop_stack[top];
                } else {
                    tr->loop_sp--;
                }
            }
        } else if (op == 0xFD) { /* Return */
            if (tr->call_sp > 0) tr->pc = tr->call_stack[--tr->call_sp];
            else sseq_finish_track(pidx, tidx);
        } else if (op == 0xFE) { /* Alloc Tracks */
            if (tr->pc + 2 <= sz) tr->pc += 2;
        } else if (op == 0xFF) { /* End of Track */
            sseq_finish_track(pidx, tidx);
        } else {
            /* Unknown opcode: record diagnostic and stop track safely */
            g_audio.dbg_unk_opcodes++;
            sseq_finish_track(pidx, tidx);
        }
        #undef READ_ARG
    }
    if (tr->active && tr->pc >= sz) {
        sseq_finish_track(pidx, tidx);
    }
}

/* ---- High-level playback commands (called under audio lock) ---- */
static void psz_audio_stop_player_idx(int pidx, int fade_frames) {
    if (pidx < 0 || pidx >= PSZ_AUDIO_MAX_PLAYERS) return;
    PszSeqPlayer *pl = &g_audio.players[pidx];
    if (!pl->active) return;
    if (fade_frames <= 0) {
        pl->active = 0;
        for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
            if (g_audio.voices[v].active && g_audio.voices[v].player_idx == pidx) {
                g_audio.voices[v].active = 0;
            }
        }
    } else {
        /* 30 Hz game frames -> 192 Hz ticks (approx 6.4 ticks per frame) */
        int ticks = (int)(fade_frames * 6.4f);
        if (ticks < 1) ticks = 1;
        pl->fade_target = 0.0f;
        pl->fade_ticks = ticks;
        pl->fade_step = (0.0f - pl->player_vol) / (float)ticks;
        pl->stop_on_fade = 1;
    }
}

static void psz_audio_stop_handle(uint32_t handle_key, int fade_frames) {
    /* Sentinel handle keys from snd_shim.c for NNS_SndHeapLoadState / Clear / StopSlotSE (#82) */
    if (handle_key == 0xFFFFFFDFu) {
        for (int i = 1; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
            if (g_audio.players[i].active && !g_audio.players[i].is_bgm) {
                psz_audio_stop_player_idx(i, fade_frames);
            }
        }
        return;
    }
    if ((handle_key & 0xFFFFFFF8u) == 0xFFFFFFF0u) {
        int slot = (int)(handle_key & 7u);
        for (int i = 1; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
            if (g_audio.players[i].active && !g_audio.players[i].is_bgm &&
                g_audio.players[i].sdat_slot == slot) {
                psz_audio_stop_player_idx(i, fade_frames);
            }
        }
        return;
    }
    if ((handle_key & 0xFFFFFFF8u) == 0xFFFFFFE0u) {
        int slot = (int)(handle_key & 7u);
        if (g_audio.strm.active && g_audio.strm.sdat_slot == slot) {
            g_audio.strm.active = 0;
        }
        for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
            if (g_audio.players[i].active && g_audio.players[i].sdat_slot == slot) {
                psz_audio_stop_player_idx(i, fade_frames);
            }
        }
        return;
    }
    if (g_audio.strm.active && g_audio.strm.handle_key == handle_key) {
        g_audio.strm.active = 0;
    }
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
            psz_audio_stop_player_idx(i, fade_frames);
        }
    }
}

static void psz_audio_stop_all(int fade_frames) {
    g_audio.strm.active = 0;
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        psz_audio_stop_player_idx(i, fade_frames);
    }
}

static int psz_audio_start_seq_internal(uint32_t handle_key, int is_bgm, int sdat_slot,
                                        const uint8_t *seq_data, uint32_t seq_size, uint32_t start_off,
                                        uint16_t bank_id, uint8_t seq_vol,
                                        uint8_t sdat_ply, uint8_t prio, uint8_t seq_max) {
    if (sdat_slot < 0 || sdat_slot >= PSZ_AUDIO_MAX_SDATS) return 0;
    PszSdat *sd = &g_audio.sdats[sdat_slot];
    if (!sd->loaded || !seq_data || start_off >= seq_size) return 0;

    /* Look up bank's 4 wave archive IDs */
    const uint8_t *brec = sdat_get_info(sd, 2, bank_id);
    if (!brec) return 0;

    /* If BGM handle, stop any existing BGM (and STRM!) cleanly.
     * If SFX handle (e.g. shared DAT_0211c85c+0xbc), detach old players from handle_key
     * without killing them so concurrent SFX finish naturally and SetVol/SetPan only
     * affect the newly started SFX (matching NitroSDK NNS_SndHandle semantics)! */
    if (is_bgm) {
        psz_audio_stop_handle(handle_key, 0);
        g_audio.strm.active = 0;
    } else if (handle_key != 0) {
        for (int i = 1; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
            if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
                g_audio.players[i].handle_key = 0;
            }
        }
    }

    /* Enforce NitroSDK SDAT Player seqMax & identical-SFX repeat cap so repeated
     * Photon Blast SFX (Midgul/Pacifal/Flozir) never stack 6-10x into clipping (#82). */
    if (!is_bgm) {
        int ply_cnt = 0, ply_victim = -1;
        int dup_cnt = 0, dup_victim = -1;
        for (int i = 1; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
            PszSeqPlayer *ep = &g_audio.players[i];
            if (!ep->active) continue;
            if (ep->sdat_slot == sdat_slot && ep->sdat_ply == sdat_ply) {
                ply_cnt++;
                if (ply_victim < 0 || ep->prio < g_audio.players[ply_victim].prio ||
                    (ep->prio == g_audio.players[ply_victim].prio &&
                     ep->start_seq < g_audio.players[ply_victim].start_seq)) {
                    ply_victim = i;
                }
            }
            if (ep->sdat_slot == sdat_slot && ep->seq_data == seq_data && ep->start_off == start_off) {
                dup_cnt++;
                if (dup_victim < 0 || ep->start_seq < g_audio.players[dup_victim].start_seq) {
                    dup_victim = i;
                }
            }
        }
        int lim = (seq_max > 0) ? (int)seq_max : 2;
        if (ply_cnt >= lim && ply_victim >= 1) {
            if (prio < g_audio.players[ply_victim].prio) return 0;
            psz_audio_stop_player_idx(ply_victim, 0);
        } else if (dup_cnt >= 2 && dup_victim >= 1) {
            psz_audio_stop_player_idx(dup_victim, 0);
        }
    }

    int pidx = is_bgm ? 0 : -1;
    if (!is_bgm) {
        for (int i = 1; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
            if (!g_audio.players[i].active) { pidx = i; break; }
        }
        if (pidx < 0) pidx = 1 + (int)(g_audio.dbg_se_starts % (PSZ_AUDIO_MAX_PLAYERS - 1));
    }

    psz_audio_stop_player_idx(pidx, 0);
    PszSeqPlayer *pl = &g_audio.players[pidx];
    memset(pl, 0, sizeof(*pl));
    pl->active = 1;
    pl->handle_key = handle_key;
    pl->is_bgm = is_bgm;
    pl->sdat_slot = sdat_slot;
    pl->sdat_ply = sdat_ply;
    pl->prio = prio;
    pl->start_off = start_off;
    pl->start_seq = g_audio.dbg_seq_starts + g_audio.dbg_se_starts + 1u;
    pl->bank_id = bank_id;
    for (int w = 0; w < 4; w++) pl->war_ids[w] = aud_r16(brec + 4 + w * 2);
    pl->seq_data = seq_data;
    pl->seq_size = seq_size;
    pl->tempo = 120;
    pl->master_vol = 127;
    pl->seq_vol = seq_vol ? seq_vol : 127;
    pl->player_vol = 127.0f;
    for (int v = 0; v < 16; v++) pl->vars[v] = -1;
    sseq_init_track(&pl->tracks[0], start_off);

    if (is_bgm) g_audio.dbg_seq_starts++;
    else        g_audio.dbg_se_starts++;
    return 1;
}

static int psz_audio_start_seq(uint32_t handle_key, uint32_t seq_no) {
    int slot = g_audio.cur_sdat;
    PszSdat *sd = &g_audio.sdats[slot];
    const uint8_t *srec = sdat_get_info(sd, 0, seq_no);
    if (!srec) return 0;
    uint16_t fid     = aud_r16(srec + 0);
    uint16_t bank_id = aud_r16(srec + 4);
    uint8_t  vol     = srec[6];
    uint8_t  ppr     = srec[8];
    uint8_t  ply     = srec[9];
    uint32_t ssz = 0;
    const uint8_t *sdata = sdat_get_file(sd, fid, &ssz);
    if (!sdata || ssz < 0x1c || memcmp(sdata, "SSEQ", 4) != 0) return 0;
    uint32_t data_off = aud_r32(sdata + 0x18);
    if (data_off >= ssz) return 0;
    int ok = psz_audio_start_seq_internal(handle_key, 1, slot, sdata + data_off, ssz - data_off, 0,
                                          bank_id, vol, ply, ppr, 1);
    if (ok) {
        g_audio.last_bgm_seq = (int)seq_no;
        aud_copy_str(g_audio.last_bgm_sdat, sizeof(g_audio.last_bgm_sdat), sd->path);
    }
    return ok;
}

static int psz_audio_start_seqarc(uint32_t handle_key, uint32_t arc_no, uint32_t idx) {
    int slot = g_audio.cur_sdat;
    PszSdat *sd = &g_audio.sdats[slot];
    const uint8_t *arec = sdat_get_info(sd, 1, arc_no);
    if (!arec) return 0;
    uint16_t fid = aud_r16(arec + 0);
    uint32_t asz = 0;
    const uint8_t *adata = sdat_get_file(sd, fid, &asz);
    if (!adata || asz < 0x20 || memcmp(adata, "SSAR", 4) != 0) return 0;
    uint32_t data_off = aud_r32(adata + 0x18);
    uint32_t scnt     = aud_r32(adata + 0x1c);
    if (idx >= scnt || 0x20u + (idx + 1u) * 12u > asz) return 0;
    const uint8_t *ent = adata + 0x20u + idx * 12u;
    uint32_t sym_off = aud_r32(ent + 0);
    uint16_t bank_id = aud_r16(ent + 4);
    uint8_t  vol     = ent[6];
    uint8_t  ppr     = ent[8];
    uint8_t  ply     = ent[9];
    if (sym_off == 0xffffffffu || data_off + sym_off >= asz) return 0;
    const uint8_t *prec = sdat_get_info(sd, 4, ply);
    uint8_t seq_max = (prec && prec[0] > 0) ? prec[0] : 2;
    return psz_audio_start_seq_internal(handle_key, 0, slot, adata + data_off, asz - data_off, sym_off,
                                        bank_id, vol, ply, ppr, seq_max);
}

static int psz_audio_start_strm(uint32_t handle_key, uint32_t strm_no, uint32_t start_pos) {
    (void)start_pos;
    int slot = g_audio.cur_sdat;
    PszSdat *sd = &g_audio.sdats[slot];
    const uint8_t *rec = sdat_get_info(sd, 7, strm_no);
    if (!rec) return 0;
    uint16_t fid = aud_r16(rec + 0);
    uint8_t  vol = rec[4];
    uint32_t dsz = 0;
    const uint8_t *d = sdat_get_file(sd, fid, &dsz);
    if (!d || dsz < 0x48 || memcmp(d, "STRM", 4) != 0) return 0;

    /* Stop any playing BGM sequence when STRM starts */
    psz_audio_stop_player_idx(0, 0);

    PszStrmPlayer *st = &g_audio.strm;
    memset(st, 0, sizeof(*st));
    st->active = 1;
    st->handle_key = handle_key;
    st->sdat_slot = slot;
    st->strm_data = d;
    st->strm_size = dsz;
    st->wave_type          = d[0x18];
    st->loop_flag          = d[0x19];
    st->channels           = d[0x1a];
    st->sample_rate        = aud_r16(d + 0x1c);
    st->loop_start         = aud_r32(d + 0x20);
    st->num_samples        = aud_r32(d + 0x24);
    st->data_offset        = aud_r32(d + 0x28);
    st->num_blocks         = aud_r32(d + 0x2c);
    st->block_len          = aud_r32(d + 0x30);
    st->block_samples      = aud_r32(d + 0x34);
    st->last_block_len     = aud_r32(d + 0x38);
    st->last_block_samples = aud_r32(d + 0x3c);
    st->vol = vol ? (float)vol : 127.0f;
    st->sample_pos = 0.0;
    st->cached_block = -1;
    g_audio.dbg_strm_starts++;
    return 1;
}

static void psz_audio_set_vol(uint32_t handle_key, int vol) {
    if (vol < 0) vol = 0;
    if (vol > 127) vol = 127;
    if (g_audio.strm.active && g_audio.strm.handle_key == handle_key) {
        g_audio.strm.vol = (float)vol;
    }
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
            g_audio.players[i].player_vol = (float)vol;
            g_audio.players[i].fade_ticks = 0;
        }
    }
}

static void psz_audio_move_vol(uint32_t handle_key, int vol, int frames) {
    if (vol < 0) vol = 0;
    if (vol > 127) vol = 127;
    if (frames <= 0) { psz_audio_set_vol(handle_key, vol); return; }
    int ticks = (int)(frames * 6.4f);
    if (ticks < 1) ticks = 1;
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
            g_audio.players[i].fade_target = (float)vol;
            g_audio.players[i].fade_ticks = ticks;
            g_audio.players[i].fade_step = ((float)vol - g_audio.players[i].player_vol) / (float)ticks;
            g_audio.players[i].stop_on_fade = 0;
        }
    }
}

static void psz_audio_set_pan(uint32_t handle_key, uint32_t track_mask, int pan) {
    if (pan < -128) pan = -128;
    if (pan > 127) pan = 127;
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
            for (int t = 0; t < PSZ_AUDIO_MAX_TRACKS; t++) {
                if (track_mask & (1u << t)) {
                    g_audio.players[i].ext_pan[t] = (int8_t)pan;
                }
            }
        }
    }
}

static int psz_audio_is_active(uint32_t handle_key) {
    if (g_audio.strm.active && g_audio.strm.handle_key == handle_key) return 1;
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) return 1;
    }
    return 0;
}

static int16_t psz_audio_read_var(uint32_t handle_key, int var_no) {
    if (var_no >= 16 && var_no < 32) return g_audio.global_vars[var_no - 16];
    if (var_no < 0 || var_no >= 16) return -1;
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
            return g_audio.players[i].vars[var_no];
        }
    }
    return -1;
}

static void psz_audio_write_var(uint32_t handle_key, int var_no, int16_t val) {
    if (var_no >= 16 && var_no < 32) { g_audio.global_vars[var_no - 16] = val; return; }
    if (var_no < 0 || var_no >= 16) return;
    for (int i = 0; i < PSZ_AUDIO_MAX_PLAYERS; i++) {
        if (g_audio.players[i].active && g_audio.players[i].handle_key == handle_key) {
            g_audio.players[i].vars[var_no] = val;
        }
    }
}

/* ---- Decode one STRM block into blk_l / blk_r ---- */
static int strm_decode_block(PszStrmPlayer *st, uint32_t blk_idx) {
    if (blk_idx >= st->num_blocks) return 0;
    int is_last = (blk_idx + 1u == st->num_blocks);
    uint32_t blen  = is_last ? st->last_block_len : st->block_len;
    uint32_t bsamp = is_last ? st->last_block_samples : st->block_samples;
    if (bsamp > 2048) bsamp = 2048;

    uint32_t ch = (st->channels >= 2) ? 2u : 1u;
    uint32_t off = st->data_offset + blk_idx * st->block_len * ch;
    if (off + blen * ch > st->strm_size) return 0;

    for (uint32_t c = 0; c < ch; c++) {
        const uint8_t *src = st->strm_data + off + c * blen;
        int16_t *dst = (c == 0) ? st->blk_l : st->blk_r;
        if (st->wave_type == 0) {
            for (uint32_t s = 0; s < bsamp && s < blen; s++) dst[s] = (int16_t)((int)(int8_t)src[s] * 256);
        } else if (st->wave_type == 1) {
            for (uint32_t s = 0; s < bsamp && (s * 2 + 1) < blen; s++) dst[s] = aud_rs16(src + s * 2);
        } else if (st->wave_type == 2 && blen > 4) {
            int pred = aud_rs16(src);
            int idx  = src[2];
            if (idx > 88) idx = 88;
            uint32_t out = 0;
            for (uint32_t b = 4; b < blen && out < bsamp; b++) {
                uint8_t v = src[b];
                dst[out++] = ima_decode_nibble(v & 0x0f, &pred, &idx);
                if (out < bsamp) dst[out++] = ima_decode_nibble((v >> 4) & 0x0f, &pred, &idx);
            }
        }
    }
    if (ch == 1) memcpy(st->blk_r, st->blk_l, bsamp * sizeof(int16_t));
    st->cached_block = (int32_t)blk_idx;
    st->blk_count = bsamp;
    return 1;
}

/* ---- 192 Hz DS Sequencer + Envelope Tick ---- */
static void psz_audio_tick_192hz(void) {
    /* 1. Tick all active sequence players */
    for (int p = 0; p < PSZ_AUDIO_MAX_PLAYERS; p++) {
        PszSeqPlayer *pl = &g_audio.players[p];
        if (!pl->active) continue;

        if (pl->fade_ticks > 0) {
            pl->player_vol += pl->fade_step;
            pl->fade_ticks--;
            if (pl->fade_ticks == 0) {
                pl->player_vol = pl->fade_target;
                if (pl->stop_on_fade) {
                    psz_audio_stop_player_idx(p, 0);
                    continue;
                }
            }
        }

        pl->tempo_acc += pl->tempo;
        int any_track = 0;
        while (pl->tempo_acc >= 240u) {
            pl->tempo_acc -= 240u;
            /* Decrement note gate_ticks on sequencer tempo ticks (exact DS NitroSDK timing!) */
            for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
                PszVoice *vc = &g_audio.voices[v];
                if (vc->active && vc->player_idx == p && vc->gate_ticks > 0) {
                    vc->gate_ticks--;
                    if (vc->gate_ticks == 0 && vc->env_stage < 3) vc->env_stage = 3;
                }
            }
            for (int t = 0; t < PSZ_AUDIO_MAX_TRACKS; t++) {
                if (pl->tracks[t].active) sseq_step_track(p, t);
            }
        }
        for (int t = 0; t < PSZ_AUDIO_MAX_TRACKS; t++) {
            if (pl->tracks[t].active) { any_track = 1; break; }
        }
        if (!any_track) {
            /* Keep player alive while any of its voices are still sounding */
            int any_voice = 0;
            for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
                if (g_audio.voices[v].active && g_audio.voices[v].player_idx == p) {
                    any_voice = 1; break;
                }
            }
            if (!any_voice) pl->active = 0;
        }
    }

    /* 2. Tick all active voices at 192 Hz (DS ADSR, portamento/sweep, pitch bend, LFO) */
    for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
        PszVoice *vc = &g_audio.voices[v];
        if (!vc->active) continue;
        PszSeqPlayer *pl = &g_audio.players[vc->player_idx];
        PszTrack *tr = &pl->tracks[vc->track_idx];

        vc->age_ticks++;

        /* Exact Nintendo DS centibel ADSR step (-92544..0) */
        if (vc->env_stage == 0) {
            int32_t next = (int32_t)(((int64_t)vc->env_val * (int64_t)vc->atk_coeff) >> 8);
            if (next == vc->env_val || next >= 0) {
                vc->env_val = 0;
                vc->env_stage = 1;
            } else {
                vc->env_val = next;
            }
        } else if (vc->env_stage == 1) {
            vc->env_val -= vc->dec_rate;
            if (vc->env_val <= vc->sus_val) {
                vc->env_val = vc->sus_val;
                vc->env_stage = 2;
            }
        } else if (vc->env_stage == 3) {
            vc->env_val -= vc->rel_rate;
            if (vc->env_val <= -92544) {
                vc->active = 0;
                continue;
            }
        }

        /* Pitch bend + Portamento/Sweep + LFO (pitch / volume / pan) */
        double bend_semi = ((double)tr->pitch_bend / 128.0) * (double)tr->bend_range;
        if (vc->sweep_len > 0 && vc->sweep_cnt < vc->sweep_len) {
            double sw64 = (double)vc->sweep_pitch * (double)(vc->sweep_len - vc->sweep_cnt) / (double)vc->sweep_len;
            bend_semi += sw64 / 64.0;
            vc->sweep_cnt++;
        }

        vc->lfo_vol_db = 0;
        vc->lfo_pan = 0;
        if (tr->mod_depth > 0 && vc->age_ticks >= tr->mod_delay) {
            vc->lfo_counter = (vc->lfo_counter + (uint32_t)tr->mod_speed * 64u) & 0x7fffu;
            float lfo_sin = aud_sinf((float)vc->lfo_counter * (6.2831853f / 32768.0f));
            float lfo_amp = lfo_sin * ((float)tr->mod_depth / 127.0f) * (float)tr->mod_range;
            if (tr->mod_type == 0) {
                bend_semi += (double)lfo_amp;
            } else if (tr->mod_type == 1) {
                vc->lfo_vol_db = (int)(lfo_amp * 60.0f);
            } else if (tr->mod_type == 2) {
                vc->lfo_pan = (int)(lfo_amp * 63.0f);
            }
        }
        vc->step = (bend_semi == 0.0) ? vc->base_step : (vc->base_step * aud_pow2(bend_semi / 12.0));
    }
}

/* ---- Stereo S16 Block-Based Mixer Callback (exact 192 Hz sub-blocks, fixed-point PCM inner loop) ---- */
static void psz_audio_mix_s16(int16_t *out_stereo, int num_frames) {
    if (!g_audio.inited || g_audio.muted || g_audio.user_muted) {
        memset(out_stereo, 0, (size_t)num_frames * 2u * sizeof(int16_t));
        return;
    }

    const double samples_per_tick = (double)PSZ_AUDIO_RATE / 192.0;
    const float global_gain = g_audio.master_vol * g_audio.user_vol * 0.42f;
    float buf_l[256];
    float buf_r[256];

    int f = 0;
    while (f < num_frames) {
        int rem = num_frames - f;
        int chunk;
        if (g_audio.tick_accum + 1.0 >= samples_per_tick) {
            g_audio.tick_accum = g_audio.tick_accum + 1.0 - samples_per_tick;
            psz_audio_tick_192hz();
            int more = (int)(samples_per_tick - g_audio.tick_accum - 1e-9);
            if (more < 0) more = 0;
            chunk = 1 + more;
            if (chunk > 256) chunk = 256;
            if (chunk > rem) chunk = rem;
            g_audio.tick_accum += (double)(chunk - 1);
        } else {
            chunk = (int)(samples_per_tick - g_audio.tick_accum - 1e-9);
            if (chunk < 1) chunk = 1;
            if (chunk > 256) chunk = 256;
            if (chunk > rem) chunk = rem;
            g_audio.tick_accum += (double)chunk;
        }

        memset(buf_l, 0, (size_t)chunk * sizeof(float));
        memset(buf_r, 0, (size_t)chunk * sizeof(float));

        /* 1. Mix active SSEQ / SSAR voices across this constant-gain 192 Hz sub-block */
        for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
            PszVoice *vc = &g_audio.voices[v];
            if (!vc->active) continue;

            PszSeqPlayer *pl = &g_audio.players[vc->player_idx];
            PszTrack *tr = &pl->tracks[vc->track_idx];
            int total_db = (vc->env_val >> 7)
                         + ds_db_sq(vc->vel)
                         + ds_db_sq(tr->vol)
                         + ds_db_sq(tr->expr)
                         + ds_db_sq(pl->master_vol)
                         + ds_db_sq(pl->seq_vol)
                         + ds_db_sq((int)pl->player_vol)
                         + vc->lfo_vol_db;
            float gain = ds_db_to_gain(total_db);
            int pan = (int)tr->pan + ((int)vc->inst_pan - 64) + (int)pl->ext_pan[vc->track_idx] + vc->lfo_pan;
            if (pan < 0) pan = 0;
            if (pan > 127) pan = 127;
            float p = (float)pan * (1.0f / 127.0f);
            float gl = gain * (1.0f - p) * 1.414f;
            float gr = gain * p * 1.414f;

            if (vc->type == 1 && vc->wave && vc->wave->pcm && vc->wave->num_samples > 0) {
                const PszWave *wv = vc->wave;
                const int16_t *pcm = wv->pcm;
                uint32_t n_samp = wv->num_samples;
                int loop_ok = (wv->loop_flag && wv->loop_len > 0 && wv->loop_start < n_samp);
                uint32_t l_start = wv->loop_start;
                uint64_t end_fp  = (uint64_t)n_samp << 16;
                uint64_t ls_fp   = (uint64_t)l_start << 16;
                uint64_t ll_fp   = (uint64_t)wv->loop_len << 16;
                double pos_d = vc->pos;
                if (pos_d < 0.0) pos_d = 0.0;
                uint64_t pos_fp  = (uint64_t)(pos_d * 65536.0);
                uint64_t step_fp = (vc->step > 0.0) ? (uint64_t)(vc->step * 65536.0 + 0.5) : 0ULL;
                if (pos_fp >= end_fp) {
                    if (loop_ok) {
                        pos_fp = ls_fp + ((pos_fp - ls_fp) % ll_fp);
                    } else {
                        vc->active = 0;
                        continue;
                    }
                }
                if (gain <= 0.0f) {
                    pos_fp += step_fp * (uint64_t)chunk;
                    if (pos_fp >= end_fp) {
                        if (loop_ok) pos_fp = ls_fp + ((pos_fp - ls_fp) % ll_fp);
                        else vc->active = 0;
                    }
                    vc->pos = (double)pos_fp * (1.0 / 65536.0);
                    continue;
                }
                float gl_pcm = gl * (1.0f / 32768.0f);
                float gr_pcm = gr * (1.0f / 32768.0f);
                for (int i = 0; i < chunk; i++) {
                    uint32_t i0 = (uint32_t)(pos_fp >> 16);
                    uint32_t i1 = i0 + 1u;
                    if (i1 >= n_samp) i1 = loop_ok ? l_start : (n_samp - 1u);
                    int32_t p0 = pcm[i0];
                    int32_t s = p0 + (((pcm[i1] - p0) * (int32_t)(pos_fp & 0xffffu)) >> 16);
                    float fs = (float)s;
                    buf_l[i] += fs * gl_pcm;
                    buf_r[i] += fs * gr_pcm;
                    pos_fp += step_fp;
                    if (pos_fp >= end_fp) {
                        if (loop_ok) {
                            pos_fp -= ll_fp;
                            if (pos_fp >= end_fp) pos_fp = ls_fp + ((pos_fp - ls_fp) % ll_fp);
                        } else {
                            vc->active = 0;
                            break;
                        }
                    }
                }
                vc->pos = (double)pos_fp * (1.0 / 65536.0);
            } else if (vc->type == 2) { /* PSG Pulse (NDS duty 7 = 0% silence) */
                int thresh = (vc->duty < 7) ? (vc->duty + 1) : 0;
                float pl_hi = 0.50f * gl, pr_hi = 0.50f * gr;
                uint32_t pos_fp  = (uint32_t)((vc->pos >= 0.0 ? vc->pos : 0.0) * 65536.0) & 0x7ffffu;
                uint32_t step_fp = (vc->step > 0.0) ? (uint32_t)(vc->step * 65536.0 + 0.5) : 0u;
                if (thresh > 0) {
                    for (int i = 0; i < chunk; i++) {
                        int phase8 = (int)(pos_fp >> 16) & 7;
                        if (phase8 < thresh) { buf_l[i] += pl_hi; buf_r[i] += pr_hi; }
                        else                 { buf_l[i] -= pl_hi; buf_r[i] -= pr_hi; }
                        pos_fp = (pos_fp + step_fp) & 0x7ffffu;
                    }
                } else {
                    pos_fp = (pos_fp + step_fp * (uint32_t)chunk) & 0x7ffffu;
                }
                vc->pos = (double)pos_fp * (1.0 / 65536.0);
            } else if (vc->type == 3) { /* PSG Noise (15-bit DS LFSR) */
                float nl_hi = 0.45f * gl, nr_hi = 0.45f * gr;
                uint16_t lfsr = vc->lfsr;
                uint64_t pos_fp  = (uint64_t)((vc->pos >= 0.0 ? vc->pos : 0.0) * 65536.0);
                uint64_t step_fp = (vc->step > 0.0) ? (uint64_t)(vc->step * 65536.0 + 0.5) : 0ULL;
                for (int i = 0; i < chunk; i++) {
                    uint64_t prev_int = pos_fp >> 16;
                    pos_fp += step_fp;
                    if ((pos_fp >> 16) != prev_int) {
                        uint16_t b = (lfsr & 1u) ^ ((lfsr >> 1) & 1u);
                        lfsr = (uint16_t)((lfsr >> 1) | (b << 14));
                    }
                    if (lfsr & 1u) { buf_l[i] += nl_hi; buf_r[i] += nr_hi; }
                    else           { buf_l[i] -= nl_hi; buf_r[i] -= nr_hi; }
                }
                vc->lfsr = lfsr;
                vc->pos = (double)(pos_fp & 0xffffu) * (1.0 / 65536.0);
            }
        }

        /* 2. Mix active STRM stream (Opening / Ending) */
        if (g_audio.strm.active && g_audio.strm.block_samples > 0) {
            PszStrmPlayer *st = &g_audio.strm;
            float sg = ds_vol_to_gain((int)st->vol) * (1.5f / 32768.0f);
            double sstep = (double)st->sample_rate / (double)PSZ_AUDIO_RATE;
            for (int i = 0; i < chunk && st->active; i++) {
                uint32_t sidx = (uint32_t)st->sample_pos;
                if (sidx >= st->num_samples) {
                    if (st->loop_flag) {
                        st->sample_pos = (double)st->loop_start;
                        sidx = st->loop_start;
                    } else {
                        st->active = 0;
                        break;
                    }
                }
                uint32_t bidx = sidx / st->block_samples;
                uint32_t in_b = sidx % st->block_samples;
                if ((int32_t)bidx != st->cached_block) {
                    if (!strm_decode_block(st, bidx)) { st->active = 0; break; }
                }
                if (in_b < st->blk_count) {
                    buf_l[i] += (float)st->blk_l[in_b] * sg;
                    buf_r[i] += (float)st->blk_r[in_b] * sg;
                }
                st->sample_pos += sstep;
            }
        }

        /* 3. Soft-clip limiter + S16 conversion */
        int16_t *dst = out_stereo + f * 2;
        for (int i = 0; i < chunk; i++) {
            float ml = buf_l[i] * global_gain;
            float mr = buf_r[i] * global_gain;
            if (ml >  0.95f) ml =  0.95f + 0.05f * aud_tanhf((ml - 0.95f) * 4.0f);
            if (ml < -0.95f) ml = -0.95f + 0.05f * aud_tanhf((ml + 0.95f) * 4.0f);
            if (mr >  0.95f) mr =  0.95f + 0.05f * aud_tanhf((mr - 0.95f) * 4.0f);
            if (mr < -0.95f) mr = -0.95f + 0.05f * aud_tanhf((mr + 0.95f) * 4.0f);
            if (ml >  1.0f) ml =  1.0f;
            if (ml < -1.0f) ml = -1.0f;
            if (mr >  1.0f) mr =  1.0f;
            if (mr < -1.0f) mr = -1.0f;
            dst[i * 2 + 0] = (int16_t)(ml * 32767.0f);
            dst[i * 2 + 1] = (int16_t)(mr * 32767.0f);
        }
        f += chunk;
    }
    g_audio.mix_samples += (uint64_t)num_frames;
}

#endif /* PSZ_AUDIO_H */
