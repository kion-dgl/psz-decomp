/* Clean-room Phantasy Star Zero Asset Extractor — SDAT (STRM / SSEQ / SWAR->SWAV) -> OGG.
 *
 * Reuses port/host_mac/psz_audio.h directly for exact Nintendo DS audio decoding & synthesis:
 *   - STRM streams (Opening / Ending vocal themes) decoded full-length -> .ogg
 *   - SSEQ BGM sequences (31 main BGM + stage BGM tracks) rendered via 192 Hz DS synth -> .ogg
 *   - SWAR / SWAV sound effects & wave samples (1,411 waveforms) -> lossless .ogg
 *   - Reads SDAT SYMB tables for clean human-readable filenames
 */
#ifndef PSZ_EXTRACT_AUDIO_H
#define PSZ_EXTRACT_AUDIO_H

#include "psz_extract_io.h"
#include "../psz_audio.h"

/* Read a symbol name from SDAT SYMB block (table_idx: 0=SEQ, 1=SSAR, 2=BNK, 3=WAR, 7=STRM) */
static void ext_sdat_symb_name(const uint8_t *sd, size_t sd_len, int table_idx, uint32_t entry_idx,
                               char *out, size_t cap, const char *fallback_prefix) {
    snprintf(out, cap, "%s_%03u", fallback_prefix, entry_idx);
    if (!sd || sd_len < 0x30u || memcmp(sd, "SDAT", 4) != 0) return;
    uint32_t symb_off = ext_r32(sd + 0x10);
    uint32_t symb_sz  = ext_r32(sd + 0x14);
    if (!symb_off || symb_sz < 40u || (size_t)symb_off + 40u > sd_len) return;
    uint32_t rec_off = ext_r32(sd + symb_off + 8u + (uint32_t)table_idx * 4u);
    if (!rec_off || (size_t)symb_off + (size_t)rec_off + 4u > sd_len) return;
    uint32_t cnt = ext_r32(sd + symb_off + rec_off);
    if (entry_idx >= cnt) return;
    size_t ent_pos = (size_t)symb_off + (size_t)rec_off + 4u + (size_t)entry_idx * 4u;
    if (ent_pos + 4u > sd_len) return;
    uint32_t str_off = ext_r32(sd + ent_pos);
    if (!str_off || (size_t)symb_off + (size_t)str_off >= sd_len) return;
    const char *s = (const char *)(sd + symb_off + str_off);
    if (s[0] >= 33 && s[0] < 127) {
        ext_sanitize_name(s, out, cap);
    }
}

static uint32_t ext_sdat_info_count(const uint8_t *sd, size_t sd_len, int table_idx) {
    if (!sd || sd_len < 0x30u || memcmp(sd, "SDAT", 4) != 0) return 0;
    uint32_t info_off = ext_r32(sd + 0x18);
    if (!info_off || (size_t)info_off + 40u > sd_len) return 0;
    uint32_t rec_off = ext_r32(sd + info_off + 8u + (uint32_t)table_idx * 4u);
    if (!rec_off || (size_t)info_off + (size_t)rec_off + 4u > sd_len) return 0;
    return ext_r32(sd + info_off + rec_off);
}

typedef void (*ExtAudioProgressFn)(const char *item_name, void *user);

/* Extract all STRM, SSEQ, and SWAV tracks from a single SDAT into `out_audio_dir` */
static void ext_extract_sdat(const uint8_t *sd_data, size_t sd_len, const char *sdat_rel_path,
                             const char *out_audio_dir, int is_stage_bgm, int fast_mode, int skip_existing,
                             ExtAudioProgressFn prog_cb, void *prog_user,
                             volatile int *cancel_flag,
                             int *out_ogg_count) {
    if (!sd_data || sd_len < 0x40u || memcmp(sd_data, "SDAT", 4) != 0) return;

    char sdat_stem[96];
    const char *base = strrchr(sdat_rel_path, '/');
    ext_strip_ext(base ? base + 1 : sdat_rel_path, sdat_stem, sizeof(sdat_stem));

    /* Save/restore global audio engine cleanly (safe even if called while host audio is idle) */
    PszAudioEngine *saved_audio = (PszAudioEngine *)malloc(sizeof(PszAudioEngine));
    if (saved_audio) *saved_audio = g_audio;
    memset(&g_audio, 0, sizeof(g_audio));
    psz_audio_init_state();
    g_audio.muted = 0;
    g_audio.user_muted = 0;
    g_audio.master_vol = 1.0f;
    g_audio.user_vol = 1.0f;

    if (!psz_audio_load_sdat_mem(0, sdat_rel_path, sd_data, (uint32_t)sd_len, 0)) {
        psz_audio_shutdown_state();
        if (saved_audio) { g_audio = *saved_audio; free(saved_audio); }
        return;
    }
    g_audio.cur_sdat = 0;
    PszSdat *sd = &g_audio.sdats[0];

    /* 1. Extract STRM streams (full length, native sample rate & channels!) */
    uint32_t n_strm = ext_sdat_info_count(sd_data, sd_len, 7);
    for (uint32_t i = 0; i < n_strm; i++) {
        if (cancel_flag && *cancel_flag) break;
        char nm[96], outp[1024];
        ext_sdat_symb_name(sd_data, sd_len, 7, i, nm, sizeof(nm), "STRM");
        snprintf(outp, sizeof(outp), "%s/strm/%s.ogg", out_audio_dir, nm);
        if (skip_existing && ext_file_exists_nonempty(outp)) {
            if (prog_cb) prog_cb(nm, prog_user);
            if (out_ogg_count) (*out_ogg_count)++;
            continue;
        }
        if (!psz_audio_start_strm(1u, i, 0u)) continue;
        PszStrmPlayer *st = &g_audio.strm;
        if (!st->active || st->num_samples == 0 || st->block_samples == 0) continue;
        int ch = (st->channels >= 2) ? 2 : 1;
        uint32_t n_samp = st->num_samples;
        int16_t *pcm = (int16_t *)malloc((size_t)n_samp * (size_t)ch * sizeof(int16_t));
        if (pcm) {
            uint32_t written = 0;
            for (uint32_t b = 0; b < st->num_blocks && written < n_samp; b++) {
                if (!strm_decode_block(st, b)) break;
                uint32_t cnt = st->blk_count;
                if (written + cnt > n_samp) cnt = n_samp - written;
                if (ch == 2) {
                    for (uint32_t k = 0; k < cnt; k++) {
                        pcm[(written + k) * 2u + 0u] = st->blk_l[k];
                        pcm[(written + k) * 2u + 1u] = st->blk_r[k];
                    }
                } else {
                    memcpy(pcm + written, st->blk_l, (size_t)cnt * sizeof(int16_t));
                }
                written += cnt;
            }
            if (prog_cb) prog_cb(nm, prog_user);
            if (written > 0 && ext_write_ogg_music_s16(outp, pcm, written, st->sample_rate, ch)) {
                if (out_ogg_count) (*out_ogg_count)++;
            }
            free(pcm);
        }
        st->active = 0;
    }

    /* 2. Extract SWAR -> SWAV waveforms (all sound effects & instrument waves -> fast lossless .ogg) */
    uint32_t n_war = ext_sdat_info_count(sd_data, sd_len, 3);
    for (uint32_t wi = 0; wi < n_war; wi++) {
        if (cancel_flag && *cancel_flag) break;
        const uint8_t *wrec = sdat_get_info(sd, 3, wi);
        if (!wrec) continue;
        uint16_t fid = aud_r16(wrec + 0);
        uint32_t wdsz = 0;
        const uint8_t *wd = sdat_get_file(sd, fid, &wdsz);
        if (!wd || wdsz < 0x3cu || memcmp(wd, "SWAR", 4) != 0) continue;
        uint32_t wcnt = aud_r32(wd + 0x38);
        if (wcnt > PSZ_AUDIO_MAX_WAVES) wcnt = PSZ_AUDIO_MAX_WAVES;
        char wnm[96];
        ext_sdat_symb_name(sd_data, sd_len, 3, wi, wnm, sizeof(wnm), "WAR");
        for (uint32_t si = 0; si < wcnt; si++) {
            char outp[1024], disp[128];
            snprintf(disp, sizeof(disp), "%s_%03u", wnm, si);
            snprintf(outp, sizeof(outp), "%s/sfx/%s/%s_%03u.ogg", out_audio_dir, sdat_stem, wnm, si);
            if (skip_existing && ext_file_exists_nonempty(outp)) {
                if (prog_cb && (si & 7u) == 0u) prog_cb(disp, prog_user);
                if (out_ogg_count) (*out_ogg_count)++;
                continue;
            }
            const PszWave *wv = sdat_get_wave(sd, (uint16_t)wi, (uint16_t)si);
            if (!wv || !wv->pcm || wv->num_samples == 0) continue;
            if (prog_cb && (si & 7u) == 0u) prog_cb(disp, prog_user);
            if (ext_write_ogg_flac_s16(outp, wv->pcm, wv->num_samples, wv->sample_rate, 1)) {
                if (out_ogg_count) (*out_ogg_count)++;
            }
        }
    }

    /* 3. Render SSEQ music sequences via exact DS synth -> .ogg */
    uint32_t n_seq = ext_sdat_info_count(sd_data, sd_len, 0);
    if (n_seq > 0) {
        int have_ffmpeg = ext_probe_ffmpeg() && (g_ext_ffmpeg_has_libvorbis || g_ext_ffmpeg_has_libopus);
        /* Main BGM (31 tracks): render full 40s (or until natural track end);
         * Stage interactive layers (916 tracks): render 8s each when ffmpeg compact codec is available
         * (or first 12 per stage in fast/zero-ffmpeg mode so disk usage stays reasonable). */
        uint32_t max_seq = n_seq;
        int max_sec = is_stage_bgm ? 8 : 40;
        if (fast_mode) {
            max_sec = is_stage_bgm ? 4 : 15;
            if (is_stage_bgm && max_seq > 12u) max_seq = 12u;
        } else if (is_stage_bgm && !have_ffmpeg && max_seq > 16u) {
            max_seq = 16u;
        }

        uint32_t max_frames = (uint32_t)(max_sec * PSZ_AUDIO_RATE);
        int16_t *pcm = (int16_t *)malloc((size_t)max_frames * 2u * sizeof(int16_t));
        ExtOggBatch *batch = (ExtOggBatch *)malloc(sizeof(ExtOggBatch));
        if (pcm && batch) {
            ext_ogg_batch_init(batch, out_audio_dir);
            for (uint32_t si = 0; si < max_seq; si++) {
                if (cancel_flag && *cancel_flag) break;
                char nm[96], outp[1024];
                ext_sdat_symb_name(sd_data, sd_len, 0, si, nm, sizeof(nm), "SEQ");
                if (is_stage_bgm) snprintf(outp, sizeof(outp), "%s/bgm/%s/%s.ogg", out_audio_dir, sdat_stem, nm);
                else              snprintf(outp, sizeof(outp), "%s/bgm/%s.ogg", out_audio_dir, nm);
                if (skip_existing && ext_file_exists_nonempty(outp)) {
                    if (prog_cb) prog_cb(nm, prog_user);
                    if (out_ogg_count) (*out_ogg_count)++;
                    continue;
                }
                psz_audio_stop_all(0);
                memset(g_audio.voices, 0, sizeof(g_audio.voices));
                g_audio.tick_accum = 0.0;
                if (!psz_audio_start_seq(1u, si)) continue;

                uint32_t rendered = 0;
                uint32_t silent_blocks = 0;
                int had_sound = 0;
                const uint32_t blk = 2048u;
                while (rendered < max_frames) {
                    uint32_t todo = max_frames - rendered;
                    if (todo > blk) todo = blk;
                    psz_audio_mix_s16(pcm + rendered * 2u, (int)todo);
                    int peak = 0;
                    for (uint32_t k = 0; k < todo * 2u; k += 8u) {
                        int a = pcm[rendered * 2u + k];
                        if (a < 0) a = -a;
                        if (a > peak) peak = a;
                    }
                    rendered += todo;
                    if (peak > 48) {
                        had_sound = 1;
                        silent_blocks = 0;
                    } else {
                        silent_blocks++;
                        if (!psz_audio_is_active(1u) && silent_blocks >= 8u) break;
                        if (had_sound && silent_blocks >= 44u) break; /* ~2s silence after end */
                        if (!had_sound && rendered >= (uint32_t)(PSZ_AUDIO_RATE * 3)) break;
                    }
                }
                if (!had_sound || rendered < 1024u) continue;

                /* Smooth 1.5s linear fade-out if track was still looping at cap */
                if (rendered >= max_frames) {
                    uint32_t fade_n = (uint32_t)(PSZ_AUDIO_RATE * 3 / 2);
                    if (fade_n > rendered) fade_n = rendered;
                    uint32_t fstart = rendered - fade_n;
                    for (uint32_t k = 0; k < fade_n; k++) {
                        float g = (float)(fade_n - k) / (float)fade_n;
                        pcm[(fstart + k) * 2u + 0u] = (int16_t)((float)pcm[(fstart + k) * 2u + 0u] * g);
                        pcm[(fstart + k) * 2u + 1u] = (int16_t)((float)pcm[(fstart + k) * 2u + 1u] * g);
                    }
                }

                if (prog_cb) prog_cb(nm, prog_user);
                int added = ext_ogg_batch_add(batch, outp, pcm, rendered, PSZ_AUDIO_RATE, 2);
                if (out_ogg_count) (*out_ogg_count) += added;
            }
            int rem = ext_ogg_batch_flush(batch);
            if (out_ogg_count) (*out_ogg_count) += rem;
        }
        free(batch);
        free(pcm);
    }

    psz_audio_shutdown_state();
    if (saved_audio) { g_audio = *saved_audio; free(saved_audio); }
}

#endif /* PSZ_EXTRACT_AUDIO_H */
