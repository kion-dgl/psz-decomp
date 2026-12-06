/* Clean-room Phantasy Star Zero Asset Extractor — NSBMD (BMD0) + NSBTX + NSBCA -> glTF 2.0 (.glb).
 *
 * Full Nintendo DS NNSG3d interpreter & glTF 2.0 Binary exporter:
 *   - Parses BMD0 -> MDL0 (nodes, SBC bytecode, MAT0 materials/UVs, SHP0 GX display lists)
 *   - Resolves textures from embedded TEX0 or external BTX0 banks and embeds PNGs inside .glb
 *   - Evaluates SBC matrix stack (NODEDESC, MTX, NODEMIX weighted skinning, POS_SCALE, MAT, SHP)
 *   - Decodes all DS GX vertex commands (VTX_16, VTX_10, VTX_XY/XZ/YZ, VTX_DIFF, NORMAL, TEXCOORD,
 *     COLOR, BEGIN_VTXS TRIS/QUADS/TRI_STRIP/QUAD_STRIP, MTX_RESTORE, MTX_SCALE)
 *   - Optionally attaches matching BCA0 (JNT0) skeletal animations as glTF 2.0 animation channels
 */
#ifndef PSZ_EXTRACT_GLB_H
#define PSZ_EXTRACT_GLB_H

#include "psz_extract_tex.h"

/* ---- 4x4 Column-Major Matrix & Quaternion Math (glTF convention) ---- */
typedef struct { float m[16]; } ExtMat4;

static inline ExtMat4 ext_mat4_ident(void) {
    ExtMat4 r;
    memset(&r, 0, sizeof(r));
    r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
    return r;
}

static inline ExtMat4 ext_mat4_mul(const ExtMat4 *a, const ExtMat4 *b) {
    ExtMat4 r;
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            r.m[col * 4 + row] =
                a->m[0 * 4 + row] * b->m[col * 4 + 0] +
                a->m[1 * 4 + row] * b->m[col * 4 + 1] +
                a->m[2 * 4 + row] * b->m[col * 4 + 2] +
                a->m[3 * 4 + row] * b->m[col * 4 + 3];
        }
    }
    return r;
}

static inline void ext_mat4_xform_pos(const ExtMat4 *m, const float in[3], float out[3]) {
    float x = in[0], y = in[1], z = in[2];
    out[0] = m->m[0] * x + m->m[4] * y + m->m[8]  * z + m->m[12];
    out[1] = m->m[1] * x + m->m[5] * y + m->m[9]  * z + m->m[13];
    out[2] = m->m[2] * x + m->m[6] * y + m->m[10] * z + m->m[14];
}

static inline void ext_mat4_xform_nrm(const ExtMat4 *m, const float in[3], float out[3]) {
    float x = in[0], y = in[1], z = in[2];
    float ox = m->m[0] * x + m->m[4] * y + m->m[8]  * z;
    float oy = m->m[1] * x + m->m[5] * y + m->m[9]  * z;
    float oz = m->m[2] * x + m->m[6] * y + m->m[10] * z;
    float l = sqrtf(ox * ox + oy * oy + oz * oz);
    if (l > 1e-6f) { out[0] = ox / l; out[1] = oy / l; out[2] = oz / l; }
    else           { out[0] = 0.0f; out[1] = 1.0f; out[2] = 0.0f; }
}

/* Reconstruct DS 3x3 pivot rotation matrix (row-major 9 floats) from (pivot_idx, neg, neg_c, neg_d, a, b) */
static void ext_ds_pivot_rot3(int p, int neg, int neg_c, int neg_d, float a, float b, float r[9]) {
    memset(r, 0, sizeof(float) * 9u);
    if (p < 0 || p >= 9) { r[0] = r[4] = r[8] = 1.0f; return; }
    int pr = p / 3, pc = p % 3;
    r[pr * 3 + pc] = neg ? -1.0f : 1.0f;
    int r0 = (pr == 0) ? 1 : 0, r1 = (pr == 2) ? 1 : 2;
    int c0 = (pc == 0) ? 1 : 0, c1 = (pc == 2) ? 1 : 2;
    r[r0 * 3 + c0] = a;
    r[r0 * 3 + c1] = b;
    r[r1 * 3 + c0] = neg_c ? -b : b;
    r[r1 * 3 + c1] = neg_d ? -a : a;
}

/* Convert 3x3 rotation matrix (row-major, DS row-vector convention -> transposed for column-major glTF) to unit quaternion [x,y,z,w] */
static void ext_rot3_to_quat(const float rm[9], float q[4]) {
    /* DS stores row-vector matrices: v_out = v_in * M_row => M_col = transpose(M_row) */
    float m00 = rm[0], m01 = rm[3], m02 = rm[6];
    float m10 = rm[1], m11 = rm[4], m12 = rm[7];
    float m20 = rm[2], m21 = rm[5], m22 = rm[8];
    float tr = m00 + m11 + m22;
    float x, y, z, w;
    if (tr > 0.0f) {
        float s = sqrtf(tr + 1.0f) * 2.0f;
        w = 0.25f * s;
        x = (m21 - m12) / s;
        y = (m02 - m20) / s;
        z = (m10 - m01) / s;
    } else if (m00 > m11 && m00 > m22) {
        float s = sqrtf(fmaxf(1e-8f, 1.0f + m00 - m11 - m22)) * 2.0f;
        w = (m21 - m12) / s;
        x = 0.25f * s;
        y = (m01 + m10) / s;
        z = (m02 + m20) / s;
    } else if (m11 > m22) {
        float s = sqrtf(fmaxf(1e-8f, 1.0f + m11 - m00 - m22)) * 2.0f;
        w = (m02 - m20) / s;
        x = (m01 + m10) / s;
        y = 0.25f * s;
        z = (m12 + m21) / s;
    } else {
        float s = sqrtf(fmaxf(1e-8f, 1.0f + m22 - m00 - m11)) * 2.0f;
        w = (m10 - m01) / s;
        x = (m02 + m20) / s;
        y = (m12 + m21) / s;
        z = 0.25f * s;
    }
    float l = sqrtf(x * x + y * y + z * z + w * w);
    if (l > 1e-6f) { q[0] = x / l; q[1] = y / l; q[2] = z / l; q[3] = w / l; }
    else           { q[0] = 0.0f; q[1] = 0.0f; q[2] = 0.0f; q[3] = 1.0f; }
}

static ExtMat4 ext_trs_to_mat4(const float t[3], const float rm[9], const float s[3]) {
    /* DS row-vector transform: v' = ((v * S) * R_row) + T -> column-major M = T * R_col * S */
    ExtMat4 m = ext_mat4_ident();
    m.m[0] = rm[0] * s[0]; m.m[1] = rm[1] * s[0]; m.m[2]  = rm[2] * s[0];
    m.m[4] = rm[3] * s[1]; m.m[5] = rm[4] * s[1]; m.m[6]  = rm[5] * s[1];
    m.m[8] = rm[6] * s[2]; m.m[9] = rm[7] * s[2]; m.m[10] = rm[8] * s[2];
    m.m[12] = t[0];        m.m[13] = t[1];        m.m[14] = t[2];
    return m;
}

/* ---- Parsed MDL0 Structures ---- */
#define EXT_MAX_NODES 128
#define EXT_MAX_MATS  128
#define EXT_MAX_SHPS  128

typedef struct {
    char    name[17];
    int     parent;
    float   t[3];
    float   r3[9]; /* row-major DS 3x3 */
    float   q[4];  /* glTF unit quat */
    float   s[3];
    ExtMat4 local;
    ExtMat4 world;
} ExtMdlNode;

typedef struct {
    char     name[17];
    char     tex_name[17];
    char     pal_name[17];
    uint32_t poly_attr;
    uint32_t tex_param;
    int      orig_w;
    int      orig_h;
    float    uv_scale[2];
    float    uv_trans[2];
    int      alpha;       /* 0..31 */
    int      double_sided;
    int      wrap_s;      /* glTF wrap: 10497=REPEAT, 33648=MIRRORED, 33071=CLAMP */
    int      wrap_t;
    int      gltf_tex_idx;
    int      has_alpha_tex;
} ExtMdlMat;

typedef struct {
    float    pos[3];
    float    nrm[3];
    float    uv[2];
    uint8_t  col[4];
} ExtGlbVert;

typedef struct {
    int        mat_idx;
    ExtGlbVert *verts;
    uint32_t   vcount;
    uint32_t   vcap;
    uint32_t  *indices;
    uint32_t   icount;
    uint32_t   icap;
} ExtGlbPrim;

static void ext_prim_push_vert(ExtGlbPrim *p, const ExtGlbVert *v) {
    if (p->vcount >= p->vcap) {
        uint32_t nc = p->vcap ? p->vcap * 2u : 256u;
        ExtGlbVert *nv = (ExtGlbVert *)realloc(p->verts, (size_t)nc * sizeof(ExtGlbVert));
        if (!nv) return;
        p->verts = nv; p->vcap = nc;
    }
    p->verts[p->vcount++] = *v;
}
static void ext_prim_push_tri(ExtGlbPrim *p, uint32_t a, uint32_t b, uint32_t c) {
    if (p->icount + 3u > p->icap) {
        uint32_t nc = p->icap ? p->icap * 2u : 512u;
        while (nc < p->icount + 3u) nc *= 2u;
        uint32_t *ni = (uint32_t *)realloc(p->indices, (size_t)nc * sizeof(uint32_t));
        if (!ni) return;
        p->indices = ni; p->icap = nc;
    }
    p->indices[p->icount++] = a;
    p->indices[p->icount++] = b;
    p->indices[p->icount++] = c;
}

static inline int ext_sext10(uint32_t v) {
    v &= 0x3ffu;
    return (v & 0x200u) ? (int)(v | ~0x3ffu) : (int)v;
}

/* Execute one SHP0 GX display list and append triangles into prim `pr` */
static void ext_exec_shp_dl(const uint8_t *dl, size_t dl_sz,
                            const ExtMat4 *mtx_stack, int init_mtx_idx,
                            float pos_scale, const ExtMdlMat *mat, ExtGlbPrim *pr) {
    ExtMat4 cur_mtx = mtx_stack[(init_mtx_idx >= 0 && init_mtx_idx < 32) ? init_mtx_idx : 0];
    float cur_pos[3] = { 0.0f, 0.0f, 0.0f };
    float cur_nrm[3] = { 0.0f, 1.0f, 0.0f };
    float cur_uv[2]  = { 0.0f, 0.0f };
    uint8_t cur_col[4] = { 255, 255, 255, 255 };

    float inv_tw = (mat && mat->orig_w > 0) ? (1.0f / (float)mat->orig_w) : (1.0f / 64.0f);
    float inv_th = (mat && mat->orig_h > 0) ? (1.0f / (float)mat->orig_h) : (1.0f / 64.0f);
    float uvs0 = mat ? mat->uv_scale[0] : 1.0f;
    float uvs1 = mat ? mat->uv_scale[1] : 1.0f;
    float uvt0 = mat ? mat->uv_trans[0] : 0.0f;
    float uvt1 = mat ? mat->uv_trans[1] : 0.0f;

    int prim_type = -1;
    uint32_t ring[4] = { 0, 0, 0, 0 };
    int v_in_prim = 0;

    static const uint8_t k_gx_params[256] = {
        [0x00] = 0, [0x10] = 1, [0x11] = 0, [0x12] = 1, [0x13] = 1, [0x14] = 1,
        [0x15] = 0, [0x16] = 16,[0x17] = 12,[0x18] = 16,[0x19] = 12,[0x1a] = 9,
        [0x1b] = 3, [0x1c] = 3, [0x20] = 1, [0x21] = 1, [0x22] = 1, [0x23] = 2,
        [0x24] = 1, [0x25] = 1, [0x26] = 1, [0x27] = 1, [0x28] = 1, [0x29] = 1,
        [0x2a] = 1, [0x2b] = 1, [0x30] = 1, [0x31] = 1, [0x32] = 1, [0x33] = 1,
        [0x34] = 32,[0x40] = 1, [0x41] = 0, [0x50] = 1, [0x60] = 1, [0x70] = 3,
        [0x71] = 2, [0x72] = 1
    };

    size_t pos = 0;
    while (pos + 4u <= dl_sz) {
        uint8_t cmds[4] = { dl[pos], dl[pos + 1], dl[pos + 2], dl[pos + 3] };
        pos += 4u;
        for (int ci = 0; ci < 4; ci++) {
            uint8_t op = cmds[ci];
            if (op == 0) continue;
            uint32_t np = k_gx_params[op];
            if (pos + np * 4u > dl_sz) return;
            uint32_t p0 = np > 0 ? ext_r32(dl + pos) : 0u;
            uint32_t p1 = np > 1 ? ext_r32(dl + pos + 4u) : 0u;
            uint32_t p2 = np > 2 ? ext_r32(dl + pos + 8u) : 0u;
            pos += np * 4u;

            int emit_vtx = 0;
            switch (op) {
            case 0x14: /* MTX_RESTORE */
                cur_mtx = mtx_stack[p0 & 31u];
                break;
            case 0x1b: /* MTX_SCALE */ {
                ExtMat4 sc = ext_mat4_ident();
                sc.m[0]  = (float)(int32_t)p0 / 4096.0f;
                sc.m[5]  = (float)(int32_t)p1 / 4096.0f;
                sc.m[10] = (float)(int32_t)p2 / 4096.0f;
                cur_mtx = ext_mat4_mul(&cur_mtx, &sc);
                break;
            }
            case 0x20: /* COLOR */
                ext_rgb555_to_rgba((uint16_t)(p0 & 0x7fffu), 255u, cur_col);
                break;
            case 0x21: /* NORMAL */
                cur_nrm[0] = (float)ext_sext10(p0) / 512.0f;
                cur_nrm[1] = (float)ext_sext10(p0 >> 10) / 512.0f;
                cur_nrm[2] = (float)ext_sext10(p0 >> 20) / 512.0f;
                break;
            case 0x22: /* TEXCOORD */ {
                float s = (float)(int16_t)(p0 & 0xffffu) / 16.0f;
                float t = (float)(int16_t)(p0 >> 16) / 16.0f;
                cur_uv[0] = s * inv_tw * uvs0 + uvt0;
                cur_uv[1] = t * inv_th * uvs1 + uvt1;
                break;
            }
            case 0x23: /* VTX_16 */
                cur_pos[0] = (float)(int16_t)(p0 & 0xffffu) / 4096.0f;
                cur_pos[1] = (float)(int16_t)(p0 >> 16) / 4096.0f;
                cur_pos[2] = (float)(int16_t)(p1 & 0xffffu) / 4096.0f;
                emit_vtx = 1;
                break;
            case 0x24: /* VTX_10 */
                cur_pos[0] = (float)ext_sext10(p0) / 64.0f;
                cur_pos[1] = (float)ext_sext10(p0 >> 10) / 64.0f;
                cur_pos[2] = (float)ext_sext10(p0 >> 20) / 64.0f;
                emit_vtx = 1;
                break;
            case 0x25: /* VTX_XY */
                cur_pos[0] = (float)(int16_t)(p0 & 0xffffu) / 4096.0f;
                cur_pos[1] = (float)(int16_t)(p0 >> 16) / 4096.0f;
                emit_vtx = 1;
                break;
            case 0x26: /* VTX_XZ */
                cur_pos[0] = (float)(int16_t)(p0 & 0xffffu) / 4096.0f;
                cur_pos[2] = (float)(int16_t)(p0 >> 16) / 4096.0f;
                emit_vtx = 1;
                break;
            case 0x27: /* VTX_YZ */
                cur_pos[1] = (float)(int16_t)(p0 & 0xffffu) / 4096.0f;
                cur_pos[2] = (float)(int16_t)(p0 >> 16) / 4096.0f;
                emit_vtx = 1;
                break;
            case 0x28: /* VTX_DIFF */
                cur_pos[0] += (float)ext_sext10(p0) / 4096.0f;
                cur_pos[1] += (float)ext_sext10(p0 >> 10) / 4096.0f;
                cur_pos[2] += (float)ext_sext10(p0 >> 20) / 4096.0f;
                emit_vtx = 1;
                break;
            case 0x40: /* BEGIN_VTXS */
                prim_type = (int)(p0 & 3u);
                v_in_prim = 0;
                break;
            case 0x41: /* END_VTXS */
                prim_type = -1;
                v_in_prim = 0;
                break;
            default:
                break;
            }

            if (emit_vtx && prim_type >= 0) {
                float scaled[3] = { cur_pos[0] * pos_scale, cur_pos[1] * pos_scale, cur_pos[2] * pos_scale };
                ExtGlbVert gv;
                ext_mat4_xform_pos(&cur_mtx, scaled, gv.pos);
                ext_mat4_xform_nrm(&cur_mtx, cur_nrm, gv.nrm);
                gv.uv[0] = cur_uv[0];
                gv.uv[1] = cur_uv[1];
                memcpy(gv.col, cur_col, 4);

                uint32_t vidx = pr->vcount;
                ext_prim_push_vert(pr, &gv);

                if (prim_type == 0) { /* TRIANGLES */
                    ring[v_in_prim++] = vidx;
                    if (v_in_prim == 3) {
                        ext_prim_push_tri(pr, ring[0], ring[1], ring[2]);
                        v_in_prim = 0;
                    }
                } else if (prim_type == 1) { /* QUADS */
                    ring[v_in_prim++] = vidx;
                    if (v_in_prim == 4) {
                        ext_prim_push_tri(pr, ring[0], ring[1], ring[2]);
                        ext_prim_push_tri(pr, ring[0], ring[2], ring[3]);
                        v_in_prim = 0;
                    }
                } else if (prim_type == 2) { /* TRI_STRIP */
                    if (v_in_prim < 2) {
                        ring[v_in_prim++] = vidx;
                    } else {
                        if ((v_in_prim & 1) == 0) ext_prim_push_tri(pr, ring[0], ring[1], vidx);
                        else                      ext_prim_push_tri(pr, ring[1], ring[0], vidx);
                        ring[0] = ring[1];
                        ring[1] = vidx;
                        v_in_prim++;
                    }
                } else if (prim_type == 3) { /* QUAD_STRIP */
                    if (v_in_prim < 2) {
                        ring[v_in_prim++] = vidx;
                    } else {
                        ring[v_in_prim & 3] = vidx;
                        v_in_prim++;
                        if ((v_in_prim & 1) == 0 && v_in_prim >= 4) {
                            uint32_t a = ring[(v_in_prim - 4) & 3];
                            uint32_t b = ring[(v_in_prim - 3) & 3];
                            uint32_t c = ring[(v_in_prim - 2) & 3];
                            uint32_t d = ring[(v_in_prim - 1) & 3];
                            ext_prim_push_tri(pr, a, b, d);
                            ext_prim_push_tri(pr, a, d, c);
                        }
                    }
                }
            }
        }
    }
}

/* ---- Optional BCA0 (JNT0) Skeletal Animation Reader ---- */
typedef struct {
    char   name[32];
    int    num_frames;
    int    num_nodes;
    /* Per-node TRS arrays [node * num_frames * 3 or 4] */
    float *trans; /* [node * num_frames * 3], NULL if none */
    float *rot;   /* [node * num_frames * 4] */
    float *scale; /* [node * num_frames * 3] */
    uint8_t *has_t;
    uint8_t *has_r;
    uint8_t *has_s;
} ExtBcaAnim;

static void ext_bca_free(ExtBcaAnim *a) {
    free(a->trans); free(a->rot); free(a->scale);
    free(a->has_t); free(a->has_r); free(a->has_s);
    memset(a, 0, sizeof(*a));
}

static float ext_bca_read_val(const uint8_t *anim, size_t anim_len, uint32_t info, int frame) {
    if (info & 0x20000000u) {
        /* Constant fx32 stored in next 4 bytes (caller handles inline) */
        return 0.0f;
    }
    int is_fx16 = (info & 0x10000000u) != 0;
    int step_mode = (int)((info >> 30) & 3u);
    int step = (step_mode == 0) ? 1 : ((step_mode == 1) ? 2 : 4);
    int idx = frame / step;
    /* Value offset stored in separate word (handled in caller) */
    (void)anim; (void)anim_len; (void)is_fx16; (void)idx;
    return 0.0f;
}

static int ext_parse_bca0(const uint8_t *bca, size_t bca_len, const char *fallback_name,
                          int expected_nodes, ExtBcaAnim *out) {
    memset(out, 0, sizeof(*out));
    if (!bca || bca_len < 32u || memcmp(bca, "BCA0", 4) != 0) return 0;
    uint16_t nblk = ext_r16(bca + 14);
    if (nblk < 1 || 20u > bca_len) return 0;
    uint32_t bo = ext_r32(bca + 16);
    if (bo + 20u > bca_len || memcmp(bca + bo, "JNT0", 4) != 0) return 0;
    const uint8_t *jnt0 = bca + bo;
    size_t jlen = bca_len - bo;
    ExtN3dDict ad;
    if (!ext_parse_n3d_dict(jnt0 + 8, jlen - 8u, &ad) || ad.count <= 0 || ad.entry_size < 4) return 0;
    uint32_t aoff = ext_r32(ad.entries);
    if (aoff + 20u > jlen) return 0;
    const uint8_t *a = jnt0 + aoff;
    size_t alen = jlen - aoff;
    int nf = (int)ext_r16(a + 4);
    int nn = (int)ext_r16(a + 6);
    if (nf <= 1 || nf > 2048 || nn <= 0 || nn > EXT_MAX_NODES) return 0;
    if (expected_nodes > 0 && nn > expected_nodes) return 0;
    uint32_t ofs3 = ext_r32(a + 12);
    uint32_t ofs5 = ext_r32(a + 16);
    if (20u + (size_t)nn * 2u > alen) return 0;

    char aname[17];
    ext_n3d_dict_name(&ad, 0, aname);
    snprintf(out->name, sizeof(out->name), "%s", aname[0] ? aname : (fallback_name ? fallback_name : "anim"));
    out->num_frames = nf;
    out->num_nodes = nn;
    out->trans = (float *)calloc((size_t)nn * (size_t)nf * 3u, sizeof(float));
    out->rot   = (float *)calloc((size_t)nn * (size_t)nf * 4u, sizeof(float));
    out->scale = (float *)calloc((size_t)nn * (size_t)nf * 3u, sizeof(float));
    out->has_t = (uint8_t *)calloc((size_t)nn, 1);
    out->has_r = (uint8_t *)calloc((size_t)nn, 1);
    out->has_s = (uint8_t *)calloc((size_t)nn, 1);
    if (!out->trans || !out->rot || !out->scale || !out->has_t || !out->has_r || !out->has_s) {
        ext_bca_free(out);
        return 0;
    }

    int any_channel = 0;
    for (int ni = 0; ni < nn; ni++) {
        uint16_t toff = ext_r16(a + 20u + (size_t)ni * 2u);
        if ((size_t)toff + 4u > alen) continue;
        uint32_t tag = ext_r32(a + toff);
        if (tag & 1u) continue; /* identity */
        size_t p = (size_t)toff + 4u;

        /* Translation (bits 1..5): bit1=skip, bit2=T0_const.. wait: NNSG3d JNT0 tag bits:
         * bit 0: identity, bit 1: no trans, bit 2: tx const, bit 3: ty const, bit 4: tz const
         * bit 6: no rot, bit 7: rot const
         * bit 9: no scale, bit 10: sx const, bit 11: sy const, bit 12: sz const */
        if (!(tag & (1u << 1))) {
            out->has_t[ni] = 1;
            any_channel = 1;
            for (int ax = 0; ax < 3; ax++) {
                int is_c = (tag & (1u << (2 + ax))) != 0;
                if (is_c) {
                    float v = (p + 4u <= alen) ? ((float)ext_rs32(a + p) / 4096.0f) : 0.0f;
                    p += 4u;
                    for (int f = 0; f < nf; f++) out->trans[((size_t)ni * (size_t)nf + (size_t)f) * 3u + ax] = v;
                } else {
                    if (p + 8u > alen) break;
                    uint32_t info = ext_r32(a + p);
                    uint32_t doff = ext_r32(a + p + 4u);
                    p += 8u;
                    int fx16 = (info & 0x20000000u) != 0;
                    int sm = (int)((info >> 30) & 3u);
                    int st = (sm == 0) ? 1 : ((sm == 1) ? 2 : 4);
                    for (int f = 0; f < nf; f++) {
                        int k = f / st;
                        float v = 0.0f;
                        if (fx16) {
                            if (doff + (size_t)k * 2u + 2u <= alen) v = (float)ext_rs16(a + doff + (size_t)k * 2u) / 4096.0f;
                        } else {
                            if (doff + (size_t)k * 4u + 4u <= alen) v = (float)ext_rs32(a + doff + (size_t)k * 4u) / 4096.0f;
                        }
                        out->trans[((size_t)ni * (size_t)nf + (size_t)f) * 3u + ax] = v;
                    }
                }
            }
        }
        /* Rotation (bit 6 = no rot, bit 7 = rot const) */
        if (!(tag & (1u << 6))) {
            out->has_r[ni] = 1;
            any_channel = 1;
            int is_c = (tag & (1u << 7)) != 0;
            uint32_t rinfo = 0, rdoff = 0;
            uint16_t cidx = 0;
            if (is_c) {
                if (p + 4u <= alen) cidx = ext_r16(a + p);
                p += 4u;
            } else {
                if (p + 8u <= alen) { rinfo = ext_r32(a + p); rdoff = ext_r32(a + p + 4u); }
                p += 8u;
            }
            int sm = (int)((rinfo >> 30) & 3u);
            int st = (sm == 0) ? 1 : ((sm == 1) ? 2 : 4);
            for (int f = 0; f < nf; f++) {
                uint16_t idx = cidx;
                if (!is_c) {
                    int k = f / st;
                    if (rdoff + (size_t)k * 2u + 2u <= alen) idx = ext_r16(a + rdoff + (size_t)k * 2u);
                }
                float rm[9] = { 1,0,0, 0,1,0, 0,0,1 };
                if (idx & 0x8000u) {
                    /* Pivot rotation index into ofs3 (6 bytes each: u16 mode, s16 a, s16 b) */
                    uint32_t pi = idx & 0x7fffu;
                    if (ofs3 + (size_t)pi * 6u + 6u <= alen) {
                        uint16_t mode = ext_r16(a + ofs3 + (size_t)pi * 6u);
                        float fa = (float)ext_rs16(a + ofs3 + (size_t)pi * 6u + 2u) / 4096.0f;
                        float fb = (float)ext_rs16(a + ofs3 + (size_t)pi * 6u + 4u) / 4096.0f;
                        ext_ds_pivot_rot3(mode & 15, (mode >> 4) & 1, (mode >> 5) & 1, (mode >> 6) & 1, fa, fb, rm);
                    }
                } else {
                    /* Basis 3x3 rotation index into ofs5 (10 bytes: 5x s16 -> rows 0 & 1, row 2 = cross(r0,r1)) */
                    uint32_t bi = idx & 0x7fffu;
                    if (ofs5 + (size_t)bi * 10u + 10u <= alen) {
                        int16_t d0 = ext_rs16(a + ofs5 + (size_t)bi * 10u + 0u);
                        int16_t d1 = ext_rs16(a + ofs5 + (size_t)bi * 10u + 2u);
                        int16_t d2 = ext_rs16(a + ofs5 + (size_t)bi * 10u + 4u);
                        int16_t d3 = ext_rs16(a + ofs5 + (size_t)bi * 10u + 6u);
                        int16_t d4 = ext_rs16(a + ofs5 + (size_t)bi * 10u + 8u);
                        rm[0] = (float)(d1 >> 3) / 4096.0f;
                        rm[1] = (float)(d2 >> 3) / 4096.0f;
                        rm[2] = (float)(d3 >> 3) / 4096.0f;
                        rm[3] = (float)(d4 >> 3) / 4096.0f;
                        /* Reconstruct d5 from low 3 bits of d1..d4 + d0 */
                        int16_t r1y = (int16_t)((d0 & 0xfff8) >> 3);
                        (void)r1y;
                        /* Fallback to clean 16-bit full basis (6x s16 if packed) or orthonormalize */
                        float x0 = (float)d0 / 4096.0f, y0 = (float)d1 / 4096.0f, z0 = (float)d2 / 4096.0f;
                        float x1 = (float)d3 / 4096.0f, y1 = (float)d4 / 4096.0f;
                        float z1_sq = 1.0f - x1 * x1 - y1 * y1;
                        float z1 = z1_sq > 0.0f ? sqrtf(z1_sq) : 0.0f;
                        float l0 = sqrtf(x0 * x0 + y0 * y0 + z0 * z0);
                        if (l0 > 0.5f && l0 < 1.5f) {
                            rm[0] = x0 / l0; rm[1] = y0 / l0; rm[2] = z0 / l0;
                            rm[3] = x1; rm[4] = y1; rm[5] = z1;
                            rm[6] = rm[1] * rm[5] - rm[2] * rm[4];
                            rm[7] = rm[2] * rm[3] - rm[0] * rm[5];
                            rm[8] = rm[0] * rm[4] - rm[1] * rm[3];
                        }
                    }
                }
                float q[4];
                ext_rot3_to_quat(rm, q);
                memcpy(out->rot + ((size_t)ni * (size_t)nf + (size_t)f) * 4u, q, sizeof(q));
            }
        }
        /* Scale (bit 9 = no scale) */
        if (!(tag & (1u << 9))) {
            out->has_s[ni] = 1;
            any_channel = 1;
            for (int ax = 0; ax < 3; ax++) {
                int is_c = (tag & (1u << (10 + ax))) != 0;
                if (is_c) {
                    float v = (p + 4u <= alen) ? ((float)ext_rs32(a + p) / 4096.0f) : 1.0f;
                    p += 8u; /* scale + inv_scale */
                    for (int f = 0; f < nf; f++) out->scale[((size_t)ni * (size_t)nf + (size_t)f) * 3u + ax] = v;
                } else {
                    if (p + 8u > alen) break;
                    uint32_t info = ext_r32(a + p);
                    uint32_t doff = ext_r32(a + p + 4u);
                    p += 8u;
                    int fx16 = (info & 0x20000000u) != 0;
                    int sm = (int)((info >> 30) & 3u);
                    int st = (sm == 0) ? 1 : ((sm == 1) ? 2 : 4);
                    for (int f = 0; f < nf; f++) {
                        int k = f / st;
                        float v = 1.0f;
                        if (fx16) {
                            if (doff + (size_t)k * 4u + 2u <= alen) v = (float)ext_rs16(a + doff + (size_t)k * 4u) / 4096.0f;
                        } else {
                            if (doff + (size_t)k * 8u + 4u <= alen) v = (float)ext_rs32(a + doff + (size_t)k * 8u) / 4096.0f;
                        }
                        out->scale[((size_t)ni * (size_t)nf + (size_t)f) * 3u + ax] = v;
                    }
                }
            }
        }
    }
    if (!any_channel) { ext_bca_free(out); return 0; }
    return 1;
}

/* ---- Convert one BMD0 buffer (+ optional external texture banks & animations) into .glb ---- */
typedef struct {
    ExtBuf png;
    int    w;
    int    h;
    int    has_alpha;
} ExtGlbImg;

static void ext_json_esc(ExtBuf *j, const char *s) {
    ext_buf_push_u8(j, '"');
    for (; s && *s; s++) {
        unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') { ext_buf_push_u8(j, '\\'); ext_buf_push_u8(j, c); }
        else if (c >= 32 && c < 127) ext_buf_push_u8(j, c);
        else ext_buf_push_u8(j, '_');
    }
    ext_buf_push_u8(j, '"');
}

static int ext_export_bmd0_to_glb(const uint8_t *bmd, size_t bmd_len,
                                  const ExtTexBank *ext_banks, int num_ext_banks,
                                  const ExtBcaAnim *anims, int num_anims,
                                  const char *out_glb_path,
                                  int *out_tris, int *out_verts) {
    if (out_tris) *out_tris = 0;
    if (out_verts) *out_verts = 0;
    if (!bmd || bmd_len < 24u || memcmp(bmd, "BMD0", 4) != 0) return 0;
    uint16_t nblk = ext_r16(bmd + 14);
    if (nblk < 1 || 16u + (size_t)nblk * 4u > bmd_len) return 0;

    const uint8_t *mdl0 = NULL; size_t mdl0_len = 0;
    ExtTexBank emb_tex;
    int has_emb_tex = 0;
    memset(&emb_tex, 0, sizeof(emb_tex));

    for (int i = 0; i < (int)nblk; i++) {
        uint32_t bo = ext_r32(bmd + 16u + (size_t)i * 4u);
        if (bo + 8u > bmd_len) continue;
        if (memcmp(bmd + bo, "MDL0", 4) == 0 && !mdl0) {
            mdl0 = bmd + bo; mdl0_len = bmd_len - bo;
        } else if (memcmp(bmd + bo, "TEX0", 4) == 0 && !has_emb_tex) {
            has_emb_tex = ext_parse_tex0_block(bmd + bo, bmd_len - bo, &emb_tex);
        }
    }
    if (!mdl0 || mdl0_len < 20u) { ext_tex_bank_free(&emb_tex); return 0; }

    ExtN3dDict mdict;
    if (!ext_parse_n3d_dict(mdl0 + 8, mdl0_len - 8u, &mdict) || mdict.count <= 0 || mdict.entry_size < 4) {
        ext_tex_bank_free(&emb_tex);
        return 0;
    }

    /* Export model 0 (or merge all models inside this BMD0 cleanly) */
    ExtGlbPrim *prims = NULL;
    int prim_count = 0, prim_cap = 0;
    ExtMdlMat mats[EXT_MAX_MATS];
    int total_mats = 0;
    ExtMdlNode nodes[EXT_MAX_NODES];
    int total_nodes = 0;

    for (int mi = 0; mi < mdict.count; mi++) {
        uint32_t moff = ext_r32(mdict.entries + (size_t)mi * mdict.entry_size);
        if (moff + 64u > mdl0_len) continue;
        const uint8_t *m = mdl0 + moff;
        size_t mlen = mdl0_len - moff;
        uint32_t sbc_o = ext_r32(m + 4);
        uint32_t mat_o = ext_r32(m + 8);
        uint32_t shp_o = ext_r32(m + 12);
        float pos_scale = (float)ext_rs32(m + 28) / 4096.0f;
        if (fabsf(pos_scale) < 1e-6f) pos_scale = 1.0f;

        /* 1. Parse NODE dictionary at m + 64 */
        ExtN3dDict ndict;
        int n_nodes = 0;
        ExtMdlNode loc_nodes[EXT_MAX_NODES];
        if (ext_parse_n3d_dict(m + 64u, mlen - 64u, &ndict) && ndict.entry_size >= 4) {
            n_nodes = ndict.count < EXT_MAX_NODES ? ndict.count : EXT_MAX_NODES;
            for (int ni = 0; ni < n_nodes; ni++) {
                ExtMdlNode *nd = &loc_nodes[ni];
                memset(nd, 0, sizeof(*nd));
                ext_n3d_dict_name(&ndict, ni, nd->name);
                nd->parent = -1;
                nd->r3[0] = nd->r3[4] = nd->r3[8] = 1.0f;
                nd->q[3] = 1.0f;
                nd->s[0] = nd->s[1] = nd->s[2] = 1.0f;

                uint32_t noff = ext_r32(ndict.entries + (size_t)ni * ndict.entry_size);
                if (64u + (size_t)noff + 4u <= mlen) {
                    const uint8_t *np = m + 64u + noff;
                    size_t nrem = mlen - (64u + noff);
                    uint16_t flg = ext_r16(np);
                    int16_t m00 = ext_rs16(np + 2);
                    size_t p = 4u;
                    if (!(flg & 1u) && p + 12u <= nrem) {
                        nd->t[0] = (float)ext_rs32(np + p + 0) / 4096.0f;
                        nd->t[1] = (float)ext_rs32(np + p + 4) / 4096.0f;
                        nd->t[2] = (float)ext_rs32(np + p + 8) / 4096.0f;
                        p += 12u;
                    }
                    if (!(flg & 2u)) {
                        if (flg & 8u) {
                            if (p + 4u <= nrem) {
                                float a = (float)ext_rs16(np + p + 0) / 4096.0f;
                                float b = (float)ext_rs16(np + p + 2) / 4096.0f;
                                ext_ds_pivot_rot3((flg >> 4) & 15, (flg >> 8) & 1, (flg >> 9) & 1, (flg >> 10) & 1, a, b, nd->r3);
                                p += 4u;
                            }
                        } else if (p + 16u <= nrem) {
                            nd->r3[0] = (float)m00 / 4096.0f;
                            for (int k = 1; k < 9; k++) {
                                nd->r3[k] = (float)ext_rs16(np + p + (size_t)(k - 1) * 2u) / 4096.0f;
                            }
                            p += 16u;
                        }
                    }
                    if (!(flg & 4u) && p + 24u <= nrem) {
                        nd->s[0] = (float)ext_rs32(np + p + 0) / 4096.0f;
                        nd->s[1] = (float)ext_rs32(np + p + 4) / 4096.0f;
                        nd->s[2] = (float)ext_rs32(np + p + 8) / 4096.0f;
                        p += 24u;
                    }
                }
                ext_rot3_to_quat(nd->r3, nd->q);
                nd->local = ext_trs_to_mat4(nd->t, nd->r3, nd->s);
                nd->world = nd->local;
            }
        }
        if (mi == 0) {
            total_nodes = n_nodes;
            memcpy(nodes, loc_nodes, (size_t)n_nodes * sizeof(ExtMdlNode));
        }

        /* 2. Parse MAT0 dictionary + texture/palette binding tables */
        int mat_base = total_mats;
        int n_mats = 0;
        if (mat_o + 8u < mlen) {
            uint16_t td_o = ext_r16(m + mat_o + 0);
            uint16_t pd_o = ext_r16(m + mat_o + 2);
            ExtN3dDict matd;
            if (ext_parse_n3d_dict(m + mat_o + 4u, mlen - mat_o - 4u, &matd) && matd.entry_size >= 4) {
                n_mats = matd.count;
                if (mat_base + n_mats > EXT_MAX_MATS) n_mats = EXT_MAX_MATS - mat_base;
                for (int k = 0; k < n_mats; k++) {
                    ExtMdlMat *mt = &mats[mat_base + k];
                    memset(mt, 0, sizeof(*mt));
                    ext_n3d_dict_name(&matd, k, mt->name);
                    mt->uv_scale[0] = mt->uv_scale[1] = 1.0f;
                    mt->alpha = 31;
                    mt->wrap_s = mt->wrap_t = 10497;
                    mt->gltf_tex_idx = -1;
                    uint32_t mo = ext_r32(matd.entries + (size_t)k * matd.entry_size);
                    if (mat_o + mo + 36u <= mlen) {
                        const uint8_t *mp = m + mat_o + mo;
                        size_t mrem = mlen - (mat_o + mo);
                        mt->poly_attr = ext_r32(mp + 12);
                        mt->tex_param = ext_r32(mp + 20);
                        uint16_t flag = ext_r16(mp + 30);
                        mt->orig_w = (int)ext_r16(mp + 32);
                        mt->orig_h = (int)ext_r16(mp + 34);
                        mt->alpha = (int)((mt->poly_attr >> 16) & 31u);
                        mt->double_sided = ((mt->poly_attr & 0xc0u) == 0xc0u) ? 1 : 0;
                        int rep_s = (mt->tex_param >> 16) & 1, rep_t = (mt->tex_param >> 17) & 1;
                        int flp_s = (mt->tex_param >> 18) & 1, flp_t = (mt->tex_param >> 19) & 1;
                        mt->wrap_s = rep_s ? (flp_s ? 33648 : 10497) : 33071;
                        mt->wrap_t = rep_t ? (flp_t ? 33648 : 10497) : 33071;
                        size_t tp = 44u;
                        if (!(flag & 2u) && tp + 8u <= mrem) {
                            mt->uv_scale[0] = (float)ext_rs32(mp + tp + 0) / 4096.0f;
                            mt->uv_scale[1] = (float)ext_rs32(mp + tp + 4) / 4096.0f;
                            tp += 8u;
                        }
                        if (!(flag & 4u) && tp + 4u <= mrem) tp += 4u; /* rot */
                        if (!(flag & 8u) && tp + 8u <= mrem) {
                            mt->uv_trans[0] = (float)ext_rs32(mp + tp + 0) / 4096.0f;
                            mt->uv_trans[1] = (float)ext_rs32(mp + tp + 4) / 4096.0f;
                        }
                    }
                }
                /* Bind texture names to materials */
                ExtN3dDict texbind;
                if (td_o && mat_o + td_o < mlen && ext_parse_n3d_dict(m + mat_o + td_o, mlen - mat_o - td_o, &texbind) && texbind.entry_size >= 4) {
                    for (int tbi = 0; tbi < texbind.count; tbi++) {
                        char tnm[17];
                        ext_n3d_dict_name(&texbind, tbi, tnm);
                        uint16_t loff = ext_r16(texbind.entries + (size_t)tbi * texbind.entry_size);
                        uint8_t  ncnt = texbind.entries[(size_t)tbi * texbind.entry_size + 2u];
                        for (int j = 0; j < (int)ncnt; j++) {
                            if (mat_o + loff + (size_t)j < mlen) {
                                int mk = (int)m[mat_o + loff + (size_t)j];
                                if (mk < n_mats) snprintf(mats[mat_base + mk].tex_name, 17, "%s", tnm);
                            }
                        }
                    }
                }
                /* Bind palette names to materials */
                ExtN3dDict palbind;
                if (pd_o && mat_o + pd_o < mlen && ext_parse_n3d_dict(m + mat_o + pd_o, mlen - mat_o - pd_o, &palbind) && palbind.entry_size >= 4) {
                    for (int pbi = 0; pbi < palbind.count; pbi++) {
                        char pnm[17];
                        ext_n3d_dict_name(&palbind, pbi, pnm);
                        uint16_t loff = ext_r16(palbind.entries + (size_t)pbi * palbind.entry_size);
                        uint8_t  ncnt = palbind.entries[(size_t)pbi * palbind.entry_size + 2u];
                        for (int j = 0; j < (int)ncnt; j++) {
                            if (mat_o + loff + (size_t)j < mlen) {
                                int mk = (int)m[mat_o + loff + (size_t)j];
                                if (mk < n_mats) snprintf(mats[mat_base + mk].pal_name, 17, "%s", pnm);
                            }
                        }
                    }
                }
                total_mats += n_mats;
            }
        }

        /* 3. Parse SHP0 dictionary */
        ExtN3dDict shpd;
        int has_shp = (shp_o < mlen) && ext_parse_n3d_dict(m + shp_o, mlen - shp_o, &shpd) && shpd.entry_size >= 4;

        /* 4. Execute SBC bytecode to compute bone world matrices and draw shapes */
        ExtMat4 mtx_stack[32];
        for (int k = 0; k < 32; k++) mtx_stack[k] = ext_mat4_ident();
        ExtMat4 cur_m = ext_mat4_ident();
        int cur_mtx_idx = 0;
        int cur_mat_idx = mat_base;
        float cur_pos_scale = pos_scale;

        size_t sbc_end = (mat_o > sbc_o && mat_o <= mlen) ? mat_o : mlen;
        size_t sp = sbc_o;
        int drew_any = 0;
        while (sp < sbc_end) {
            uint8_t cmd = m[sp++];
            uint8_t op = cmd & 0x1fu;
            uint8_t opt = cmd & 0xe0u;
            if (op == 0x00) { /* NOP */
            } else if (op == 0x01) { /* RET */
                break;
            } else if (op == 0x02) { /* NODE */
                sp += 2;
            } else if (op == 0x03) { /* MTX */
                if (sp < sbc_end) {
                    cur_mtx_idx = m[sp++] & 31;
                    cur_m = mtx_stack[cur_mtx_idx];
                }
            } else if (op == 0x04) { /* MAT */
                if (sp < sbc_end) {
                    int mk = m[sp++];
                    if (mk < n_mats) cur_mat_idx = mat_base + mk;
                }
            } else if (op == 0x05) { /* SHP */
                if (sp < sbc_end && has_shp) {
                    int sk = m[sp++];
                    if (sk < shpd.count) {
                        uint32_t so = ext_r32(shpd.entries + (size_t)sk * shpd.entry_size);
                        if (shp_o + so + 16u <= mlen) {
                            const uint8_t *sh = m + shp_o + so;
                            uint32_t dlo = ext_r32(sh + 8);
                            uint32_t dls = ext_r32(sh + 12);
                            if (shp_o + so + dlo + dls <= mlen && dls > 0) {
                                /* Find or create primitive for cur_mat_idx */
                                int pi = -1;
                                for (int k = 0; k < prim_count; k++) {
                                    if (prims[k].mat_idx == cur_mat_idx) { pi = k; break; }
                                }
                                if (pi < 0) {
                                    if (prim_count >= prim_cap) {
                                        int nc = prim_cap ? prim_cap * 2 : 16;
                                        ExtGlbPrim *np = (ExtGlbPrim *)realloc(prims, (size_t)nc * sizeof(ExtGlbPrim));
                                        if (np) { prims = np; prim_cap = nc; }
                                    }
                                    if (prim_count < prim_cap) {
                                        pi = prim_count++;
                                        memset(&prims[pi], 0, sizeof(ExtGlbPrim));
                                        prims[pi].mat_idx = cur_mat_idx;
                                    }
                                }
                                if (pi >= 0) {
                                    const ExtMdlMat *mt = (cur_mat_idx >= 0 && cur_mat_idx < total_mats) ? &mats[cur_mat_idx] : NULL;
                                    mtx_stack[cur_mtx_idx & 31] = cur_m;
                                    ext_exec_shp_dl(sh + dlo, dls, mtx_stack, cur_mtx_idx, cur_pos_scale, mt, &prims[pi]);
                                    drew_any = 1;
                                }
                            }
                        }
                    }
                }
            } else if (op == 0x06) { /* NODEDESC */
                if (sp + 3u > sbc_end) break;
                int nid = m[sp++];
                int pid = m[sp++];
                (void)m[sp++]; /* flags */
                int dst_idx = -1, src_idx = -1;
                if (opt == 0x20 && sp < sbc_end)      dst_idx = m[sp++] & 31;
                else if (opt == 0x40 && sp < sbc_end) src_idx = m[sp++] & 31;
                else if (opt == 0x60 && sp + 1u < sbc_end) { dst_idx = m[sp++] & 31; src_idx = m[sp++] & 31; }
                if (src_idx >= 0) cur_m = mtx_stack[src_idx];
                if (nid < n_nodes) {
                    if (mi == 0 && pid < n_nodes && pid != nid) nodes[nid].parent = pid;
                    cur_m = ext_mat4_mul(&cur_m, &loc_nodes[nid].local);
                    loc_nodes[nid].world = cur_m;
                    if (mi == 0) nodes[nid].world = cur_m;
                }
                if (dst_idx >= 0) { mtx_stack[dst_idx] = cur_m; cur_mtx_idx = dst_idx; }
            } else if (op == 0x07 || op == 0x08) { /* BB / BBY */
                if (sp < sbc_end) sp++;
                if (opt == 0x20 && sp < sbc_end) sp++;
                else if (opt == 0x40 && sp < sbc_end) sp++;
                else if (opt == 0x60 && sp + 1u < sbc_end) sp += 2;
            } else if (op == 0x09) { /* NODEMIX */
                if (sp + 2u > sbc_end) break;
                int dst_idx = m[sp++] & 31;
                int nblend = m[sp++];
                ExtMat4 blended;
                memset(&blended, 0, sizeof(blended));
                for (int bi = 0; bi < nblend && sp + 3u <= sbc_end; bi++) {
                    int sidx = m[sp++] & 31;
                    int evidx = m[sp++];
                    float w = (float)m[sp++] / 256.0f;
                    (void)evidx;
                    for (int k = 0; k < 16; k++) blended.m[k] += mtx_stack[sidx].m[k] * w;
                }
                blended.m[15] = 1.0f;
                mtx_stack[dst_idx] = blended;
                cur_m = blended;
                cur_mtx_idx = dst_idx;
            } else if (op == 0x0a) { /* CALLDL */
                sp += 8;
            } else if (op == 0x0b) { /* POSSCALE */
                cur_pos_scale = (opt == 0x00) ? pos_scale : 1.0f;
            } else if (op == 0x0c || op == 0x0d) { /* ENVMAP / PRJMAP */
                sp += 2;
            } else {
                break;
            }
        }
        /* Fallback if SBC didn't invoke shapes directly: iterate shapes directly */
        if (!drew_any && has_shp) {
            for (int sk = 0; sk < shpd.count; sk++) {
                uint32_t so = ext_r32(shpd.entries + (size_t)sk * shpd.entry_size);
                if (shp_o + so + 16u > mlen) continue;
                const uint8_t *sh = m + shp_o + so;
                uint32_t dlo = ext_r32(sh + 8), dls = ext_r32(sh + 12);
                if (shp_o + so + dlo + dls > mlen || dls == 0) continue;
                if (prim_count >= prim_cap) {
                    int nc = prim_cap ? prim_cap * 2 : 16;
                    ExtGlbPrim *np = (ExtGlbPrim *)realloc(prims, (size_t)nc * sizeof(ExtGlbPrim));
                    if (!np) break;
                    prims = np; prim_cap = nc;
                }
                int pi = prim_count++;
                memset(&prims[pi], 0, sizeof(ExtGlbPrim));
                prims[pi].mat_idx = (sk < n_mats) ? (mat_base + sk) : mat_base;
                const ExtMdlMat *mt = (prims[pi].mat_idx < total_mats) ? &mats[prims[pi].mat_idx] : NULL;
                ext_exec_shp_dl(sh + dlo, dls, mtx_stack, 0, pos_scale, mt, &prims[pi]);
            }
        }
    }

    /* Count total triangles/vertices; skip empty camera/dummy BMD0s only if truly 0 verts AND 0 nodes */
    uint32_t tot_v = 0, tot_i = 0;
    for (int p = 0; p < prim_count; p++) {
        tot_v += prims[p].vcount;
        tot_i += prims[p].icount;
    }

    /* Resolve and PNG-encode textures referenced by active materials */
    ExtGlbImg imgs[EXT_MAX_MATS];
    int img_count = 0;
    memset(imgs, 0, sizeof(imgs));
    for (int m = 0; m < total_mats; m++) {
        if (!mats[m].tex_name[0]) continue;
        const ExtTexBank *found_tb = NULL;
        int found_ti = -1;
        if (has_emb_tex) {
            found_ti = ext_tex_bank_find_tex(&emb_tex, mats[m].tex_name);
            if (found_ti >= 0) found_tb = &emb_tex;
        }
        if (!found_tb) {
            for (int eb = 0; eb < num_ext_banks; eb++) {
                found_ti = ext_tex_bank_find_tex(&ext_banks[eb], mats[m].tex_name);
                if (found_ti >= 0) { found_tb = &ext_banks[eb]; break; }
            }
        }
        if (!found_tb || found_ti < 0) continue;
        int pi = ext_tex_bank_find_pal(found_tb, mats[m].pal_name, mats[m].tex_name);
        int tw = 0, th = 0;
        uint8_t *rgba = ext_btx_decode_rgba(found_tb, found_ti, pi, &tw, &th);
        if (!rgba) continue;
        int has_a = 0;
        for (int k = 0; k < tw * th; k++) {
            if (rgba[k * 4 + 3] < 250u) { has_a = 1; break; }
        }
        if (mats[m].orig_w <= 0) mats[m].orig_w = tw;
        if (mats[m].orig_h <= 0) mats[m].orig_h = th;
        ExtGlbImg *im = &imgs[img_count];
        ext_buf_init(&im->png);
        if (ext_encode_png_rgba(rgba, tw, th, &im->png)) {
            im->w = tw; im->h = th; im->has_alpha = has_a;
            mats[m].gltf_tex_idx = img_count;
            mats[m].has_alpha_tex = has_a;
            img_count++;
        } else {
            ext_buf_free(&im->png);
        }
        free(rgba);
    }

    /* ---- Build glTF 2.0 BIN + JSON chunks ---- */
    ExtBuf bin, json;
    ext_buf_init(&bin);
    ext_buf_init(&json);

    typedef struct { size_t off; size_t len; int target; } GlbBV;
    typedef struct {
        int bv; int comp_type; uint32_t count; const char *type;
        int has_minmax; float mn[3]; float mx[3];
    } GlbAcc;

    GlbBV *bvs = (GlbBV *)calloc(1024, sizeof(GlbBV));
    int bv_cnt = 0, bv_cap = 1024;
    GlbAcc *accs = (GlbAcc *)calloc(1024, sizeof(GlbAcc));
    int acc_cnt = 0, acc_cap = 1024;

    #define ADD_BV(o, l, tgt) ({ \
        if (bv_cnt >= bv_cap) { bv_cap *= 2; bvs = (GlbBV *)realloc(bvs, (size_t)bv_cap * sizeof(GlbBV)); } \
        int _i = bv_cnt++; bvs[_i].off = (o); bvs[_i].len = (l); bvs[_i].target = (tgt); _i; \
    })
    #define ADD_ACC(bv_, ct_, cnt_, tp_, hm_, mn_, mx_) ({ \
        if (acc_cnt >= acc_cap) { acc_cap *= 2; accs = (GlbAcc *)realloc(accs, (size_t)acc_cap * sizeof(GlbAcc)); } \
        int _i = acc_cnt++; accs[_i].bv = (bv_); accs[_i].comp_type = (ct_); accs[_i].count = (cnt_); \
        accs[_i].type = (tp_); accs[_i].has_minmax = (hm_); \
        if (hm_) { memcpy(accs[_i].mn, (mn_), 12); memcpy(accs[_i].mx, (mx_), 12); } \
        _i; \
    })

    /* Primitive accessors */
    typedef struct { int mat; int a_pos; int a_nrm; int a_uv; int a_col; int a_idx; } GlbPrimRef;
    GlbPrimRef *prefs = (GlbPrimRef *)calloc((size_t)(prim_count ? prim_count : 1), sizeof(GlbPrimRef));
    int pref_cnt = 0;

    for (int p = 0; p < prim_count; p++) {
        if (prims[p].vcount == 0 || prims[p].icount == 0) continue;
        uint32_t vc = prims[p].vcount, ic = prims[p].icount;
        float mn[3] = { 1e30f, 1e30f, 1e30f }, mx[3] = { -1e30f, -1e30f, -1e30f };

        ext_buf_pad4(&bin, 0);
        size_t o_pos = bin.len;
        for (uint32_t i = 0; i < vc; i++) {
            for (int k = 0; k < 3; k++) {
                float v = prims[p].verts[i].pos[k];
                if (!isfinite(v)) v = 0.0f;
                if (v < mn[k]) mn[k] = v;
                if (v > mx[k]) mx[k] = v;
                ext_buf_push_f32le(&bin, v);
            }
        }
        int bv_pos = ADD_BV(o_pos, (size_t)vc * 12u, 34962);
        int a_pos  = ADD_ACC(bv_pos, 5126, vc, "VEC3", 1, mn, mx);

        size_t o_nrm = bin.len;
        for (uint32_t i = 0; i < vc; i++) {
            for (int k = 0; k < 3; k++) ext_buf_push_f32le(&bin, isfinite(prims[p].verts[i].nrm[k]) ? prims[p].verts[i].nrm[k] : 0.0f);
        }
        int bv_nrm = ADD_BV(o_nrm, (size_t)vc * 12u, 34962);
        int a_nrm  = ADD_ACC(bv_nrm, 5126, vc, "VEC3", 0, mn, mx);

        size_t o_uv = bin.len;
        for (uint32_t i = 0; i < vc; i++) {
            ext_buf_push_f32le(&bin, isfinite(prims[p].verts[i].uv[0]) ? prims[p].verts[i].uv[0] : 0.0f);
            ext_buf_push_f32le(&bin, isfinite(prims[p].verts[i].uv[1]) ? prims[p].verts[i].uv[1] : 0.0f);
        }
        int bv_uv = ADD_BV(o_uv, (size_t)vc * 8u, 34962);
        int a_uv  = ADD_ACC(bv_uv, 5126, vc, "VEC2", 0, mn, mx);

        size_t o_col = bin.len;
        for (uint32_t i = 0; i < vc; i++) ext_buf_push(&bin, prims[p].verts[i].col, 4);
        int bv_col = ADD_BV(o_col, (size_t)vc * 4u, 34962);
        int a_col  = ADD_ACC(bv_col, 5121, vc, "VEC4", 0, mn, mx);

        ext_buf_pad4(&bin, 0);
        size_t o_idx = bin.len;
        for (uint32_t i = 0; i < ic; i++) ext_buf_push_u32le(&bin, prims[p].indices[i]);
        int bv_idx = ADD_BV(o_idx, (size_t)ic * 4u, 34963);
        int a_idx  = ADD_ACC(bv_idx, 5125, ic, "SCALAR", 0, mn, mx);

        prefs[pref_cnt].mat = prims[p].mat_idx;
        prefs[pref_cnt].a_pos = a_pos;
        prefs[pref_cnt].a_nrm = a_nrm;
        prefs[pref_cnt].a_uv  = a_uv;
        prefs[pref_cnt].a_col = a_col;
        prefs[pref_cnt].a_idx = a_idx;
        pref_cnt++;
    }

    /* Embed PNG images into BIN chunk */
    int img_bv[EXT_MAX_MATS];
    for (int i = 0; i < img_count; i++) {
        ext_buf_pad4(&bin, 0);
        size_t off = bin.len;
        ext_buf_push(&bin, imgs[i].png.data, imgs[i].png.len);
        img_bv[i] = ADD_BV(off, imgs[i].png.len, 0);
    }

    /* Optional BCA0 animations into BIN chunk */
    typedef struct {
        int node; const char *path; int a_time; int a_val;
    } GlbAnimCh;
    typedef struct {
        char name[32];
        GlbAnimCh *chs;
        int ch_cnt;
    } GlbAnimOut;
    GlbAnimOut *aouts = NULL;
    int aout_cnt = 0;
    if (anims && num_anims > 0 && total_nodes > 0) {
        aouts = (GlbAnimOut *)calloc((size_t)num_anims, sizeof(GlbAnimOut));
        for (int ai = 0; ai < num_anims; ai++) {
            const ExtBcaAnim *an = &anims[ai];
            if (an->num_frames <= 1 || an->num_nodes > total_nodes) continue;
            ext_buf_pad4(&bin, 0);
            size_t toff = bin.len;
            float tmin[3] = { 0.0f, 0.0f, 0.0f };
            float tmax[3] = { (float)(an->num_frames - 1) / 30.0f, 0.0f, 0.0f };
            for (int f = 0; f < an->num_frames; f++) ext_buf_push_f32le(&bin, (float)f / 30.0f);
            int bv_t = ADD_BV(toff, (size_t)an->num_frames * 4u, 0);
            int a_t  = ADD_ACC(bv_t, 5126, (uint32_t)an->num_frames, "SCALAR", 1, tmin, tmax);

            GlbAnimOut *ao = &aouts[aout_cnt];
            snprintf(ao->name, sizeof(ao->name), "%s", an->name);
            ao->chs = (GlbAnimCh *)calloc((size_t)an->num_nodes * 3u, sizeof(GlbAnimCh));
            ao->ch_cnt = 0;
            for (int ni = 0; ni < an->num_nodes; ni++) {
                if (an->has_t[ni]) {
                    ext_buf_pad4(&bin, 0);
                    size_t vo = bin.len;
                    for (int f = 0; f < an->num_frames; f++) {
                        const float *v = an->trans + ((size_t)ni * (size_t)an->num_frames + (size_t)f) * 3u;
                        for (int k = 0; k < 3; k++) ext_buf_push_f32le(&bin, isfinite(v[k]) ? v[k] : 0.0f);
                    }
                    int bv = ADD_BV(vo, (size_t)an->num_frames * 12u, 0);
                    int av = ADD_ACC(bv, 5126, (uint32_t)an->num_frames, "VEC3", 0, tmin, tmax);
                    ao->chs[ao->ch_cnt++] = (GlbAnimCh){ ni, "translation", a_t, av };
                }
                if (an->has_r[ni]) {
                    ext_buf_pad4(&bin, 0);
                    size_t vo = bin.len;
                    for (int f = 0; f < an->num_frames; f++) {
                        const float *v = an->rot + ((size_t)ni * (size_t)an->num_frames + (size_t)f) * 4u;
                        for (int k = 0; k < 4; k++) ext_buf_push_f32le(&bin, isfinite(v[k]) ? v[k] : (k == 3 ? 1.0f : 0.0f));
                    }
                    int bv = ADD_BV(vo, (size_t)an->num_frames * 16u, 0);
                    int av = ADD_ACC(bv, 5126, (uint32_t)an->num_frames, "VEC4", 0, tmin, tmax);
                    ao->chs[ao->ch_cnt++] = (GlbAnimCh){ ni, "rotation", a_t, av };
                }
                if (an->has_s[ni]) {
                    ext_buf_pad4(&bin, 0);
                    size_t vo = bin.len;
                    for (int f = 0; f < an->num_frames; f++) {
                        const float *v = an->scale + ((size_t)ni * (size_t)an->num_frames + (size_t)f) * 3u;
                        for (int k = 0; k < 3; k++) ext_buf_push_f32le(&bin, isfinite(v[k]) ? v[k] : 1.0f);
                    }
                    int bv = ADD_BV(vo, (size_t)an->num_frames * 12u, 0);
                    int av = ADD_ACC(bv, 5126, (uint32_t)an->num_frames, "VEC3", 0, tmin, tmax);
                    ao->chs[ao->ch_cnt++] = (GlbAnimCh){ ni, "scale", a_t, av };
                }
            }
            if (ao->ch_cnt > 0) aout_cnt++;
            else free(ao->chs);
        }
    }
    ext_buf_pad4(&bin, 0);

    /* ---- Emit glTF 2.0 JSON ---- */
    char num[256];
    ext_buf_push_str(&json, "{\"asset\":{\"version\":\"2.0\",\"generator\":\"psz-decomp v0.8.0\"},\"scene\":0,\"scenes\":[{\"nodes\":[");
    /* Scene roots: all skeleton root nodes + mesh node (at index total_nodes) */
    int sc_first = 1;
    for (int ni = 0; ni < total_nodes; ni++) {
        if (nodes[ni].parent < 0) {
            if (!sc_first) ext_buf_push_u8(&json, ',');
            snprintf(num, sizeof(num), "%d", ni);
            ext_buf_push_str(&json, num);
            sc_first = 0;
        }
    }
    if (pref_cnt > 0) {
        if (!sc_first) ext_buf_push_u8(&json, ',');
        snprintf(num, sizeof(num), "%d", total_nodes);
        ext_buf_push_str(&json, num);
    }
    ext_buf_push_str(&json, "]}],\"nodes\":[");
    for (int ni = 0; ni < total_nodes; ni++) {
        if (ni > 0) ext_buf_push_u8(&json, ',');
        ext_buf_push_str(&json, "{\"name\":");
        ext_json_esc(&json, nodes[ni].name[0] ? nodes[ni].name : "node");
        snprintf(num, sizeof(num), ",\"translation\":[%.6g,%.6g,%.6g],\"rotation\":[%.6g,%.6g,%.6g,%.6g],\"scale\":[%.6g,%.6g,%.6g]",
                 nodes[ni].t[0], nodes[ni].t[1], nodes[ni].t[2],
                 nodes[ni].q[0], nodes[ni].q[1], nodes[ni].q[2], nodes[ni].q[3],
                 nodes[ni].s[0], nodes[ni].s[1], nodes[ni].s[2]);
        ext_buf_push_str(&json, num);
        /* Children */
        int has_ch = 0;
        for (int cj = 0; cj < total_nodes; cj++) {
            if (nodes[cj].parent == ni) {
                if (!has_ch) { ext_buf_push_str(&json, ",\"children\":["); has_ch = 1; }
                else ext_buf_push_u8(&json, ',');
                snprintf(num, sizeof(num), "%d", cj);
                ext_buf_push_str(&json, num);
            }
        }
        if (has_ch) ext_buf_push_u8(&json, ']');
        ext_buf_push_u8(&json, '}');
    }
    if (pref_cnt > 0) {
        if (total_nodes > 0) ext_buf_push_u8(&json, ',');
        ext_buf_push_str(&json, "{\"name\":\"mesh_root\",\"mesh\":0}");
    }
    ext_buf_push_u8(&json, ']');

    if (pref_cnt > 0) {
        ext_buf_push_str(&json, ",\"meshes\":[{\"primitives\":[");
        for (int i = 0; i < pref_cnt; i++) {
            if (i > 0) ext_buf_push_u8(&json, ',');
            snprintf(num, sizeof(num),
                     "{\"attributes\":{\"POSITION\":%d,\"NORMAL\":%d,\"TEXCOORD_0\":%d,\"COLOR_0\":%d},\"indices\":%d",
                     prefs[i].a_pos, prefs[i].a_nrm, prefs[i].a_uv, prefs[i].a_col, prefs[i].a_idx);
            ext_buf_push_str(&json, num);
            if (prefs[i].mat >= 0 && prefs[i].mat < total_mats) {
                snprintf(num, sizeof(num), ",\"material\":%d", prefs[i].mat);
                ext_buf_push_str(&json, num);
            }
            ext_buf_push_u8(&json, '}');
        }
        ext_buf_push_str(&json, "]}]");
    }

    if (total_mats > 0) {
        ext_buf_push_str(&json, ",\"materials\":[");
        for (int i = 0; i < total_mats; i++) {
            if (i > 0) ext_buf_push_u8(&json, ',');
            ext_buf_push_str(&json, "{\"name\":");
            ext_json_esc(&json, mats[i].name[0] ? mats[i].name : "mat");
            float af = (float)mats[i].alpha / 31.0f;
            if (af <= 0.0f) af = 1.0f;
            snprintf(num, sizeof(num), ",\"pbrMetallicRoughness\":{\"baseColorFactor\":[1,1,1,%.4g],\"metallicFactor\":0,\"roughnessFactor\":1", af);
            ext_buf_push_str(&json, num);
            if (mats[i].gltf_tex_idx >= 0) {
                snprintf(num, sizeof(num), ",\"baseColorTexture\":{\"index\":%d}", mats[i].gltf_tex_idx);
                ext_buf_push_str(&json, num);
            }
            ext_buf_push_u8(&json, '}');
            if (mats[i].alpha < 31 && mats[i].alpha > 0) {
                ext_buf_push_str(&json, ",\"alphaMode\":\"BLEND\"");
            } else if (mats[i].has_alpha_tex) {
                ext_buf_push_str(&json, ",\"alphaMode\":\"MASK\",\"alphaCutoff\":0.5");
            }
            if (mats[i].double_sided) ext_buf_push_str(&json, ",\"doubleSided\":true");
            ext_buf_push_u8(&json, '}');
        }
        ext_buf_push_u8(&json, ']');
    }

    if (img_count > 0) {
        ext_buf_push_str(&json, ",\"textures\":[");
        for (int i = 0; i < img_count; i++) {
            if (i > 0) ext_buf_push_u8(&json, ',');
            snprintf(num, sizeof(num), "{\"sampler\":0,\"source\":%d}", i);
            ext_buf_push_str(&json, num);
        }
        ext_buf_push_str(&json, "],\"samplers\":[{\"magFilter\":9728,\"minFilter\":9728,\"wrapS\":10497,\"wrapT\":10497}],\"images\":[");
        for (int i = 0; i < img_count; i++) {
            if (i > 0) ext_buf_push_u8(&json, ',');
            snprintf(num, sizeof(num), "{\"bufferView\":%d,\"mimeType\":\"image/png\"}", img_bv[i]);
            ext_buf_push_str(&json, num);
        }
        ext_buf_push_u8(&json, ']');
    }

    if (aout_cnt > 0) {
        ext_buf_push_str(&json, ",\"animations\":[");
        for (int ai = 0; ai < aout_cnt; ai++) {
            if (ai > 0) ext_buf_push_u8(&json, ',');
            ext_buf_push_str(&json, "{\"name\":");
            ext_json_esc(&json, aouts[ai].name);
            ext_buf_push_str(&json, ",\"samplers\":[");
            for (int c = 0; c < aouts[ai].ch_cnt; c++) {
                if (c > 0) ext_buf_push_u8(&json, ',');
                snprintf(num, sizeof(num), "{\"input\":%d,\"output\":%d,\"interpolation\":\"LINEAR\"}",
                         aouts[ai].chs[c].a_time, aouts[ai].chs[c].a_val);
                ext_buf_push_str(&json, num);
            }
            ext_buf_push_str(&json, "],\"channels\":[");
            for (int c = 0; c < aouts[ai].ch_cnt; c++) {
                if (c > 0) ext_buf_push_u8(&json, ',');
                snprintf(num, sizeof(num), "{\"sampler\":%d,\"target\":{\"node\":%d,\"path\":\"%s\"}}",
                         c, aouts[ai].chs[c].node, aouts[ai].chs[c].path);
                ext_buf_push_str(&json, num);
            }
            ext_buf_push_str(&json, "]}");
        }
        ext_buf_push_u8(&json, ']');
    }

    if (acc_cnt > 0) {
        ext_buf_push_str(&json, ",\"accessors\":[");
        for (int i = 0; i < acc_cnt; i++) {
            if (i > 0) ext_buf_push_u8(&json, ',');
            snprintf(num, sizeof(num), "{\"bufferView\":%d,\"componentType\":%d,\"count\":%u,\"type\":\"%s\"",
                     accs[i].bv, accs[i].comp_type, accs[i].count, accs[i].type);
            ext_buf_push_str(&json, num);
            if (accs[i].comp_type == 5121) ext_buf_push_str(&json, ",\"normalized\":true");
            if (accs[i].has_minmax) {
                if (strcmp(accs[i].type, "SCALAR") == 0) {
                    snprintf(num, sizeof(num), ",\"min\":[%.6g],\"max\":[%.6g]", accs[i].mn[0], accs[i].mx[0]);
                } else {
                    snprintf(num, sizeof(num), ",\"min\":[%.6g,%.6g,%.6g],\"max\":[%.6g,%.6g,%.6g]",
                             accs[i].mn[0], accs[i].mn[1], accs[i].mn[2],
                             accs[i].mx[0], accs[i].mx[1], accs[i].mx[2]);
                }
                ext_buf_push_str(&json, num);
            }
            ext_buf_push_u8(&json, '}');
        }
        ext_buf_push_u8(&json, ']');
    }

    if (bv_cnt > 0) {
        ext_buf_push_str(&json, ",\"bufferViews\":[");
        for (int i = 0; i < bv_cnt; i++) {
            if (i > 0) ext_buf_push_u8(&json, ',');
            snprintf(num, sizeof(num), "{\"buffer\":0,\"byteOffset\":%lu,\"byteLength\":%lu",
                     (unsigned long)bvs[i].off, (unsigned long)bvs[i].len);
            ext_buf_push_str(&json, num);
            if (bvs[i].target) {
                snprintf(num, sizeof(num), ",\"target\":%d", bvs[i].target);
                ext_buf_push_str(&json, num);
            }
            ext_buf_push_u8(&json, '}');
        }
        ext_buf_push_u8(&json, ']');
    }

    if (bin.len > 0) {
        snprintf(num, sizeof(num), ",\"buffers\":[{\"byteLength\":%lu}]", (unsigned long)bin.len);
        ext_buf_push_str(&json, num);
    }
    ext_buf_push_u8(&json, '}');
    ext_buf_pad4(&json, ' ');

    /* Assemble final GLB container (12B header + JSON chunk + optional BIN chunk) */
    ExtBuf glb;
    ext_buf_init(&glb);
    uint32_t total_len = 12u + 8u + (uint32_t)json.len + (bin.len ? (8u + (uint32_t)bin.len) : 0u);
    ext_buf_push_u32le(&glb, 0x46546c67u); /* "glTF" */
    ext_buf_push_u32le(&glb, 2u);          /* version 2 */
    ext_buf_push_u32le(&glb, total_len);
    ext_buf_push_u32le(&glb, (uint32_t)json.len);
    ext_buf_push_u32le(&glb, 0x4e4f534au); /* "JSON" */
    ext_buf_push(&glb, json.data, json.len);
    if (bin.len > 0) {
        ext_buf_push_u32le(&glb, (uint32_t)bin.len);
        ext_buf_push_u32le(&glb, 0x004e4942u); /* "BIN\0" */
        ext_buf_push(&glb, bin.data, bin.len);
    }

    int ok = ext_write_file(out_glb_path, glb.data, glb.len);
    if (ok) {
        if (out_tris)  *out_tris  = (int)(tot_i / 3u);
        if (out_verts) *out_verts = (int)tot_v;
    }

    ext_buf_free(&glb);
    ext_buf_free(&json);
    ext_buf_free(&bin);
    free(bvs);
    free(accs);
    free(prefs);
    if (aouts) {
        for (int i = 0; i < aout_cnt; i++) free(aouts[i].chs);
        free(aouts);
    }
    for (int i = 0; i < img_count; i++) ext_buf_free(&imgs[i].png);
    for (int i = 0; i < prim_count; i++) { free(prims[i].verts); free(prims[i].indices); }
    free(prims);
    ext_tex_bank_free(&emb_tex);
    #undef ADD_BV
    #undef ADD_ACC
    return ok;
}

#endif /* PSZ_EXTRACT_GLB_H */
