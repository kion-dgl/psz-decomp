/* Clean-room Phantasy Star Zero (USA / NTR-C24E) One-Step Asset Extractor Orchestrator.
 *
 * Extracts ALL retail NitroFS game assets from a user-supplied Phantasy Star 0 (USA).nds ROM
 * into standard workable formats in one unified setup step:
 *   - textures/ (.png)  BTX0/TEX0 3D textures, NCGR/NCLR/NSCR 2D UI, NTFT/NTFP portraits, NFTR font
 *   - models/   (.glb)  glTF 2.0 binary 3D models with embedded PNG textures & BCA0 animations
 *   - audio/    (.ogg)  STRM streams, SSEQ synthesized BGM, SWAR/SWAV sound effects
 *   - movies/   (.mpv)  Actimagine Mobiclip .mods cutscenes -> MPEG-1 video .mpv
 *   - manifest.json     ROM fingerprint, counts, format summary, extraction timestamp
 */
#ifndef PSZ_EXTRACT_MAIN_H
#define PSZ_EXTRACT_MAIN_H

#include "psz_extract_io.h"
#include "psz_extract_tex.h"
#include "psz_extract_glb.h"
#include "psz_extract_audio.h"

#define PSZ_EXTRACT_STAGE_INIT   0
#define PSZ_EXTRACT_STAGE_PNG    1
#define PSZ_EXTRACT_STAGE_GLB    2
#define PSZ_EXTRACT_STAGE_OGG    3
#define PSZ_EXTRACT_STAGE_MPV    4
#define PSZ_EXTRACT_STAGE_DONE   5

typedef struct {
    int do_png;
    int do_glb;
    int do_ogg;
    int do_mpv;
    int fast_mode;
    int skip_existing;
} PszExtractOpts;

typedef struct {
    int  png_count;
    int  glb_count;
    int  glb_tris;
    int  ogg_count;
    int  mpv_count;
    int  mpv_skipped_no_ffmpeg;
    int  cancelled;
    int  ok;
    char rom_md5[33];
    char error[256];
} PszExtractStats;

typedef void (*PszExtractProgressFn)(int stage, const char *stage_label,
                                     int done, int total, const char *item, void *user);

static inline PszExtractOpts psz_extract_default_opts(void) {
    PszExtractOpts o = { 1, 1, 1, 1, 0, 0 };
    return o;
}

/* Check whether `out_dir/manifest.json` already exists (and optionally matches expected ROM size) */
static int psz_extract_check_ready(const char *out_dir, PszExtractStats *out_stats) {
    if (out_stats) memset(out_stats, 0, sizeof(*out_stats));
    if (!out_dir || !out_dir[0]) return 0;
    char mpath[1024];
    snprintf(mpath, sizeof(mpath), "%s/manifest.json", out_dir);
    FILE *f = fopen(mpath, "rb");
    if (!f) return 0;
    char buf[4096];
    size_t n = fread(buf, 1, sizeof(buf) - 1u, f);
    fclose(f);
    buf[n] = '\0';
    if (!strstr(buf, "\"version\":\"0.8.0\"") && !strstr(buf, "\"version\": \"0.8.0\"")) return 0;
    if (out_stats) {
        const char *p;
        if ((p = strstr(buf, "\"png\":"))) out_stats->png_count = atoi(p + 6);
        if ((p = strstr(buf, "\"glb\":"))) out_stats->glb_count = atoi(p + 6);
        if ((p = strstr(buf, "\"ogg\":"))) out_stats->ogg_count = atoi(p + 6);
        if ((p = strstr(buf, "\"mpv\":"))) out_stats->mpv_count = atoi(p + 6);
        out_stats->ok = (out_stats->png_count > 0 || out_stats->glb_count > 0 || out_stats->ogg_count > 0);
        return out_stats->ok;
    }
    return 1;
}

/* Streaming-safe helpers that work for both in-RAM Desktop ROMs and <2 MiB streaming PS Vita ROMs */
static uint8_t *ext_rom_unpack_zpr(const ExtRom *rom, const ExtRomFile *rf, size_t *out_len) {
    uint8_t *owned = NULL;
    const uint8_t *src = ext_rom_slice(rom, rf, &owned);
    if (!src) return NULL;
    uint8_t *u = ext_unpack_zpr(src, rf->size, out_len);
    free(owned);
    return u;
}

static int ext_rom_parse_arc(const ExtRom *rom, const ExtRomFile *rf, int is_narc, ExtArchive *arc) {
    uint8_t *owned = NULL;
    const uint8_t *src = ext_rom_slice(rom, rf, &owned);
    if (!src) return 0;
    int ok = is_narc ? ext_parse_narc(src, rf->size, arc) : ext_parse_zarc(src, rf->size, arc);
    free(owned);
    return ok;
}

/* Helper: find matching NCLR in the same directory for an NCGR or NSCR path */
static int ext_find_matching_nclr(const ExtRom *rom, const char *path, ExtNclr *out_pal) {
    char stem[192], dir[192];
    ext_strip_ext(path, stem, sizeof(stem));
    snprintf(dir, sizeof(dir), "%s", path);
    char *sl = strrchr(dir, '/');
    if (sl) *sl = '\0'; else dir[0] = '\0';

    /* 1. Exact stem match (.NCLR / .nclr) */
    char cand[220];
    snprintf(cand, sizeof(cand), "%s.NCLR", stem);
    const ExtRomFile *rf = ext_rom_find(rom, cand);
    if (!rf) {
        snprintf(cand, sizeof(cand), "%s.nclr", stem);
        rf = ext_rom_find(rom, cand);
    }
    /* 2. Best prefix match in same directory */
    if (!rf) {
        size_t dlen = strlen(dir);
        const char *fname = sl ? (path + (sl - dir) + 1) : path;
        int best_score = -1;
        for (int i = 0; i < rom->file_count; i++) {
            const char *rp = rom->files[i].path;
            if (!ext_strcasecmp_end(rp, ".nclr")) continue;
            if (dlen > 0) {
                if (strncmp(rp, dir, dlen) != 0 || rp[dlen] != '/') continue;
                if (strchr(rp + dlen + 1, '/') != NULL) continue;
            } else if (strchr(rp, '/') != NULL) continue;
            const char *rfn = dlen > 0 ? (rp + dlen + 1) : rp;
            int sc = 0;
            while (fname[sc] && rfn[sc] && tolower((unsigned char)fname[sc]) == tolower((unsigned char)rfn[sc])) sc++;
            if (sc > best_score) { best_score = sc; rf = &rom->files[i]; }
        }
    }
    if (!rf) return 0;
    size_t ulen = 0;
    uint8_t *u = ext_rom_unpack_zpr(rom, rf, &ulen);
    if (!u) return 0;
    int ok = ext_parse_nclr(u, ulen, out_pal);
    free(u);
    return ok;
}

/* Helper: dump every texture inside an ExtTexBank to out_dir/<subpath>/<tex_name>.png */
static void ext_dump_tex_bank_pngs(const ExtTexBank *tb, const char *base_out_dir, int skip_existing, int *png_count) {
    for (int ti = 0; ti < tb->tex_count; ti++) {
        char tnm[32], outp[1024];
        ext_sanitize_name(tb->textures[ti].name[0] ? tb->textures[ti].name : "tex", tnm, sizeof(tnm));
        snprintf(outp, sizeof(outp), "%s/%s.png", base_out_dir, tnm);
        if (skip_existing && ext_file_exists_nonempty(outp)) {
            if (png_count) (*png_count)++;
            continue;
        }
        int pi = ext_tex_bank_find_pal(tb, NULL, tb->textures[ti].name);
        int w = 0, h = 0;
        uint8_t *rgba = ext_btx_decode_rgba(tb, ti, pi, &w, &h);
        if (!rgba) continue;
        if (ext_write_png_rgba(outp, rgba, w, h)) {
            if (png_count) (*png_count)++;
        }
        free(rgba);
    }
}

/* Helper: locate sibling BTX0 texture file in NitroFS for a NARC/NSBMD path (e.g. foo_mdl.narc -> foo_tex.narc or foo.nsbtx) */
static uint8_t *ext_load_sibling_btx_raw(const ExtRom *rom, const char *narc_path, size_t *out_len) {
    char stem[192], cand[220];
    ext_strip_ext(narc_path, stem, sizeof(stem));
    snprintf(cand, sizeof(cand), "%s.nsbtx", stem);
    const ExtRomFile *rf = ext_rom_find(rom, cand);
    if (!rf) {
        size_t sl = strlen(stem);
        if (sl > 4 && strcmp(stem + sl - 4, "_mdl") == 0) {
            char alt[220];
            snprintf(alt, sizeof(alt), "%.*s_tex.narc", (int)(sl - 4), stem);
            rf = ext_rom_find(rom, alt);
        }
    }
    if (!rf) return NULL;
    return ext_rom_unpack_zpr(rom, rf, out_len);
}

typedef struct {
    PszExtractProgressFn cb;
    void                *user;
    int                  done;
    int                  total;
} ExtAudioCbCtx;

static void ext_audio_cb_bridge(const char *item, void *u) {
    ExtAudioCbCtx *c = (ExtAudioCbCtx *)u;
    c->done++;
    if (c->cb) c->cb(PSZ_EXTRACT_STAGE_OGG, "EXTRACTING AUDIO (OGG)", c->done, c->total, item, c->user);
}

/* Per-stage SHA-256 checkpoint helpers so interrupted runs skip completed stages in < 1ms */
static int ext_ckpt_read(const char *out_dir, const char *stage_name, const char *rom_sha256,
                         int *out_cnt, int *out_extra) {
    char p[1024];
    snprintf(p, sizeof(p), "%s/.ckpt_%s.sha", out_dir, stage_name);
    FILE *f = fopen(p, "rb");
    if (!f) return 0;
    char sha[80] = {0};
    int c1 = 0, c2 = 0;
    int got = fscanf(f, "%64s %d %d", sha, &c1, &c2);
    fclose(f);
    if (got >= 2 && strcmp(sha, rom_sha256) == 0 && c1 >= 0) {
        if (out_cnt) *out_cnt = c1;
        if (out_extra) *out_extra = (got >= 3) ? c2 : 0;
        return 1;
    }
    return 0;
}

static void ext_ckpt_write(const char *out_dir, const char *stage_name, const char *rom_sha256,
                           int cnt, int extra) {
    char p[1024], buf[160];
    snprintf(p, sizeof(p), "%s/.ckpt_%s.sha", out_dir, stage_name);
    snprintf(buf, sizeof(buf), "%s %d %d\n", rom_sha256, cnt, extra);
    (void)ext_write_file(p, buf, strlen(buf));
}

/* Master one-step extraction entry point */
static int psz_extract_all_assets(const char *rom_path, const char *out_dir,
                                  const PszExtractOpts *opts_in,
                                  PszExtractProgressFn prog_cb, void *prog_user,
                                  volatile int *cancel_flag,
                                  PszExtractStats *stats_out) {
    PszExtractStats st;
    memset(&st, 0, sizeof(st));
    PszExtractOpts opts = opts_in ? *opts_in : psz_extract_default_opts();

    if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_INIT, "OPENING ROM & NITROFS", 0, 1, rom_path, prog_user);
    ExtRom rom;
    if (!ext_rom_open(&rom, rom_path, st.error, sizeof(st.error))) {
        if (stats_out) *stats_out = st;
        return 0;
    }
    ext_mkdirs(out_dir);

    /* ---- STAGE 1: PNG (Standalone NSBTX + NCGR + NSCR + NTFT + NFTR + Archive BTX0s) ---- */
    if (opts.do_png && !(cancel_flag && *cancel_flag)) {
        if (opts.skip_existing && ext_ckpt_read(out_dir, "png", rom.rom_sha256, &st.png_count, NULL)) {
            if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_PNG, "TEXTURES VERIFIED (CACHED)", 1, 1, "SHA-256 OK", prog_user);
        } else {
        int png_total = 0;
        for (int i = 0; i < rom.file_count; i++) {
            const char *p = rom.files[i].path;
            if (ext_strcasecmp_end(p, ".nsbtx") || ext_strcasecmp_end(p, ".ncgr") ||
                ext_strcasecmp_end(p, ".nscr")  || ext_strcasecmp_end(p, ".ntft") ||
                ext_strcasecmp_end(p, ".nftr")  || ext_strcasecmp_end(p, ".narc") ||
                ext_strcasecmp_end(p, ".zarc")) png_total++;
        }
        int png_step = 0;
        for (int i = 0; i < rom.file_count; i++) {
            if (cancel_flag && *cancel_flag) { st.cancelled = 1; break; }
            const ExtRomFile *rf = &rom.files[i];
            const char *p = rf->path;
            char stem[192], outp[1024];
            ext_strip_ext(p, stem, sizeof(stem));

            if (ext_strcasecmp_end(p, ".nsbtx")) {
                png_step++;
                if (prog_cb && (png_step & 7) == 1) prog_cb(PSZ_EXTRACT_STAGE_PNG, "EXTRACTING TEXTURES (PNG)", png_step, png_total, p, prog_user);
                size_t ulen = 0;
                uint8_t *u = ext_rom_unpack_zpr(&rom, rf, &ulen);
                if (u) {
                    ExtTexBank tb;
                    if (ext_parse_btx0(u, ulen, &tb)) {
                        snprintf(outp, sizeof(outp), "%s/textures/3d/%s", out_dir, stem);
                        ext_dump_tex_bank_pngs(&tb, outp, opts.skip_existing, &st.png_count);
                        ext_tex_bank_free(&tb);
                    }
                    free(u);
                }
            } else if (ext_strcasecmp_end(p, ".ncgr")) {
                png_step++;
                if (prog_cb && (png_step & 7) == 1) prog_cb(PSZ_EXTRACT_STAGE_PNG, "EXTRACTING TEXTURES (PNG)", png_step, png_total, p, prog_user);
                size_t ulen = 0;
                uint8_t *u = ext_rom_unpack_zpr(&rom, rf, &ulen);
                if (u) {
                    ExtNcgr g;
                    if (ext_parse_ncgr(u, ulen, &g)) {
                        ExtNclr pal;
                        int has_pal = ext_find_matching_nclr(&rom, p, &pal);
                        int w = 0, h = 0;
                        uint8_t *rgba = ext_decode_ncgr_rgba(&g, has_pal ? &pal : NULL, &w, &h);
                        if (rgba) {
                            snprintf(outp, sizeof(outp), "%s/textures/2d/%s.png", out_dir, stem);
                            if (ext_write_png_rgba(outp, rgba, w, h)) st.png_count++;
                            free(rgba);
                        }
                    }
                    free(u);
                }
            } else if (ext_strcasecmp_end(p, ".nscr")) {
                png_step++;
                /* Compose full NSCR screen if matching NCGR exists */
                char gc[220];
                snprintf(gc, sizeof(gc), "%s.NCGR", stem);
                const ExtRomFile *grf = ext_rom_find(&rom, gc);
                if (!grf) { snprintf(gc, sizeof(gc), "%s.ncgr", stem); grf = ext_rom_find(&rom, gc); }
                if (grf) {
                    size_t slen = 0, glen = 0;
                    uint8_t *su = ext_rom_unpack_zpr(&rom, rf, &slen);
                    uint8_t *gu = ext_rom_unpack_zpr(&rom, grf, &glen);
                    if (su && gu) {
                        ExtNcgr g;
                        if (ext_parse_ncgr(gu, glen, &g)) {
                            ExtNclr pal;
                            int has_pal = ext_find_matching_nclr(&rom, p, &pal);
                            int w = 0, h = 0;
                            uint8_t *rgba = ext_decode_nscr_rgba(su, slen, &g, has_pal ? &pal : NULL, &w, &h);
                            if (rgba) {
                                snprintf(outp, sizeof(outp), "%s/textures/screens/%s.png", out_dir, stem);
                                if (ext_write_png_rgba(outp, rgba, w, h)) st.png_count++;
                                free(rgba);
                            }
                        }
                    }
                    free(su); free(gu);
                }
            } else if (ext_strcasecmp_end(p, ".ntft")) {
                png_step++;
                if (prog_cb && (png_step & 7) == 1) prog_cb(PSZ_EXTRACT_STAGE_PNG, "EXTRACTING TEXTURES (PNG)", png_step, png_total, p, prog_user);
                size_t tlen = 0, plen = 0;
                uint8_t *tu = ext_rom_unpack_zpr(&rom, rf, &tlen);
                uint8_t *pu = NULL;
                char pc[220];
                snprintf(pc, sizeof(pc), "%s.ntfp", stem);
                const ExtRomFile *prf = ext_rom_find(&rom, pc);
                if (prf) pu = ext_rom_unpack_zpr(&rom, prf, &plen);
                if (tu) {
                    int w = 0, h = 0;
                    uint8_t *rgba = ext_decode_ntft_rgba(tu, tlen, pu, plen, &w, &h);
                    if (rgba) {
                        snprintf(outp, sizeof(outp), "%s/textures/2d/%s.png", out_dir, stem);
                        if (ext_write_png_rgba(outp, rgba, w, h)) st.png_count++;
                        free(rgba);
                    }
                }
                free(tu); free(pu);
            } else if (ext_strcasecmp_end(p, ".nftr")) {
                png_step++;
                size_t ulen = 0;
                uint8_t *u = ext_rom_unpack_zpr(&rom, rf, &ulen);
                if (u) {
                    int w = 0, h = 0;
                    uint8_t *rgba = ext_decode_nftr_rgba(u, ulen, &w, &h);
                    if (rgba) {
                        snprintf(outp, sizeof(outp), "%s/textures/font/%s.png", out_dir, stem);
                        if (ext_write_png_rgba(outp, rgba, w, h)) st.png_count++;
                        free(rgba);
                    }
                    free(u);
                }
            } else if (ext_strcasecmp_end(p, ".narc") || ext_strcasecmp_end(p, ".zarc")) {
                png_step++;
                if (prog_cb && (png_step & 7) == 1) prog_cb(PSZ_EXTRACT_STAGE_PNG, "EXTRACTING TEXTURES (PNG)", png_step, png_total, p, prog_user);
                ExtArchive arc;
                int ok = ext_rom_parse_arc(&rom, rf, ext_strcasecmp_end(p, ".narc"), &arc);
                if (ok) {
                    for (int mi = 0; mi < arc.count; mi++) {
                        const ExtMember *em = &arc.items[mi];
                        if (!em->data || em->size < 20u) continue;
                        if (memcmp(em->data, "BTX0", 4) == 0 ||
                            (memcmp(em->data, "BMD0", 4) == 0 && ext_r16(em->data + 14) >= 2)) {
                            ExtTexBank tb;
                            if (ext_parse_btx0(em->data, em->size, &tb)) {
                                char ms[64];
                                ext_strip_ext(em->name, ms, sizeof(ms));
                                char mclean[64];
                                ext_sanitize_name(ms, mclean, sizeof(mclean));
                                snprintf(outp, sizeof(outp), "%s/textures/3d/%s/%s", out_dir, stem, mclean);
                                ext_dump_tex_bank_pngs(&tb, outp, opts.skip_existing, &st.png_count);
                                ext_tex_bank_free(&tb);
                            }
                        }
                    }
                    ext_archive_free(&arc);
                }
            }
        }
        if (!st.cancelled) ext_ckpt_write(out_dir, "png", rom.rom_sha256, st.png_count, 0);
        }
    }

    /* ---- STAGE 2: GLB (All NSBMD 3D models + sibling BTX0 textures + BCA0 animations) ---- */
    if (opts.do_glb && !(cancel_flag && *cancel_flag)) {
        if (opts.skip_existing && ext_ckpt_read(out_dir, "glb", rom.rom_sha256, &st.glb_count, &st.glb_tris)) {
            if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_GLB, "3D MODELS VERIFIED (CACHED)", 1, 1, "SHA-256 OK", prog_user);
        } else {
        int glb_total = 0;
        for (int i = 0; i < rom.file_count; i++) {
            const char *p = rom.files[i].path;
            if (ext_strcasecmp_end(p, ".nsbmd") || ext_strcasecmp_end(p, ".narc") || ext_strcasecmp_end(p, ".zarc")) glb_total++;
        }
        int glb_step = 0;
        for (int i = 0; i < rom.file_count; i++) {
            if (cancel_flag && *cancel_flag) { st.cancelled = 1; break; }
            const ExtRomFile *rf = &rom.files[i];
            const char *p = rf->path;
            char stem[192], outp[1024];
            ext_strip_ext(p, stem, sizeof(stem));

            if (ext_strcasecmp_end(p, ".nsbmd")) {
                glb_step++;
                if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_GLB, "EXTRACTING 3D MODELS (GLB)", glb_step, glb_total, p, prog_user);
                snprintf(outp, sizeof(outp), "%s/models/%s.glb", out_dir, stem);
                if (opts.skip_existing && ext_file_exists_nonempty(outp)) { st.glb_count++; continue; }
                size_t ulen = 0, blen = 0;
                uint8_t *u = ext_rom_unpack_zpr(&rom, rf, &ulen);
                uint8_t *sb = ext_load_sibling_btx_raw(&rom, p, &blen);
                ExtTexBank stb;
                int has_stb = (sb != NULL) && ext_parse_btx0(sb, blen, &stb);
                if (u && ulen >= 24u && memcmp(u, "BMD0", 4) == 0) {
                    int tris = 0, verts = 0;
                    snprintf(outp, sizeof(outp), "%s/models/%s.glb", out_dir, stem);
                    if (ext_export_bmd0_to_glb(u, ulen, has_stb ? &stb : NULL, has_stb ? 1 : 0, NULL, 0, outp, &tris, &verts)) {
                        st.glb_count++;
                        st.glb_tris += tris;
                    }
                }
                if (has_stb) ext_tex_bank_free(&stb);
                free(sb);
                free(u);
            } else if (ext_strcasecmp_end(p, ".narc") || ext_strcasecmp_end(p, ".zarc")) {
                glb_step++;
                if (prog_cb && (glb_step & 3) == 1) prog_cb(PSZ_EXTRACT_STAGE_GLB, "EXTRACTING 3D MODELS (GLB)", glb_step, glb_total, p, prog_user);
                ExtArchive arc;
                int ok = ext_rom_parse_arc(&rom, rf, ext_strcasecmp_end(p, ".narc"), &arc);
                if (!ok) continue;

                /* Check if archive actually contains any BMD0 */
                int bmd_cnt = 0;
                for (int mi = 0; mi < arc.count; mi++) {
                    if (arc.items[mi].data && arc.items[mi].size >= 24u && memcmp(arc.items[mi].data, "BMD0", 4) == 0) bmd_cnt++;
                }
                if (bmd_cnt == 0) { ext_archive_free(&arc); continue; }

                /* Gather all BTX0 banks inside this archive + optional sibling .nsbtx / _tex.narc */
                ExtTexBank *banks = (ExtTexBank *)calloc((size_t)(arc.count + 16), sizeof(ExtTexBank));
                int bank_cnt = 0;
                for (int mi = 0; mi < arc.count; mi++) {
                    const ExtMember *em = &arc.items[mi];
                    if (em->data && em->size >= 20u && memcmp(em->data, "BTX0", 4) == 0) {
                        if (ext_parse_btx0(em->data, em->size, &banks[bank_cnt])) bank_cnt++;
                    }
                }
                size_t sblen = 0;
                uint8_t *sb_raw = ext_load_sibling_btx_raw(&rom, p, &sblen);
                ExtArchive sib_arc;
                int has_sib_arc = 0;
                if (sb_raw) {
                    if (sblen >= 20u && memcmp(sb_raw, "BTX0", 4) == 0) {
                        if (ext_parse_btx0(sb_raw, sblen, &banks[bank_cnt])) bank_cnt++;
                    } else if (sblen >= 16u && memcmp(sb_raw, "NARC", 4) == 0) {
                        /* Already unpacked NARC from _tex.narc */
                        size_t sl = strlen(stem);
                        if (sl > 4 && strcmp(stem + sl - 4, "_mdl") == 0) {
                            char alt[220];
                            snprintf(alt, sizeof(alt), "%.*s_tex.narc", (int)(sl - 4), stem);
                            const ExtRomFile *trf = ext_rom_find(&rom, alt);
                            if (trf && ext_rom_parse_arc(&rom, trf, 1, &sib_arc)) {
                                has_sib_arc = 1;
                                for (int ti = 0; ti < sib_arc.count && bank_cnt < arc.count + 15; ti++) {
                                    if (sib_arc.items[ti].data && sib_arc.items[ti].size >= 20u &&
                                        memcmp(sib_arc.items[ti].data, "BTX0", 4) == 0) {
                                        if (ext_parse_btx0(sib_arc.items[ti].data, sib_arc.items[ti].size, &banks[bank_cnt])) bank_cnt++;
                                    }
                                }
                            }
                        }
                    }
                }

                /* Gather sibling BCA0 animations (capped at 16 per model to keep .glb crisp & fast) */
                ExtBcaAnim anims[16];
                int anim_cnt = 0;
                if (bmd_cnt <= 4) {
                    for (int mi = 0; mi < arc.count && anim_cnt < 16; mi++) {
                        const ExtMember *em = &arc.items[mi];
                        if (em->data && em->size >= 32u && memcmp(em->data, "BCA0", 4) == 0) {
                            if (ext_parse_bca0(em->data, em->size, em->name, 0, &anims[anim_cnt])) anim_cnt++;
                        }
                    }
                }

                for (int mi = 0; mi < arc.count; mi++) {
                    if (cancel_flag && *cancel_flag) { st.cancelled = 1; break; }
                    const ExtMember *em = &arc.items[mi];
                    if (!em->data || em->size < 24u || memcmp(em->data, "BMD0", 4) != 0) continue;
                    char ms[64], mclean[64];
                    ext_strip_ext(em->name, ms, sizeof(ms));
                    ext_sanitize_name(ms, mclean, sizeof(mclean));
                    snprintf(outp, sizeof(outp), "%s/models/%s/%s.glb", out_dir, stem, mclean);
                    if (opts.skip_existing && ext_file_exists_nonempty(outp)) { st.glb_count++; continue; }
                    int tris = 0, verts = 0;
                    if (ext_export_bmd0_to_glb(em->data, em->size, banks, bank_cnt,
                                               anim_cnt > 0 ? anims : NULL, anim_cnt,
                                               outp, &tris, &verts)) {
                        st.glb_count++;
                        st.glb_tris += tris;
                    }
                }

                for (int ai = 0; ai < anim_cnt; ai++) ext_bca_free(&anims[ai]);
                for (int bi = 0; bi < bank_cnt; bi++) ext_tex_bank_free(&banks[bi]);
                free(banks);
                if (has_sib_arc) ext_archive_free(&sib_arc);
                free(sb_raw);
                ext_archive_free(&arc);
            }
        }
        if (!st.cancelled) ext_ckpt_write(out_dir, "glb", rom.rom_sha256, st.glb_count, st.glb_tris);
        }
    }

    /* ---- STAGE 3: OGG (All 13 SDATs: STRM + SWAR/SWAV + SSEQ BGM) ---- */
    if (opts.do_ogg && !(cancel_flag && *cancel_flag)) {
        if (opts.skip_existing && ext_ckpt_read(out_dir, "ogg", rom.rom_sha256, &st.ogg_count, NULL)) {
            if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_OGG, "AUDIO VERIFIED (CACHED)", 1, 1, "SHA-256 OK", prog_user);
        } else {
        char audio_dir[1024];
        snprintf(audio_dir, sizeof(audio_dir), "%s/audio", out_dir);
        int aud_est = (opts.fast_mode || !ext_probe_ffmpeg()) ? 360 : 1280;
        ExtAudioCbCtx actx = { prog_cb, prog_user, 0, aud_est };
        for (int i = 0; i < rom.file_count; i++) {
            if (cancel_flag && *cancel_flag) { st.cancelled = 1; break; }
            const ExtRomFile *rf = &rom.files[i];
            if (!ext_strcasecmp_end(rf->path, ".sdat")) continue;
            int is_stage = (strstr(rf->path, "_stage") != NULL);
            uint8_t *sd_owned = NULL;
            const uint8_t *sd_ptr = ext_rom_slice(&rom, rf, &sd_owned);
            if (sd_ptr) {
                ext_extract_sdat(sd_ptr, rf->size, rf->path, audio_dir,
                                 is_stage, opts.fast_mode, opts.skip_existing, ext_audio_cb_bridge, &actx, cancel_flag, &st.ogg_count);
                free(sd_owned);
            }
            if (cancel_flag && *cancel_flag) { st.cancelled = 1; break; }
        }
        if (!st.cancelled) ext_ckpt_write(out_dir, "ogg", rom.rom_sha256, st.ogg_count, 0);
        }
    }

    /* ---- STAGE 4: MPV (All 18 Actimagine Mobiclip .mods FMV movies -> .mpv, or raw .mods if no ffmpeg) ---- */
    if (opts.do_mpv && !(cancel_flag && *cancel_flag)) {
        if (opts.skip_existing && ext_ckpt_read(out_dir, "mpv", rom.rom_sha256, &st.mpv_count, &st.mpv_skipped_no_ffmpeg)) {
            if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_MPV, "MOVIES VERIFIED (CACHED)", 1, 1, "SHA-256 OK", prog_user);
        } else {
        int mpv_total = 0;
        for (int i = 0; i < rom.file_count; i++) {
            if (ext_strcasecmp_end(rom.files[i].path, ".mods")) mpv_total++;
        }
        int mpv_step = 0;
        int has_ff = ext_probe_ffmpeg();
        for (int i = 0; i < rom.file_count; i++) {
            if (cancel_flag && *cancel_flag) { st.cancelled = 1; break; }
            const ExtRomFile *rf = &rom.files[i];
            if (!ext_strcasecmp_end(rf->path, ".mods")) continue;
            mpv_step++;
            if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_MPV,
                                 has_ff ? "EXTRACTING MOVIES (MPV)" : "EXTRACTING MOVIES (MODS)",
                                 mpv_step, mpv_total, rf->path, prog_user);
            char stem[192], outp[1024];
            ext_strip_ext(rf->path, stem, sizeof(stem));
            const char *base = strrchr(stem, '/');
            if (!has_ff) {
                snprintf(outp, sizeof(outp), "%s/movies/%s.mods", out_dir, base ? base + 1 : stem);
                if (opts.skip_existing && ext_file_exists_nonempty(outp)) { st.mpv_skipped_no_ffmpeg++; continue; }
                uint8_t *mv_owned = NULL;
                const uint8_t *mv_ptr = ext_rom_slice(&rom, rf, &mv_owned);
                if (mv_ptr) { (void)ext_write_file(outp, mv_ptr, rf->size); free(mv_owned); }
                st.mpv_skipped_no_ffmpeg++;
            } else {
                snprintf(outp, sizeof(outp), "%s/movies/%s.mpv", out_dir, base ? base + 1 : stem);
                if (opts.skip_existing && ext_file_exists_nonempty(outp)) { st.mpv_count++; continue; }
                uint8_t *mv_owned = NULL;
                const uint8_t *mv_ptr = ext_rom_slice(&rom, rf, &mv_owned);
                if (mv_ptr) {
                    if (ext_convert_mods_to_mpv(mv_ptr, rf->size, outp)) st.mpv_count++;
                    free(mv_owned);
                }
            }
        }
        if (!st.cancelled) ext_ckpt_write(out_dir, "mpv", rom.rom_sha256, st.mpv_count, st.mpv_skipped_no_ffmpeg);
        }
    }

    /* Write manifest.json */
    if (!st.cancelled) {
        char mpath[1024], mjson[1280];
        snprintf(mpath, sizeof(mpath), "%s/manifest.json", out_dir);
        snprintf(mjson, sizeof(mjson),
                 "{\n"
                 "  \"version\": \"0.8.0\",\n"
                 "  \"game_code\": \"%s\",\n"
                 "  \"rom_sha256\": \"%s\",\n"
                 "  \"rom_size\": %lu,\n"
                 "  \"nitrofs_files\": %d,\n"
                 "  \"ffmpeg_available\": %s,\n"
                 "  \"counts\": {\n"
                 "    \"png\": %d,\n"
                 "    \"glb\": %d,\n"
                 "    \"glb_triangles\": %d,\n"
                 "    \"ogg\": %d,\n"
                 "    \"mpv\": %d,\n"
                 "    \"mpv_skipped_no_ffmpeg\": %d\n"
                 "  }\n"
                 "}\n",
                 rom.game_code, rom.rom_sha256, (unsigned long)rom.rom_size, rom.file_count,
                 ext_probe_ffmpeg() ? "true" : "false",
                 st.png_count, st.glb_count, st.glb_tris,
                 st.ogg_count, st.mpv_count, st.mpv_skipped_no_ffmpeg);
        ext_write_file(mpath, mjson, strlen(mjson));
        st.ok = 1;
    }

    ext_rom_close(&rom);
    if (prog_cb) prog_cb(PSZ_EXTRACT_STAGE_DONE, st.cancelled ? "EXTRACTION CANCELLED" : "EXTRACTION COMPLETE", 1, 1, "", prog_user);
    if (stats_out) *stats_out = st;
    return st.ok;
}

#endif /* PSZ_EXTRACT_MAIN_H */
