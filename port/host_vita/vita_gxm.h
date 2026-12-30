/* Native PS Vita SceGxm Hardware 3D + 2D Renderer for Phantasy Star Zero.
 *
 * Zero external runtime dependencies (no libshacccg.suprx) — uses precompiled MIT .gxp
 * shaders from vita_gxm_shaders.h (clear_v/f + 4D clip-space alpha_blend_v/f).
 *
 * Features:
 *   - Triple-buffered 960x544 CDRAM display surfaces + S8D24 hardware depth buffer
 *   - Full native 960x544 perspective-correct 3D rasterization from psz_gx3d.h's clipped triangles
 *   - 256-slot GPU DS texture LRU cache (all DS formats 1..7 + repeat/clamp/mirror + fast VRAM hash)
 *   - Hardware GPU 2D compositing (Studio bg, Engine A/B layers, Shop/Submenu cutouts, PSO UI & 5x7 font atlas)
 *   - Screenshot readback support (sceGxmFinish + CDRAM copy) for Vita3K visual verification
 */
#ifndef PSZ_VITA_GXM_H
#define PSZ_VITA_GXM_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <psp2/display.h>
#include <psp2/gxm.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/types.h>

#include "vita_gxm_shaders.h"

#define GXM_DISP_W       960
#define GXM_DISP_H       544
#define GXM_DISP_STRIDE  1024
#define GXM_DISP_BUFS    3

#define GXM_MAX_VERTS_FRAME   65536u
#define GXM_MAX_3D_VERTS      36000u
#define GXM_MAX_3D_BATCHES    4096u
#define GXM_MAX_TRANS_TRIS    8192u

#define GXM_TEX_CACHE_SLOTS   1024
#define GXM_TEX_LUT_SIZE      2048
#define GXM_TEX_POOL_BYTES    (16u * 1024u * 1024u)
#define GXM_2D_POOL_BYTES     (6u * 1024u * 1024u)
#define GXM_TEX_PAGE_ALIGN    16384u

#define GXM_ALIGN(x, a) (((x) + ((a) - 1u)) & ~((a) - 1u))

typedef struct {
    float    x, y, z, w;
    float    u, v;
    uint32_t col; /* ABGR8888 (R=bits0..7, G=8..15, B=16..23, A=24..31) */
} GxmVert;

typedef struct {
    int      tex_slot;    /* -1 = untextured (white tex), 0..GXM_TEX_CACHE_SLOTS-1 */
    uint8_t  pass_mode;   /* 0 = opaque (Z-write ON), 2 = alpha cutout discard (Z-write ON), 1 = translucent blend (sorted back-to-front) */
    uint8_t  depth_write; /* 1 = write Z */
    uint16_t pad;
    uint32_t first_vert;
    uint32_t vert_count;
} GxmBatch;

typedef struct {
    GxmVert  v[3];
    int16_t  tex_slot;
    uint8_t  depth_write;
    uint8_t  pad;
    float    depth_key; /* linear view-space depth sum (w0+w1+w2) for back-to-front painter's sort */
} GxmTransTri;

typedef struct {
    int            used;
    uint32_t       texparam;
    uint32_t       pltt_base;
    uint32_t       hash;
    uint32_t       last_frame;
    int            tw, th;
    float          inv_tw, inv_th;
    uint8_t        has_alpha_holes;
    uint8_t        has_semi_alpha;
    uint8_t        rep_s;
    uint8_t        rep_t;
    uint64_t       hole_cell_mask; /* 8x8 UV cell mask: bit (cy*8+cx)=1 if cell has any alpha == 0 texel */
    uint64_t       semi_cell_mask; /* 8x8 UV cell mask: bit (cy*8+cx)=1 if cell has any 0 < alpha < 250 texel */
    uint32_t       pool_off;
    SceGxmTexture  tex;
} GxmTexEntry;

typedef struct {
    void *address;
} GxmDisplayCbData;

typedef struct {
    int inited;
    SceGxmContext *ctx;
    SceGxmRenderTarget *rt;
    SceGxmShaderPatcher *patcher;

    /* Memblock UIDs */
    SceUID vdm_uid, vtx_ring_uid, frag_ring_uid, frag_usse_uid;
    SceUID patcher_buf_uid, patcher_v_uid, patcher_f_uid;
    SceUID disp_uid[GXM_DISP_BUFS];
    SceUID depth_uid;
    SceUID vbuf_uid[GXM_DISP_BUFS];
    SceUID ibuf_uid;
    SceUID clear_v_uid;
    SceUID tex_pool_uid;
    SceUID dyn2d_pool_uid;

    /* Display & depth surfaces */
    void *disp_data[GXM_DISP_BUFS];
    SceGxmColorSurface disp_surf[GXM_DISP_BUFS];
    SceGxmSyncObject *disp_sync[GXM_DISP_BUFS];
    void *depth_data;
    SceGxmDepthStencilSurface depth_surf;
    uint32_t back_idx;
    uint32_t front_idx;

    /* Shaders (100% real psp2cgc-compiled shaders: vita-shader-collection MIT + ClassiCube cutout BSD-3) */
    SceGxmShaderPatcherId clear_vid, clear_fid;
    SceGxmShaderPatcherId ab_vid, ab_fid, ab_cutout_fid;
    SceGxmVertexProgram   *clear_vp;
    SceGxmFragmentProgram *clear_fp;
    SceGxmVertexProgram   *ab_vp;
    SceGxmFragmentProgram *ab_fp_opaque;
    SceGxmFragmentProgram *ab_fp_cutout;
    SceGxmFragmentProgram *ab_fp_blend;
    const SceGxmProgramParameter *u_clear_color;
    const SceGxmProgramParameter *u_ab_wvp;

    /* Clear quad vertices (4 float2) */
    float *clear_verts;

    /* Per-frame GPU vertex ring & shared U16 index buffer */
    GxmVert  *vbuf[GXM_DISP_BUFS];
    uint32_t  vbuf_used;
    uint16_t *ibuf;

    /* Texture cache (DS 3D textures) */
    uint8_t     *tex_pool;
    uint32_t     tex_pool_used;
    GxmTexEntry  tex_cache[GXM_TEX_CACHE_SLOTS];
    int16_t      tex_lut[GXM_TEX_LUT_SIZE];
    int          tex_used_cnt;
    uint32_t     tex_frame_id;
    uint32_t     last_texparam;
    uint32_t     last_pltt_base;
    int          last_tex_slot;
    uint32_t     dbg_tex_uploads;
    uint32_t     notif_seq;

    /* Dynamic 2D textures (triple-buffered slots) */
    uint8_t       *dyn2d_pool;
    uint32_t      *white_px;
    SceGxmTexture  white_tex;
    uint32_t      *font_px;
    SceGxmTexture  font_tex;
    uint32_t      *bg_px[GXM_DISP_BUFS];       /* 344x192 (stride 344, multiple of 8!) */
    SceGxmTexture  bg_tex[GXM_DISP_BUFS];
    uint32_t      *e0_beh_px[GXM_DISP_BUFS];   /* 256x192 */
    SceGxmTexture  e0_beh_tex[GXM_DISP_BUFS];
    uint32_t      *e0_frt_px[GXM_DISP_BUFS];   /* 256x192 */
    SceGxmTexture  e0_frt_tex[GXM_DISP_BUFS];
    uint32_t      *e1_px[GXM_DISP_BUFS];       /* 256x192 */
    SceGxmTexture  e1_tex[GXM_DISP_BUFS];
    uint32_t      *shop_m_px[GXM_DISP_BUFS];   /* 256x192 */
    SceGxmTexture  shop_m_tex[GXM_DISP_BUFS];
    uint32_t      *shop_f_px[GXM_DISP_BUFS];   /* 256x192 */
    SceGxmTexture  shop_f_tex[GXM_DISP_BUFS];

    /* Runtime ROM-decoded pixel-art icons & panoramic race art (single static GPU slots) */
    uint32_t      *menu_icons_px;              /* 432x16 */
    SceGxmTexture  menu_icons_tex;
    int            menu_icons_ready;
    uint32_t      *act_icons_px[2];            /* 1536x24 (up to 64 24x24 cells) */
    SceGxmTexture  act_icons_tex[2];
    int            act_icons_cells[2];
    uint32_t      *race_art_px[3];             /* 256x116 (252px art padded to 256 stride) */
    SceGxmTexture  race_art_tex[3];
    int            race_art_ready;

    /* Double-buffered 3D triangle list (Pass 0 opaque + Pass 1 back-to-front sorted cutout/translucent) */
    GxmVert     tri_verts_build[GXM_MAX_3D_VERTS];
    GxmBatch    batches_build[GXM_MAX_3D_BATCHES];
    uint32_t    build_v_cnt;
    uint32_t    build_b_cnt;
    GxmTransTri trans_build[GXM_MAX_TRANS_TRIS];
    uint32_t    build_t_cnt;

    GxmVert     tri_verts_front[GXM_MAX_3D_VERTS];
    GxmBatch    batches_front[GXM_MAX_3D_BATCHES];
    uint32_t    front_v_cnt;
    uint32_t    front_b_cnt;
    uint32_t    front_clear_argb;

    /* Cached 2D quad batch state inside an active SceGxm scene */
    const SceGxmTexture *cur_2d_tex;
    int                  cur_2d_blend;
    uint32_t             cur_2d_start;
    uint32_t             cur_2d_count;

    /* Cached viewport transform for zero-division psz_gx_hw_submit_tri */
    int   vp_cache_valid;
    int   vp_c_x0, vp_c_y0, vp_c_x1, vp_c_y1, vp_c_bw;
    float vp_c_shift, vp_ax, vp_bx, vp_ay, vp_by;
    int   need_tex_flush;

    /* Lazy readback buffer (only allocated when vita_dump_fb_raw is called in autotest) */
    SceUID               readback_uid;
    uint32_t            *readback_data;
    int                  surf_sync_primed[GXM_DISP_BUFS];
} VitaGxm;

static VitaGxm g_gxm;

/* ---- GPU Memory Allocation Helpers ---- */
static void *gxm_gpu_alloc(SceKernelMemBlockType type, uint32_t size, uint32_t align,
                           SceGxmMemoryAttribFlags attribs, SceUID *uid_out) {
    if (type == SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW) {
        size = GXM_ALIGN(size, 256u * 1024u);
    } else {
        if (align < 4096u) align = 4096u;
        size = GXM_ALIGN(size, align);
    }
    SceUID uid = sceKernelAllocMemBlock("psz_gxm", type, size, NULL);
    if (uid < 0) return NULL;
    void *mem = NULL;
    if (sceKernelGetMemBlockBase(uid, &mem) < 0 || !mem) {
        sceKernelFreeMemBlock(uid);
        return NULL;
    }
    if (sceGxmMapMemory(mem, size, attribs) < 0) {
        sceKernelFreeMemBlock(uid);
        return NULL;
    }
    *uid_out = uid;
    return mem;
}

static void *gxm_vertex_usse_alloc(uint32_t size, SceUID *uid_out, unsigned int *usse_off) {
    size = GXM_ALIGN(size, 4096u);
    SceUID uid = sceKernelAllocMemBlock("psz_vusse", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, size, NULL);
    if (uid < 0) return NULL;
    void *mem = NULL;
    if (sceKernelGetMemBlockBase(uid, &mem) < 0 || !mem) { sceKernelFreeMemBlock(uid); return NULL; }
    if (sceGxmMapVertexUsseMemory(mem, size, usse_off) < 0) { sceKernelFreeMemBlock(uid); return NULL; }
    *uid_out = uid;
    return mem;
}

static void *gxm_fragment_usse_alloc(uint32_t size, SceUID *uid_out, unsigned int *usse_off) {
    size = GXM_ALIGN(size, 4096u);
    SceUID uid = sceKernelAllocMemBlock("psz_fusse", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, size, NULL);
    if (uid < 0) return NULL;
    void *mem = NULL;
    if (sceKernelGetMemBlockBase(uid, &mem) < 0 || !mem) { sceKernelFreeMemBlock(uid); return NULL; }
    if (sceGxmMapFragmentUsseMemory(mem, size, usse_off) < 0) { sceKernelFreeMemBlock(uid); return NULL; }
    *uid_out = uid;
    return mem;
}

static void *gxm_patcher_host_alloc(void *user_data, uint32_t size) { (void)user_data; return malloc(size); }
static void  gxm_patcher_host_free(void *user_data, void *mem) { (void)user_data; free(mem); }

static void gxm_display_cb(const void *cb_data) {
    const GxmDisplayCbData *d = (const GxmDisplayCbData *)cb_data;
    SceDisplayFrameBuf fb;
    memset(&fb, 0, sizeof(fb));
    fb.size        = sizeof(fb);
    fb.base        = d->address;
    fb.pitch       = GXM_DISP_STRIDE;
    fb.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
    fb.width       = GXM_DISP_W;
    fb.height      = GXM_DISP_H;
    sceDisplaySetFrameBuf(&fb, SCE_DISPLAY_SETBUF_NEXTFRAME);
    sceDisplayWaitVblankStart();
}

/* ---- Build 128x64 5x7 Font Atlas Texture (ASCII 32..95, 16x4 grid of 8x16 cells) ---- */
static void gxm_build_font_atlas(uint32_t *dst, const uint8_t font5x7[64][7]) {
    memset(dst, 0, 128u * 64u * sizeof(uint32_t));
    for (int ch = 0; ch < 64; ch++) {
        int gx = (ch & 15) * 8 + 1;
        int gy = (ch >> 4) * 16 + 1;
        for (int row = 0; row < 7; row++) {
            uint8_t bits = font5x7[ch][row];
            for (int col = 0; col < 5; col++) {
                if (bits & (1u << (4 - col))) {
                    dst[(gy + row) * 128 + (gx + col)] = 0xffffffffu;
                }
            }
        }
    }
}

/* ---- Initialization ---- */
static int vita_gxm_init(const uint8_t font5x7[64][7]) {
    memset(&g_gxm, 0, sizeof(g_gxm));
    for (int i = 0; i < GXM_TEX_LUT_SIZE; i++) g_gxm.tex_lut[i] = -1;
    g_gxm.last_tex_slot = -2;
    g_gxm.tex_frame_id  = 1;

    SceGxmInitializeParams ip;
    memset(&ip, 0, sizeof(ip));
    ip.flags                        = 0;
    ip.displayQueueMaxPendingCount  = GXM_DISP_BUFS - 1;
    ip.displayQueueCallback         = gxm_display_cb;
    ip.displayQueueCallbackDataSize = sizeof(GxmDisplayCbData);
    ip.parameterBufferSize          = 8u * 1024u * 1024u;
    if (sceGxmInitialize(&ip) < 0) return -1;

    /* Ring buffers for SceGxmContext */
    uint32_t vdm_sz   = SCE_GXM_DEFAULT_VDM_RING_BUFFER_SIZE;
    uint32_t vtx_sz   = 2u * 1024u * 1024u;
    uint32_t frag_sz  = SCE_GXM_DEFAULT_FRAGMENT_RING_BUFFER_SIZE;
    uint32_t fusse_sz = SCE_GXM_DEFAULT_FRAGMENT_USSE_RING_BUFFER_SIZE;
    unsigned int fusse_off = 0;

    void *vdm_mem   = gxm_gpu_alloc(SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, vdm_sz,  4096u, SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.vdm_uid);
    void *vtx_mem   = gxm_gpu_alloc(SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, vtx_sz,  4096u, SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.vtx_ring_uid);
    void *frag_mem  = gxm_gpu_alloc(SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, frag_sz, 4096u, SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.frag_ring_uid);
    void *fusse_mem = gxm_fragment_usse_alloc(fusse_sz, &g_gxm.frag_usse_uid, &fusse_off);
    if (!vdm_mem || !vtx_mem || !frag_mem || !fusse_mem) return -2;

    SceGxmContextParams cp;
    memset(&cp, 0, sizeof(cp));
    cp.hostMem                       = malloc(SCE_GXM_MINIMUM_CONTEXT_HOST_MEM_SIZE);
    cp.hostMemSize                   = SCE_GXM_MINIMUM_CONTEXT_HOST_MEM_SIZE;
    cp.vdmRingBufferMem              = vdm_mem;
    cp.vdmRingBufferMemSize          = vdm_sz;
    cp.vertexRingBufferMem           = vtx_mem;
    cp.vertexRingBufferMemSize       = vtx_sz;
    cp.fragmentRingBufferMem         = frag_mem;
    cp.fragmentRingBufferMemSize     = frag_sz;
    cp.fragmentUsseRingBufferMem     = fusse_mem;
    cp.fragmentUsseRingBufferMemSize = fusse_sz;
    cp.fragmentUsseRingBufferOffset  = fusse_off;
    if (sceGxmCreateContext(&cp, &g_gxm.ctx) < 0) return -3;

    /* Render target (960x544, 1x MSAA) */
    SceGxmRenderTargetParams rtp;
    memset(&rtp, 0, sizeof(rtp));
    rtp.flags                = 0;
    rtp.width                = GXM_DISP_W;
    rtp.height               = GXM_DISP_H;
    rtp.scenesPerFrame       = 1;
    rtp.multisampleMode      = SCE_GXM_MULTISAMPLE_NONE;
    rtp.multisampleLocations = 0;
    rtp.driverMemBlock       = -1;
    if (sceGxmCreateRenderTarget(&rtp, &g_gxm.rt) < 0) return -4;

    /* Triple-buffered 960x544 CDRAM display surfaces */
    for (int i = 0; i < GXM_DISP_BUFS; i++) {
        g_gxm.disp_data[i] = gxm_gpu_alloc(
            SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,
            GXM_DISP_STRIDE * GXM_DISP_H * 4u, 256u * 1024u,
            SCE_GXM_MEMORY_ATTRIB_RW, &g_gxm.disp_uid[i]);
        if (!g_gxm.disp_data[i]) return -5;
        memset(g_gxm.disp_data[i], 0, GXM_DISP_STRIDE * GXM_DISP_H * 4u);
        sceGxmColorSurfaceInit(
            &g_gxm.disp_surf[i],
            SCE_GXM_COLOR_FORMAT_U8U8U8U8_ABGR,
            SCE_GXM_COLOR_SURFACE_LINEAR,
            SCE_GXM_COLOR_SURFACE_SCALE_NONE,
            SCE_GXM_OUTPUT_REGISTER_SIZE_32BIT,
            GXM_DISP_W, GXM_DISP_H, GXM_DISP_STRIDE,
            g_gxm.disp_data[i]);
        sceGxmSyncObjectCreate(&g_gxm.disp_sync[i]);
    }
    g_gxm.back_idx = 0;
    g_gxm.front_idx = GXM_DISP_BUFS - 1;

    /* Depth/stencil surface in CDRAM (S8D24, 960x544 aligned to 32x32 tiles) */
    uint32_t ds_w = GXM_ALIGN(GXM_DISP_W, SCE_GXM_TILE_SIZEX);
    uint32_t ds_h = GXM_ALIGN(GXM_DISP_H, SCE_GXM_TILE_SIZEY);
    g_gxm.depth_data = gxm_gpu_alloc(
        SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,
        ds_w * ds_h * 4u, 256u * 1024u,
        SCE_GXM_MEMORY_ATTRIB_RW, &g_gxm.depth_uid);
    if (!g_gxm.depth_data) return -6;
    sceGxmDepthStencilSurfaceInit(
        &g_gxm.depth_surf,
        SCE_GXM_DEPTH_STENCIL_FORMAT_S8D24,
        SCE_GXM_DEPTH_STENCIL_SURFACE_TILED,
        ds_w, g_gxm.depth_data, NULL);
    sceGxmDepthStencilSurfaceSetBackgroundDepth(&g_gxm.depth_surf, 1.0f);

    /* Shader patcher */
    uint32_t pb_sz = 256u * 1024u, pv_sz = 64u * 1024u, pf_sz = 64u * 1024u;
    unsigned int pv_off = 0, pf_off = 0;
    void *pb_mem = gxm_gpu_alloc(SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, pb_sz, 4096u, SCE_GXM_MEMORY_ATTRIB_RW, &g_gxm.patcher_buf_uid);
    void *pv_mem = gxm_vertex_usse_alloc(pv_sz, &g_gxm.patcher_v_uid, &pv_off);
    void *pf_mem = gxm_fragment_usse_alloc(pf_sz, &g_gxm.patcher_f_uid, &pf_off);
    if (!pb_mem || !pv_mem || !pf_mem) return -7;

    SceGxmShaderPatcherParams spp;
    memset(&spp, 0, sizeof(spp));
    spp.hostAllocCallback     = gxm_patcher_host_alloc;
    spp.hostFreeCallback      = gxm_patcher_host_free;
    spp.bufferMem             = pb_mem;
    spp.bufferMemSize         = pb_sz;
    spp.vertexUsseMem         = pv_mem;
    spp.vertexUsseMemSize     = pv_sz;
    spp.vertexUsseOffset      = pv_off;
    spp.fragmentUsseMem       = pf_mem;
    spp.fragmentUsseMemSize   = pf_sz;
    spp.fragmentUsseOffset    = pf_off;
    if (sceGxmShaderPatcherCreate(&spp, &g_gxm.patcher) < 0) return -8;

    const SceGxmProgram *p_clear_v     = (const SceGxmProgram *)clear_v_gxp;
    const SceGxmProgram *p_clear_f     = (const SceGxmProgram *)clear_f_gxp;
    const SceGxmProgram *p_ab_v        = (const SceGxmProgram *)alpha_blend_v_gxp;
    const SceGxmProgram *p_ab_f        = (const SceGxmProgram *)alpha_blend_f_gxp;
    const SceGxmProgram *p_ab_cutout_f = (const SceGxmProgram *)textured_alpha_none_f_gxp;
    if (sceGxmShaderPatcherRegisterProgram(g_gxm.patcher, p_clear_v,     &g_gxm.clear_vid) < 0)     return -9;
    if (sceGxmShaderPatcherRegisterProgram(g_gxm.patcher, p_clear_f,     &g_gxm.clear_fid) < 0)     return -10;
    if (sceGxmShaderPatcherRegisterProgram(g_gxm.patcher, p_ab_v,        &g_gxm.ab_vid) < 0)        return -11;
    if (sceGxmShaderPatcherRegisterProgram(g_gxm.patcher, p_ab_f,        &g_gxm.ab_fid) < 0)        return -12;
    if (sceGxmShaderPatcherRegisterProgram(g_gxm.patcher, p_ab_cutout_f, &g_gxm.ab_cutout_fid) < 0) return -12;

    /* Clear shader programs */
    {
        const SceGxmProgramParameter *pa = sceGxmProgramFindParameterByName(p_clear_v, "aPosition");
        g_gxm.u_clear_color = sceGxmProgramFindParameterByName(p_clear_f, "uClearColor");
        if (!pa || !g_gxm.u_clear_color) return -13;
        SceGxmVertexAttribute attr;
        attr.streamIndex    = 0;
        attr.offset         = 0;
        attr.format         = SCE_GXM_ATTRIBUTE_FORMAT_F32;
        attr.componentCount = 2;
        attr.regIndex       = sceGxmProgramParameterGetResourceIndex(pa);
        SceGxmVertexStream strm;
        strm.stride      = 8;
        strm.indexSource = SCE_GXM_INDEX_SOURCE_INDEX_16BIT;
        if (sceGxmShaderPatcherCreateVertexProgram(g_gxm.patcher, g_gxm.clear_vid, &attr, 1, &strm, 1, &g_gxm.clear_vp) < 0) return -14;
        if (sceGxmShaderPatcherCreateFragmentProgram(g_gxm.patcher, g_gxm.clear_fid,
                SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4, SCE_GXM_MULTISAMPLE_NONE, NULL, p_clear_v, &g_gxm.clear_fp) < 0) return -15;
    }

    /* Main 4D clip-space textured+lit shader programs (opaque + alpha-blended) */
    {
        const SceGxmProgramParameter *pp = sceGxmProgramFindParameterByName(p_ab_v, "aPosition");
        const SceGxmProgramParameter *pt = sceGxmProgramFindParameterByName(p_ab_v, "aTexcoord");
        const SceGxmProgramParameter *pc = sceGxmProgramFindParameterByName(p_ab_v, "aColor");
        g_gxm.u_ab_wvp = sceGxmProgramFindParameterByName(p_ab_v, "wvp");
        if (!pp || !pt || !pc || !g_gxm.u_ab_wvp) return -16;

        SceGxmVertexAttribute attrs[3];
        attrs[0].streamIndex    = 0;
        attrs[0].offset         = 0;
        attrs[0].format         = SCE_GXM_ATTRIBUTE_FORMAT_F32;
        attrs[0].componentCount = 4;
        attrs[0].regIndex       = sceGxmProgramParameterGetResourceIndex(pp);

        attrs[1].streamIndex    = 0;
        attrs[1].offset         = 16;
        attrs[1].format         = SCE_GXM_ATTRIBUTE_FORMAT_F32;
        attrs[1].componentCount = 2;
        attrs[1].regIndex       = sceGxmProgramParameterGetResourceIndex(pt);

        attrs[2].streamIndex    = 0;
        attrs[2].offset         = 24;
        attrs[2].format         = SCE_GXM_ATTRIBUTE_FORMAT_U8N;
        attrs[2].componentCount = 4;
        attrs[2].regIndex       = sceGxmProgramParameterGetResourceIndex(pc);

        SceGxmVertexStream strm;
        strm.stride      = sizeof(GxmVert);
        strm.indexSource = SCE_GXM_INDEX_SOURCE_INDEX_16BIT;

        if (sceGxmShaderPatcherCreateVertexProgram(g_gxm.patcher, g_gxm.ab_vid, attrs, 3, &strm, 1, &g_gxm.ab_vp) < 0) return -17;
        if (sceGxmShaderPatcherCreateFragmentProgram(g_gxm.patcher, g_gxm.ab_fid,
                SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4, SCE_GXM_MULTISAMPLE_NONE, NULL, p_ab_v, &g_gxm.ab_fp_opaque) < 0) return -18;
        if (sceGxmShaderPatcherCreateFragmentProgram(g_gxm.patcher, g_gxm.ab_cutout_fid,
                SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4, SCE_GXM_MULTISAMPLE_NONE, NULL, p_ab_v, &g_gxm.ab_fp_cutout) < 0) {
            g_gxm.ab_fp_cutout = g_gxm.ab_fp_opaque;
        }

        SceGxmBlendInfo bi;
        memset(&bi, 0, sizeof(bi));
        bi.colorMask = SCE_GXM_COLOR_MASK_ALL;
        bi.colorFunc = SCE_GXM_BLEND_FUNC_ADD;
        bi.alphaFunc = SCE_GXM_BLEND_FUNC_ADD;
        bi.colorSrc  = SCE_GXM_BLEND_FACTOR_SRC_ALPHA;
        bi.colorDst  = SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        bi.alphaSrc  = SCE_GXM_BLEND_FACTOR_ONE;
        bi.alphaDst  = SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        if (sceGxmShaderPatcherCreateFragmentProgram(g_gxm.patcher, g_gxm.ab_fid,
                SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4, SCE_GXM_MULTISAMPLE_NONE, &bi, p_ab_v, &g_gxm.ab_fp_blend) < 0) return -19;
    }

    /* Fullscreen clear quad vertices + triple-buffered vertex rings + shared U16 index buffer
     * CRITICAL ON REAL PS VITA HARDWARE: Use USER_RW_UNCACHE (write-combined) and USER_CDRAM_RW
     * so ARM Cortex-A9 L1/L2 write-back cache NEVER holds stale vertices/textures unseen by SGX543! */
    g_gxm.clear_verts = (float *)gxm_gpu_alloc(SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, 4096u, 4096u, SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.clear_v_uid);
    if (!g_gxm.clear_verts) return -20;
    g_gxm.clear_verts[0] = -1.0f; g_gxm.clear_verts[1] = -1.0f;
    g_gxm.clear_verts[2] =  1.0f; g_gxm.clear_verts[3] = -1.0f;
    g_gxm.clear_verts[4] = -1.0f; g_gxm.clear_verts[5] =  1.0f;
    g_gxm.clear_verts[6] =  1.0f; g_gxm.clear_verts[7] =  1.0f;

    for (int i = 0; i < GXM_DISP_BUFS; i++) {
        g_gxm.vbuf[i] = (GxmVert *)gxm_gpu_alloc(
            SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE,
            GXM_MAX_VERTS_FRAME * (uint32_t)sizeof(GxmVert), 4096u,
            SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.vbuf_uid[i]);
        if (!g_gxm.vbuf[i]) return -21;
    }
    g_gxm.ibuf = (uint16_t *)gxm_gpu_alloc(
        SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE,
        GXM_MAX_VERTS_FRAME * sizeof(uint16_t), 4096u,
        SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.ibuf_uid);
    if (!g_gxm.ibuf) return -22;
    for (uint32_t i = 0; i < GXM_MAX_VERTS_FRAME; i++) g_gxm.ibuf[i] = (uint16_t)i;

    /* DS 3D swizzled texture cache pool (16 MiB in dedicated CDRAM VRAM — fastest SGX sampling + coherent!) */
    g_gxm.tex_pool = (uint8_t *)gxm_gpu_alloc(
        SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, GXM_TEX_POOL_BYTES, 256u * 1024u,
        SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.tex_pool_uid);
    if (!g_gxm.tex_pool) {
        g_gxm.tex_pool = (uint8_t *)gxm_gpu_alloc(
            SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, GXM_TEX_POOL_BYTES, 4096u,
            SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.tex_pool_uid);
    }
    if (!g_gxm.tex_pool) return -23;

    /* Dynamic 2D texture pool (6 MiB write-combined uncached RAM — zero cache coherency bugs!) */
    g_gxm.dyn2d_pool = (uint8_t *)gxm_gpu_alloc(
        SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, GXM_2D_POOL_BYTES, 4096u,
        SCE_GXM_MEMORY_ATTRIB_READ, &g_gxm.dyn2d_pool_uid);
    if (!g_gxm.dyn2d_pool) return -24;

    uint32_t off = 0;
    /* 8x8 white texture (16 KiB aligned so Apple Silicon / Vita3K page protection never aliases adjacent textures!) */
    g_gxm.white_px = (uint32_t *)(g_gxm.dyn2d_pool + off);
    off += GXM_ALIGN(8u * 8u * 4u, GXM_TEX_PAGE_ALIGN);
    for (int i = 0; i < 64; i++) g_gxm.white_px[i] = 0xffffffffu;
    sceGxmTextureInitLinear(&g_gxm.white_tex, g_gxm.white_px, SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 8, 8, 0);
    sceGxmTextureSetMinFilter(&g_gxm.white_tex, SCE_GXM_TEXTURE_FILTER_POINT);
    sceGxmTextureSetMagFilter(&g_gxm.white_tex, SCE_GXM_TEXTURE_FILTER_POINT);

    /* 128x64 bitmap font atlas */
    g_gxm.font_px = (uint32_t *)(g_gxm.dyn2d_pool + off);
    off += GXM_ALIGN(128u * 64u * 4u, GXM_TEX_PAGE_ALIGN);
    gxm_build_font_atlas(g_gxm.font_px, font5x7);
    sceGxmTextureInitLinear(&g_gxm.font_tex, g_gxm.font_px, SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 128, 64, 0);
    sceGxmTextureSetMinFilter(&g_gxm.font_tex, SCE_GXM_TEXTURE_FILTER_POINT);
    sceGxmTextureSetMagFilter(&g_gxm.font_tex, SCE_GXM_TEXTURE_FILTER_POINT);
    sceGxmTextureSetUAddrMode(&g_gxm.font_tex, SCE_GXM_TEXTURE_ADDR_CLAMP);
    sceGxmTextureSetVAddrMode(&g_gxm.font_tex, SCE_GXM_TEXTURE_ADDR_CLAMP);

    /* Triple-buffered 2D textures: bg (344x192), e0_beh, e0_frt, e1, shop_m, shop_f (256x192) */
    for (int i = 0; i < GXM_DISP_BUFS; i++) {
        g_gxm.bg_px[i] = (uint32_t *)(g_gxm.dyn2d_pool + off);
        off += GXM_ALIGN(344u * 192u * 4u, GXM_TEX_PAGE_ALIGN);
        sceGxmTextureInitLinear(&g_gxm.bg_tex[i], g_gxm.bg_px[i], SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 344, 192, 0);
        sceGxmTextureSetMinFilter(&g_gxm.bg_tex[i], SCE_GXM_TEXTURE_FILTER_LINEAR);
        sceGxmTextureSetMagFilter(&g_gxm.bg_tex[i], SCE_GXM_TEXTURE_FILTER_LINEAR);
        sceGxmTextureSetUAddrMode(&g_gxm.bg_tex[i], SCE_GXM_TEXTURE_ADDR_CLAMP);
        sceGxmTextureSetVAddrMode(&g_gxm.bg_tex[i], SCE_GXM_TEXTURE_ADDR_CLAMP);

        SceGxmTexture *tlist[5] = { &g_gxm.e0_beh_tex[i], &g_gxm.e0_frt_tex[i], &g_gxm.e1_tex[i], &g_gxm.shop_m_tex[i], &g_gxm.shop_f_tex[i] };
        uint32_t     **plist[5] = { &g_gxm.e0_beh_px[i],  &g_gxm.e0_frt_px[i],  &g_gxm.e1_px[i],  &g_gxm.shop_m_px[i],  &g_gxm.shop_f_px[i] };
        for (int k = 0; k < 5; k++) {
            *plist[k] = (uint32_t *)(g_gxm.dyn2d_pool + off);
            off += GXM_ALIGN(256u * 192u * 4u, GXM_TEX_PAGE_ALIGN);
            memset(*plist[k], 0, 256u * 192u * 4u);
            sceGxmTextureInitLinear(tlist[k], *plist[k], SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 256, 192, 0);
            sceGxmTextureSetMinFilter(tlist[k], SCE_GXM_TEXTURE_FILTER_POINT);
            sceGxmTextureSetMagFilter(tlist[k], SCE_GXM_TEXTURE_FILTER_POINT);
            sceGxmTextureSetUAddrMode(tlist[k], SCE_GXM_TEXTURE_ADDR_CLAMP);
            sceGxmTextureSetVAddrMode(tlist[k], SCE_GXM_TEXTURE_ADDR_CLAMP);
        }
    }

    /* Runtime ROM-decoded 16x16 menu icon strip (432x16), 24x24 action icons (1536x24 x2), & race art (256x116 x3) */
    g_gxm.menu_icons_px = (uint32_t *)(g_gxm.dyn2d_pool + off);
    off += GXM_ALIGN(432u * 16u * 4u, GXM_TEX_PAGE_ALIGN);
    memset(g_gxm.menu_icons_px, 0, 432u * 16u * 4u);
    sceGxmTextureInitLinear(&g_gxm.menu_icons_tex, g_gxm.menu_icons_px, SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 432, 16, 0);
    sceGxmTextureSetMinFilter(&g_gxm.menu_icons_tex, SCE_GXM_TEXTURE_FILTER_POINT);
    sceGxmTextureSetMagFilter(&g_gxm.menu_icons_tex, SCE_GXM_TEXTURE_FILTER_POINT);
    sceGxmTextureSetUAddrMode(&g_gxm.menu_icons_tex, SCE_GXM_TEXTURE_ADDR_CLAMP);
    sceGxmTextureSetVAddrMode(&g_gxm.menu_icons_tex, SCE_GXM_TEXTURE_ADDR_CLAMP);

    for (int b = 0; b < 2; b++) {
        g_gxm.act_icons_px[b] = (uint32_t *)(g_gxm.dyn2d_pool + off);
        off += GXM_ALIGN(1536u * 24u * 4u, GXM_TEX_PAGE_ALIGN);
        memset(g_gxm.act_icons_px[b], 0, 1536u * 24u * 4u);
        sceGxmTextureInitLinear(&g_gxm.act_icons_tex[b], g_gxm.act_icons_px[b], SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 1536, 24, 0);
        sceGxmTextureSetMinFilter(&g_gxm.act_icons_tex[b], SCE_GXM_TEXTURE_FILTER_POINT);
        sceGxmTextureSetMagFilter(&g_gxm.act_icons_tex[b], SCE_GXM_TEXTURE_FILTER_POINT);
        sceGxmTextureSetUAddrMode(&g_gxm.act_icons_tex[b], SCE_GXM_TEXTURE_ADDR_CLAMP);
        sceGxmTextureSetVAddrMode(&g_gxm.act_icons_tex[b], SCE_GXM_TEXTURE_ADDR_CLAMP);
    }

    for (int r = 0; r < 3; r++) {
        g_gxm.race_art_px[r] = (uint32_t *)(g_gxm.dyn2d_pool + off);
        off += GXM_ALIGN(256u * 116u * 4u, GXM_TEX_PAGE_ALIGN);
        memset(g_gxm.race_art_px[r], 0, 256u * 116u * 4u);
        sceGxmTextureInitLinear(&g_gxm.race_art_tex[r], g_gxm.race_art_px[r], SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, 256, 116, 0);
        sceGxmTextureSetMinFilter(&g_gxm.race_art_tex[r], SCE_GXM_TEXTURE_FILTER_LINEAR);
        sceGxmTextureSetMagFilter(&g_gxm.race_art_tex[r], SCE_GXM_TEXTURE_FILTER_LINEAR);
        sceGxmTextureSetUAddrMode(&g_gxm.race_art_tex[r], SCE_GXM_TEXTURE_ADDR_CLAMP);
        sceGxmTextureSetVAddrMode(&g_gxm.race_art_tex[r], SCE_GXM_TEXTURE_ADDR_CLAMP);
    }

    g_gxm.inited = 1;
    return 0;
}

/* ---- DS Texture Cache (decodes DS VRAM texture -> ABGR8888 SceGxmTexture once per unique VRAM state) ---- */
static uint32_t gxm_hash_ds_tex(const GxTexCtx *ctx) {
    uint32_t h = 2166136261u;
    uint32_t total_px = (uint32_t)(ctx->tw * ctx->th);
    uint32_t byte_len = total_px;
    if (ctx->fmt == 2) byte_len = total_px >> 2;
    else if (ctx->fmt == 3) byte_len = total_px >> 1;
    else if (ctx->fmt == 5) byte_len = total_px >> 2;
    else if (ctx->fmt == 7) byte_len = total_px << 1;
    uint32_t step = (byte_len > 256u) ? (byte_len >> 7) : 4u;
    if (step < 4u) step = 4u;
    for (uint32_t o = 0; o < byte_len; o += step) {
        h = (h ^ gx_ctx_tex_u32(ctx, ctx->vram_off + o)) * 16777619u;
    }
    if (ctx->fmt == 5) {
        uint32_t num_blks = total_px >> 4;
        uint32_t bstep = (num_blks > 64u) ? (num_blks >> 6) : 1u;
        if (bstep < 1u) bstep = 1u;
        for (uint32_t bi = 0; bi < num_blks; bi += bstep) {
            uint32_t tex_addr = ctx->vram_off + bi * 4u;
            uint32_t pal_idx_addr = 0x20000u + ((tex_addr & 0x1ffffu) >> 1);
            if (tex_addr >= 0x40000u) pal_idx_addr += 0x10000u;
            uint16_t pinfo = gx_ctx_tex_u16(ctx, pal_idx_addr);
            h = (h ^ (uint32_t)pinfo) * 16777619u;
            uint32_t poffs = ctx->pbase + (uint32_t)(pinfo & 0x3fffu) * 4u;
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, poffs + 0u)) * 16777619u;
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, poffs + 2u)) * 16777619u;
        }
    } else if (ctx->fmt != 7) {
        uint32_t plen = (ctx->fmt == 4) ? 512u : ((ctx->fmt == 1) ? 64u : 32u);
        for (uint32_t o = 0; o < plen; o += 2u) {
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, ctx->pbase + o)) * 16777619u;
        }
    }
    return h;
}

static inline uint32_t gxm_argb_to_abgr(uint32_t p) {
    return (p & 0xff00ff00u) | ((p & 0xffu) << 16) | ((p >> 16) & 0xffu);
}

static inline uint32_t gxm_tex_lut_hash(uint32_t texparam, uint32_t pltt_base) {
    uint32_t h = texparam ^ (pltt_base * 2654435761u);
    h ^= h >> 16;
    return h & (GXM_TEX_LUT_SIZE - 1u);
}

static int gxm_get_or_upload_ds_tex(const uint8_t *ram, uint32_t texparam, uint32_t pltt_base,
                                    uint8_t *has_holes_out, uint8_t *has_semi_out) {
    uint32_t fmt = (texparam >> 26) & 7u;
    if (fmt == 0) {
        *has_holes_out = 0; *has_semi_out = 0;
        return -1;
    }
    if (g_gxm.last_tex_slot >= 0 && g_gxm.last_texparam == texparam && g_gxm.last_pltt_base == pltt_base) {
        GxmTexEntry *e = &g_gxm.tex_cache[g_gxm.last_tex_slot];
        if (e->used && e->last_frame == g_gxm.tex_frame_id) {
            *has_holes_out = e->has_alpha_holes;
            *has_semi_out  = e->has_semi_alpha;
            return g_gxm.last_tex_slot;
        }
    }

    /* Fast O(1) LUT probe: if already verified in this frame, skip VRAM hashing completely! */
    uint32_t lut_i = gxm_tex_lut_hash(texparam, pltt_base);
    int matched_slot = -1;
    int matched_lut_idx = -1;
    for (uint32_t probe = 0; probe < GXM_TEX_LUT_SIZE; probe++) {
        uint32_t idx_l = (lut_i + probe) & (GXM_TEX_LUT_SIZE - 1u);
        int16_t si = g_gxm.tex_lut[idx_l];
        if (si < 0) break;
        GxmTexEntry *e = &g_gxm.tex_cache[si];
        if (e->used && e->texparam == texparam && e->pltt_base == pltt_base) {
            if (e->last_frame == g_gxm.tex_frame_id) {
                g_gxm.last_texparam  = texparam;
                g_gxm.last_pltt_base = pltt_base;
                g_gxm.last_tex_slot  = si;
                *has_holes_out = e->has_alpha_holes;
                *has_semi_out  = e->has_semi_alpha;
                return si;
            }
            matched_slot = si;
            matched_lut_idx = (int)idx_l;
            break;
        }
    }

    GxTexCtx ctx;
    gx_prepare_tex_ctx(&ctx, ram, texparam, pltt_base);
    uint32_t hash = gxm_hash_ds_tex(&ctx);

    if (matched_slot >= 0) {
        GxmTexEntry *e = &g_gxm.tex_cache[matched_slot];
        if (e->hash == hash) {
            e->last_frame = g_gxm.tex_frame_id;
            g_gxm.last_texparam  = texparam;
            g_gxm.last_pltt_base = pltt_base;
            g_gxm.last_tex_slot  = matched_slot;
            *has_holes_out = e->has_alpha_holes;
            *has_semi_out  = e->has_semi_alpha;
            return matched_slot;
        }
    }

    /* Decode texture linearly into scratch buffer, then write Morton-swizzled sequentially into CDRAM!
     * Swizzled layout is REQUIRED on real PS Vita SGX543 hardware for REPEAT and MIRROR addressing modes. */
    static uint32_t s_tex_linear[512u * 512u];
    uint32_t npix = (uint32_t)(ctx.tw * ctx.th);
    uint32_t bytes = npix * 4u;
    if (npix == 0u || npix > 512u * 512u) { *has_holes_out = 0; *has_semi_out = 0; return -1; }
    int free_slot = (g_gxm.tex_used_cnt < GXM_TEX_CACHE_SLOTS) ? g_gxm.tex_used_cnt : -1;
    if (free_slot < 0 || GXM_ALIGN(g_gxm.tex_pool_used, GXM_TEX_PAGE_ALIGN) + bytes > GXM_TEX_POOL_BYTES) {
        /* Avoid wiping tex_cache mid-frame (would break earlier batches in the same frame):
         * flag a clean inter-frame flush on next swap_buffers and fallback to untextured for this frame only. */
        g_gxm.need_tex_flush = 1;
        *has_holes_out = 0; *has_semi_out = 0;
        return -1;
    }
    if (matched_slot >= 0) {
        /* Same (texparam, pltt_base) with updated VRAM bytes: reuse slot & allocate fresh GPU page so in-flight frame is untouched */
        free_slot = matched_slot;
        (void)matched_lut_idx;
    } else {
        g_gxm.tex_used_cnt = free_slot + 1;
        for (uint32_t probe = 0; probe < GXM_TEX_LUT_SIZE; probe++) {
            uint32_t idx_l = (lut_i + probe) & (GXM_TEX_LUT_SIZE - 1u);
            if (g_gxm.tex_lut[idx_l] < 0) { g_gxm.tex_lut[idx_l] = (int16_t)free_slot; break; }
        }
    }

    uint32_t pool_off = GXM_ALIGN(g_gxm.tex_pool_used, GXM_TEX_PAGE_ALIGN);
    g_gxm.tex_pool_used = pool_off + bytes;
    if (g_gxm.tex_used_cnt > (GXM_TEX_CACHE_SLOTS - 64) || g_gxm.tex_pool_used > (GXM_TEX_POOL_BYTES - 2u * 1024u * 1024u)) {
        g_gxm.need_tex_flush = 1;
    }
    uint32_t *dst = (uint32_t *)(g_gxm.tex_pool + pool_off);
    uint8_t has_holes = 0, has_semi = 0;
    uint64_t hole_cell_mask = 0ULL;
    uint64_t semi_cell_mask = 0ULL;

    int tw = ctx.tw, th = ctx.th;
    uint32_t cx_sh = 0, cy_sh = 0;
    while ((8 << cx_sh) < tw) cx_sh++;
    while ((8 << cy_sh) < th) cy_sh++;
    for (int ty = 0; ty < th; ty++) {
        uint32_t *row = s_tex_linear + ty * tw;
        uint32_t cy_bit_row = (uint32_t)(ty >> cy_sh) * 8u;
        for (int tx = 0; tx < tw; tx++) {
            uint32_t idx = (uint32_t)(ty * tw + tx);
            uint32_t argb = 0xffffffffu;
            switch (ctx.fmt) {
            case 1: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + idx);
                uint32_t a3 = (b >> 5) & 7u;
                uint8_t a = (uint8_t)((a3 << 5) | (a3 << 2) | (a3 >> 1));
                argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + (b & 31u) * 2u), a);
                break;
            }
            case 2: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + (idx >> 2));
                uint32_t ci = (b >> ((idx & 3u) * 2u)) & 3u;
                argb = (ci == 0 && ctx.col0_trans) ? 0u : gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + ci * 2u), 255);
                break;
            }
            case 3: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + (idx >> 1));
                uint32_t ci = (idx & 1u) ? (b >> 4) : (b & 15u);
                argb = (ci == 0 && ctx.col0_trans) ? 0u : gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + ci * 2u), 255);
                break;
            }
            case 4: {
                uint8_t ci = gx_ctx_tex_u8(&ctx, ctx.vram_off + idx);
                argb = (ci == 0 && ctx.col0_trans) ? 0u : gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + (uint32_t)ci * 2u), 255);
                break;
            }
            case 5: {
                int bx = tx >> 2, by = ty >> 2, lx = tx & 3, ly = ty & 3;
                uint32_t blk_idx = (uint32_t)(by * (tw >> 2) + bx);
                uint32_t tex_addr = ctx.vram_off + blk_idx * 4u;
                uint32_t texel_bits = gx_ctx_tex_u32(&ctx, tex_addr);
                uint32_t code = (texel_bits >> ((ly * 4 + lx) * 2)) & 3u;
                uint32_t pal_idx_addr = 0x20000u + ((tex_addr & 0x1ffffu) >> 1);
                if (tex_addr >= 0x40000u) pal_idx_addr += 0x10000u;
                uint16_t pinfo = gx_ctx_tex_u16(&ctx, pal_idx_addr);
                uint32_t pmode = (pinfo >> 14) & 3u;
                uint32_t poffs = ctx.pbase + (uint32_t)(pinfo & 0x3fffu) * 4u;
                if (code == 0) argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + 0), 255);
                else if (code == 1) argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + 2), 255);
                else if (pmode == 0) argb = (code == 2) ? gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + 4), 255) : 0u;
                else if (pmode == 1) {
                    if (code == 2) {
                        uint16_t c0 = gx_ctx_pltt_u16(&ctx, poffs + 0);
                        uint16_t c1 = gx_ctx_pltt_u16(&ctx, poffs + 2);
                        uint32_t r5 = ((c0 & 31u) + (c1 & 31u)) >> 1;
                        uint32_t g5 = (((c0 >> 5) & 31u) + ((c1 >> 5) & 31u)) >> 1;
                        uint32_t b5 = (((c0 >> 10) & 31u) + ((c1 >> 10) & 31u)) >> 1;
                        argb = 0xff000000u | (((r5 << 3) | (r5 >> 2)) << 16) | (((g5 << 3) | (g5 >> 2)) << 8) | ((b5 << 3) | (b5 >> 2));
                    } else argb = 0u;
                } else if (pmode == 2) {
                    argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + code * 2u), 255);
                } else {
                    uint16_t c0 = gx_ctx_pltt_u16(&ctx, poffs + 0);
                    uint16_t c1 = gx_ctx_pltt_u16(&ctx, poffs + 2);
                    uint32_t w0 = (code == 2) ? 5u : 3u, w1 = (code == 2) ? 3u : 5u;
                    uint32_t r5 = ((c0 & 31u) * w0 + (c1 & 31u) * w1) >> 3;
                    uint32_t g5 = (((c0 >> 5) & 31u) * w0 + ((c1 >> 5) & 31u) * w1) >> 3;
                    uint32_t b5 = (((c0 >> 10) & 31u) * w0 + ((c1 >> 10) & 31u) * w1) >> 3;
                    argb = 0xff000000u | (((r5 << 3) | (r5 >> 2)) << 16) | (((g5 << 3) | (g5 >> 2)) << 8) | ((b5 << 3) | (b5 >> 2));
                }
                break;
            }
            case 6: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + idx);
                uint32_t a5 = (b >> 3) & 31u;
                uint8_t a = (uint8_t)((a5 << 3) | (a5 >> 2));
                argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + (b & 7u) * 2u), a);
                break;
            }
            case 7: {
                uint16_t c = gx_ctx_tex_u16(&ctx, ctx.vram_off + idx * 2u);
                argb = (c & 0x8000u) ? gx_bgr555_to_argb(c, 255) : 0u;
                break;
            }
            }
            uint32_t a = argb >> 24;
            if (a < 250u) {
                uint64_t cbit = 1ULL << (cy_bit_row + (uint32_t)(tx >> cx_sh));
                if (a == 0u) {
                    has_holes = 1;
                    hole_cell_mask |= cbit;
                } else {
                    has_semi = 1;
                    semi_cell_mask |= cbit;
                }
            }
            row[tx] = gxm_argb_to_abgr(argb);
        }
    }

    /* Sequential SGX543 Morton-swizzled store into write-combined CDRAM (Y=even bits, X=odd bits!) */
    {
        uint32_t min_d = (uint32_t)(tw < th ? tw : th);
        uint32_t k = 0;
        while ((1u << k) < min_d) k++;
        uint32_t mask = min_d - 1u;
        uint32_t sh2 = k * 2u;
        int w_ge_h = (tw >= th);
        for (uint32_t i = 0; i < npix; i++) {
            uint32_t cy = i & 0x55555555u;
            cy = (cy ^ (cy >> 1)) & 0x33333333u;
            cy = (cy ^ (cy >> 2)) & 0x0f0f0f0fu;
            cy = (cy ^ (cy >> 4)) & 0x00ff00ffu;
            cy = (cy ^ (cy >> 8)) & mask;
            uint32_t cx = (i >> 1) & 0x55555555u;
            cx = (cx ^ (cx >> 1)) & 0x33333333u;
            cx = (cx ^ (cx >> 2)) & 0x0f0f0f0fu;
            cx = (cx ^ (cx >> 4)) & 0x00ff00ffu;
            cx = (cx ^ (cx >> 8)) & mask;
            uint32_t up = (i >> sh2) << k;
            if (w_ge_h) cx |= up; else cy |= up;
            dst[i] = s_tex_linear[cy * (uint32_t)tw + cx];
        }
    }

    GxmTexEntry *e = &g_gxm.tex_cache[free_slot];
    e->used            = 1;
    e->texparam        = texparam;
    e->pltt_base       = pltt_base;
    e->hash            = hash;
    e->last_frame      = g_gxm.tex_frame_id;
    e->tw              = tw;
    e->th              = th;
    e->inv_tw          = 1.0f / (float)tw;
    e->inv_th          = 1.0f / (float)th;
    e->has_alpha_holes = has_holes;
    e->has_semi_alpha  = has_semi;
    e->rep_s           = (uint8_t)ctx.rep_s;
    e->rep_t           = (uint8_t)ctx.rep_t;
    e->hole_cell_mask  = hole_cell_mask;
    e->semi_cell_mask  = semi_cell_mask;
    e->pool_off        = pool_off;

    sceGxmTextureInitSwizzled(&e->tex, dst, SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR, (uint32_t)tw, (uint32_t)th, 0);
    sceGxmTextureSetMinFilter(&e->tex, SCE_GXM_TEXTURE_FILTER_POINT);
    sceGxmTextureSetMagFilter(&e->tex, SCE_GXM_TEXTURE_FILTER_POINT);
    SceGxmTextureAddrMode um = !ctx.rep_s ? SCE_GXM_TEXTURE_ADDR_CLAMP
                             : (ctx.flip_s ? SCE_GXM_TEXTURE_ADDR_MIRROR : SCE_GXM_TEXTURE_ADDR_REPEAT);
    SceGxmTextureAddrMode vm = !ctx.rep_t ? SCE_GXM_TEXTURE_ADDR_CLAMP
                             : (ctx.flip_t ? SCE_GXM_TEXTURE_ADDR_MIRROR : SCE_GXM_TEXTURE_ADDR_REPEAT);
    sceGxmTextureSetUAddrMode(&e->tex, um);
    sceGxmTextureSetVAddrMode(&e->tex, vm);

    g_gxm.last_texparam  = texparam;
    g_gxm.last_pltt_base = pltt_base;
    g_gxm.last_tex_slot  = free_slot;
    g_gxm.dbg_tex_uploads++;
    *has_holes_out = has_holes;
    *has_semi_out  = has_semi;
    return free_slot;
}

/* ---- psz_gx3d.h Hardware Backend Hooks ---- */
static inline uint32_t gxm_pack_rgba_f(float r, float g, float b, uint32_t a) {
    if (r < 0.0f) r = 0.0f; else if (r > 1.0f) r = 1.0f;
    if (g < 0.0f) g = 0.0f; else if (g > 1.0f) g = 1.0f;
    if (b < 0.0f) b = 0.0f; else if (b > 1.0f) b = 1.0f;
    uint32_t ri = (uint32_t)(r * 255.0f + 0.5f);
    uint32_t gi = (uint32_t)(g * 255.0f + 0.5f);
    uint32_t bi = (uint32_t)(b * 255.0f + 0.5f);
    return (a << 24) | (bi << 16) | (gi << 8) | ri;
}

static inline int gxm_tri_uv_touches_mask(const GxmTexEntry *e, uint64_t cell_mask,
                                          float u0, float v0, float u1, float v1, float u2, float v2) {
    if (cell_mask == 0ULL) return 0;
    if (cell_mask == ~0ULL) return 1;
    float umin = u0, umax = u0, vmin = v0, vmax = v0;
    if (u1 < umin) umin = u1; else if (u1 > umax) umax = u1;
    if (u2 < umin) umin = u2; else if (u2 > umax) umax = u2;
    if (v1 < vmin) vmin = v1; else if (v1 > vmax) vmax = v1;
    if (v2 < vmin) vmin = v2; else if (v2 > vmax) vmax = v2;

    int cx0 = 0, cx1 = 7, cy0 = 0, cy1 = 7;
    if (!e->rep_s) {
        if (umin < 0.0f) umin = 0.0f; else if (umin > 0.9999f) umin = 0.9999f;
        if (umax < 0.0f) umax = 0.0f; else if (umax > 0.9999f) umax = 0.9999f;
        cx0 = (int)(umin * 8.0f); cx1 = (int)(umax * 8.0f);
    } else if (umax - umin < 1.0f) {
        float fu = floorf(umin);
        if (fu == floorf(umax)) {
            cx0 = (int)((umin - fu) * 8.0f); cx1 = (int)((umax - fu) * 8.0f);
        }
    }
    if (!e->rep_t) {
        if (vmin < 0.0f) vmin = 0.0f; else if (vmin > 0.9999f) vmin = 0.9999f;
        if (vmax < 0.0f) vmax = 0.0f; else if (vmax > 0.9999f) vmax = 0.9999f;
        cy0 = (int)(vmin * 8.0f); cy1 = (int)(vmax * 8.0f);
    } else if (vmax - vmin < 1.0f) {
        float fv = floorf(vmin);
        if (fv == floorf(vmax)) {
            cy0 = (int)((vmin - fv) * 8.0f); cy1 = (int)((vmax - fv) * 8.0f);
        }
    }
    if (cx0 < 0) cx0 = 0; if (cx1 > 7) cx1 = 7;
    if (cy0 < 0) cy0 = 0; if (cy1 > 7) cy1 = 7;
    uint64_t xbits = ((1ULL << (cx1 - cx0 + 1)) - 1ULL) << cx0;
    for (int cy = cy0; cy <= cy1; cy++) {
        if (cell_mask & (xbits << (cy * 8))) return 1;
    }
    return 0;
}

static void psz_gx_hw_submit_tri(const uint8_t *ram, const GxVert *v0, const GxVert *v1, const GxVert *v2,
                                 uint32_t poly_attr, uint32_t texparam, uint32_t pltt_base,
                                 int vp_x0, int vp_y0, int vp_x1, int vp_y1, float scene_shift_x) {
    if (!g_gxm.inited) return;
    /* Safe inter-frame texture cache flush at the start of building a fresh 3D frame:
     * previous frame has already been presented and batches_front will be replaced at swap_buffers(). */
    if (g_gxm.need_tex_flush && g_gxm.build_v_cnt == 0u && g_gxm.build_t_cnt == 0u) {
        sceGxmFinish(g_gxm.ctx);
        memset(g_gxm.tex_cache, 0, sizeof(g_gxm.tex_cache));
        for (int i = 0; i < GXM_TEX_LUT_SIZE; i++) g_gxm.tex_lut[i] = -1;
        g_gxm.tex_pool_used  = 0;
        g_gxm.tex_used_cnt   = 0;
        g_gxm.last_tex_slot  = -2;
        g_gxm.need_tex_flush = 0;
    }
    if (g_gxm.build_v_cnt + 3u > GXM_MAX_3D_VERTS) return;

    /* Skip Nintendo DS invisible shadow-mask stencil volumes (poly_mode==3, poly_id==0) */
    uint32_t poly_mode = (poly_attr >> 4) & 3u;
    uint32_t poly_id   = (poly_attr >> 24) & 63u;
    if (poly_mode == 3u && poly_id == 0u) return;

    uint32_t poly_alpha5 = (poly_attr >> 16) & 31u;
    uint32_t poly_alpha  = (poly_alpha5 == 0) ? 255u : ((poly_alpha5 << 3) | (poly_alpha5 >> 2));
    uint8_t has_holes = 0, has_semi = 0;
    int tex_slot = gxm_get_or_upload_ds_tex(ram, texparam, pltt_base, &has_holes, &has_semi);

    float inv_tw = 1.0f, inv_th = 1.0f;
    if (tex_slot >= 0) {
        inv_tw = g_gxm.tex_cache[tex_slot].inv_tw;
        inv_th = g_gxm.tex_cache[tex_slot].inv_th;
    }

    float tu0 = (tex_slot >= 0) ? (v0->u * inv_tw) : 0.5f;
    float tv0 = (tex_slot >= 0) ? (v0->v * inv_th) : 0.5f;
    float tu1 = (tex_slot >= 0) ? (v1->u * inv_tw) : 0.5f;
    float tv1 = (tex_slot >= 0) ? (v1->v * inv_th) : 0.5f;
    float tu2 = (tex_slot >= 0) ? (v2->u * inv_tw) : 0.5f;
    float tv2 = (tex_slot >= 0) ? (v2->v * inv_th) : 0.5f;

    /* 3-pass hardware SGX543 classification:
     *  - pass_mode 0: opaque (Z-write ON, Blend OFF, ab_fp_opaque — early-Z HSR fast path)
     *  - pass_mode 2: alpha-cutout (Z-write ON, Blend OFF, ab_fp_cutout — `if (a < 0.5) discard;`)
     *                 keeps boardwalk planks (s02_1_hasib), fences, grass, capes in the hardware depth buffer
     *                 so Pass 1 translucent water & underwater geometry are strictly hardware Z-tested!
     *  - pass_mode 1: genuinely semi-transparent (poly_alpha < 250 or A3I5/A5I3 semi-alpha texels),
     *                 back-to-front sorted with Blend ON (ab_fp_blend). */
    uint8_t is_trans  = (poly_alpha < 250u) ? 1u : 0u;
    uint8_t is_cutout = 0u;
    if (!is_trans && tex_slot >= 0) {
        const GxmTexEntry *te = &g_gxm.tex_cache[tex_slot];
        if (has_semi && gxm_tri_uv_touches_mask(te, te->semi_cell_mask, tu0, tv0, tu1, tv1, tu2, tv2)) {
            is_trans = 1u;
        } else if (has_holes && gxm_tri_uv_touches_mask(te, te->hole_cell_mask, tu0, tv0, tu1, tv1, tu2, tv2)) {
            is_cutout = 1u;
        }
    }
    uint8_t pass_mode = is_trans ? 1u : (is_cutout ? 2u : 0u);
    /* Never write depth from blended Pass 1 quads (prevents transparent shadow/VFX corners from punching Z-holes) */
    uint8_t depth_write = is_trans ? 0u : 1u;
    /* Subtle clip-space Z bias for DS equal-depth decals (bit 14) and ground blob shadows (trans + bit 11)
     * so shadows never Z-fight or vanish against sloped 24-bit S8D24 terrain triangles! */
    int need_decal_bias = (((poly_attr >> 14) & 1u) != 0u) || (is_trans && (((poly_attr >> 11) & 1u) != 0u));

    /* Cached DS clip-space -> 16:9 widescreen GXM homogeneous clip-space transform (0 divisions per tri!) */
    int bw_i = (g_gx.base_w > 0) ? g_gx.base_w : 340;
    if (!g_gxm.vp_cache_valid || g_gxm.vp_c_x0 != vp_x0 || g_gxm.vp_c_y0 != vp_y0 ||
        g_gxm.vp_c_x1 != vp_x1 || g_gxm.vp_c_y1 != vp_y1 || g_gxm.vp_c_bw != bw_i ||
        g_gxm.vp_c_shift != scene_shift_x) {
        float bw = (float)bw_i;
        float inv_bw = 1.0f / bw;
        float x_off = (bw - 256.0f) * 0.5f;
        float vw = (float)(vp_x1 - vp_x0 + 1);
        float vh = (float)(vp_y1 - vp_y0 + 1);
        g_gxm.vp_ax = vw * inv_bw;
        g_gxm.vp_bx = (2.0f * (x_off + (float)vp_x0 + 0.5f * vw) * inv_bw - 1.0f) + 2.0f * scene_shift_x;
        g_gxm.vp_ay = vh * (1.0f / 192.0f);
        g_gxm.vp_by = 2.0f * ((float)vp_y0 + 0.5f * vh) * (1.0f / 192.0f) - 1.0f;
        g_gxm.vp_c_x0 = vp_x0; g_gxm.vp_c_y0 = vp_y0;
        g_gxm.vp_c_x1 = vp_x1; g_gxm.vp_c_y1 = vp_y1;
        g_gxm.vp_c_bw = bw_i;  g_gxm.vp_c_shift = scene_shift_x;
        g_gxm.vp_cache_valid = 1;
    }
    float ax = g_gxm.vp_ax, bx = g_gxm.vp_bx, ay = g_gxm.vp_ay, by = g_gxm.vp_by;

    const GxVert *vs[3] = { v0, v1, v2 };
    const float us[3] = { tu0, tu1, tu2 };
    const float vts[3] = { tv0, tv1, tv2 };
    GxmVert tv[3];
    for (int k = 0; k < 3; k++) {
        const GxVert *sv = vs[k];
        float oz = need_decal_bias ? (sv->z - 0.0006f * sv->w) : sv->z;
        float zlim = sv->w * 0.9999f;
        if (oz < -zlim) oz = -zlim;
        else if (oz > zlim) oz = zlim;
        tv[k].x = ax * sv->x + bx * sv->w;
        tv[k].y = ay * sv->y + by * sv->w;
        tv[k].z = oz;
        tv[k].w = sv->w;
        tv[k].u = us[k];
        tv[k].v = vts[k];
        tv[k].col = gxm_pack_rgba_f(sv->r, sv->g, sv->b, poly_alpha);
    }

    if (is_trans) {
        if (g_gxm.build_t_cnt < GXM_MAX_TRANS_TRIS) {
            GxmTransTri *tt = &g_gxm.trans_build[g_gxm.build_t_cnt++];
            tt->v[0] = tv[0]; tt->v[1] = tv[1]; tt->v[2] = tv[2];
            tt->tex_slot    = (int16_t)tex_slot;
            tt->depth_write = depth_write;
            tt->pad         = 0;
            /* Linear view-space depth sum (w0+w1+w2): eliminates hyperbolic near-plane z/w inversion
             * so huge Gurhacia Valley water quads always sort cleanly behind nearby characters & cutouts! */
            tt->depth_key   = tv[0].w + tv[1].w + tv[2].w;
        }
        return;
    }

    uint32_t vbase = g_gxm.build_v_cnt;
    GxmVert *out = g_gxm.tri_verts_build + vbase;
    out[0] = tv[0]; out[1] = tv[1]; out[2] = tv[2];
    g_gxm.build_v_cnt += 3u;

    if (g_gxm.build_b_cnt > 0) {
        GxmBatch *prev = &g_gxm.batches_build[g_gxm.build_b_cnt - 1];
        if (prev->tex_slot == tex_slot && prev->pass_mode == pass_mode &&
            prev->depth_write == 1u && prev->first_vert + prev->vert_count == vbase) {
            prev->vert_count += 3u;
            return;
        }
    }
    if (g_gxm.build_b_cnt < GXM_MAX_3D_BATCHES) {
        GxmBatch *b = &g_gxm.batches_build[g_gxm.build_b_cnt++];
        b->tex_slot    = tex_slot;
        b->pass_mode   = pass_mode;
        b->depth_write = 1u;
        b->pad         = 0;
        b->first_vert  = vbase;
        b->vert_count  = 3u;
    }
}

static void psz_gx_hw_swap_buffers(uint32_t clear_argb) {
    if (!g_gxm.inited) return;
    /* Copy Pass 0 opaque verts + batches */
    uint32_t fv = g_gxm.build_v_cnt;
    uint32_t fb = g_gxm.build_b_cnt;
    if (fv > 0) {
        memcpy(g_gxm.tri_verts_front, g_gxm.tri_verts_build, fv * sizeof(GxmVert));
    }
    if (fb > 0) {
        memcpy(g_gxm.batches_front, g_gxm.batches_build, fb * sizeof(GxmBatch));
    }

    /* Sort Pass 1 (cutout + translucent) triangles back-to-front via fast index Shellsort! */
    uint32_t tc = g_gxm.build_t_cnt;
    if (tc > 0) {
        static uint16_t s_ord[GXM_MAX_TRANS_TRIS];
        for (uint32_t i = 0; i < tc; i++) s_ord[i] = (uint16_t)i;
        for (uint32_t gap = tc >> 1; gap > 0; gap >>= 1) {
            for (uint32_t i = gap; i < tc; i++) {
                uint16_t idx = s_ord[i];
                float key = g_gxm.trans_build[idx].depth_key;
                uint32_t j = i;
                while (j >= gap && g_gxm.trans_build[s_ord[j - gap]].depth_key < key) {
                    s_ord[j] = s_ord[j - gap];
                    j -= gap;
                }
                s_ord[j] = idx;
            }
        }
        for (uint32_t i = 0; i < tc; i++) {
            if (fv + 3u > GXM_MAX_3D_VERTS) break;
            const GxmTransTri *tt = &g_gxm.trans_build[s_ord[i]];
            uint32_t vbase = fv;
            g_gxm.tri_verts_front[fv + 0] = tt->v[0];
            g_gxm.tri_verts_front[fv + 1] = tt->v[1];
            g_gxm.tri_verts_front[fv + 2] = tt->v[2];
            fv += 3u;
            if (fb > 0) {
                GxmBatch *prev = &g_gxm.batches_front[fb - 1];
                if (prev->pass_mode == 1u && prev->tex_slot == (int)tt->tex_slot &&
                    prev->depth_write == tt->depth_write && prev->first_vert + prev->vert_count == vbase) {
                    prev->vert_count += 3u;
                    continue;
                }
            }
            if (fb < GXM_MAX_3D_BATCHES) {
                GxmBatch *b = &g_gxm.batches_front[fb++];
                b->tex_slot    = (int)tt->tex_slot;
                b->pass_mode   = 1u;
                b->depth_write = tt->depth_write;
                b->pad         = 0;
                b->first_vert  = vbase;
                b->vert_count  = 3u;
            }
        }
    }

    g_gxm.front_v_cnt      = fv;
    g_gxm.front_b_cnt      = fb;
    g_gxm.front_clear_argb = clear_argb;
    g_gxm.build_v_cnt      = 0;
    g_gxm.build_b_cnt      = 0;
    g_gxm.build_t_cnt      = 0;
    g_gxm.tex_frame_id++;
    g_gxm.last_tex_slot    = -2;
}

/* ---- Scene Begin / 3D Draw / 2D Quad Batching / Scene End ---- */
static void gxm_set_wvp(const float m[16]) {
    void *ubuf = NULL;
    sceGxmReserveVertexDefaultUniformBuffer(g_gxm.ctx, &ubuf);
    sceGxmSetUniformDataF(ubuf, g_gxm.u_ab_wvp, 0, 16, m);
}

static void gxm_begin_frame(float cr, float cg, float cb, float ca) {
    g_gxm.vbuf_used    = 0;
    g_gxm.cur_2d_tex   = NULL;
    g_gxm.cur_2d_blend = -1;
    g_gxm.cur_2d_start = 0;
    g_gxm.cur_2d_count = 0;

    sceGxmBeginScene(
        g_gxm.ctx, 0, g_gxm.rt, NULL, NULL,
        g_gxm.disp_sync[g_gxm.back_idx],
        &g_gxm.disp_surf[g_gxm.back_idx],
        &g_gxm.depth_surf);

    sceGxmSetViewport(g_gxm.ctx,
                      (float)GXM_DISP_W * 0.5f,  (float)GXM_DISP_W * 0.5f,
                      (float)GXM_DISP_H * 0.5f, -(float)GXM_DISP_H * 0.5f,
                      0.5f, 0.5f);
    sceGxmSetCullMode(g_gxm.ctx, SCE_GXM_CULL_NONE);

    /* Clear color + depth (depth=1.0f from clear_v.cg returning float4(aPosition, 1, 1)) */
    sceGxmSetFrontDepthFunc(g_gxm.ctx, SCE_GXM_DEPTH_FUNC_ALWAYS);
    sceGxmSetBackDepthFunc(g_gxm.ctx, SCE_GXM_DEPTH_FUNC_ALWAYS);
    sceGxmSetFrontDepthWriteEnable(g_gxm.ctx, SCE_GXM_DEPTH_WRITE_ENABLED);
    sceGxmSetBackDepthWriteEnable(g_gxm.ctx, SCE_GXM_DEPTH_WRITE_ENABLED);
    sceGxmSetVertexProgram(g_gxm.ctx, g_gxm.clear_vp);
    sceGxmSetFragmentProgram(g_gxm.ctx, g_gxm.clear_fp);
    float cc[4] = { cr, cg, cb, ca };
    void *fbuf = NULL;
    sceGxmReserveFragmentDefaultUniformBuffer(g_gxm.ctx, &fbuf);
    sceGxmSetUniformDataF(fbuf, g_gxm.u_clear_color, 0, 4, cc);
    sceGxmSetVertexStream(g_gxm.ctx, 0, g_gxm.clear_verts);
    sceGxmDraw(g_gxm.ctx, SCE_GXM_PRIMITIVE_TRIANGLE_STRIP, SCE_GXM_INDEX_FORMAT_U16, g_gxm.ibuf, 4);
}

static void gxm_flush_2d(void) {
    if (g_gxm.cur_2d_count == 0 || !g_gxm.cur_2d_tex) return;
    static const float kIdent[16] = {
        1,0,0,0,  0,1,0,0,  0,0,1,0,  0,0,0,1
    };
    sceGxmSetFrontDepthFunc(g_gxm.ctx, SCE_GXM_DEPTH_FUNC_ALWAYS);
    sceGxmSetBackDepthFunc(g_gxm.ctx, SCE_GXM_DEPTH_FUNC_ALWAYS);
    sceGxmSetFrontDepthWriteEnable(g_gxm.ctx, SCE_GXM_DEPTH_WRITE_DISABLED);
    sceGxmSetBackDepthWriteEnable(g_gxm.ctx, SCE_GXM_DEPTH_WRITE_DISABLED);
    sceGxmSetVertexProgram(g_gxm.ctx, g_gxm.ab_vp);
    sceGxmSetFragmentProgram(g_gxm.ctx, g_gxm.cur_2d_blend ? g_gxm.ab_fp_blend : g_gxm.ab_fp_opaque);
    gxm_set_wvp(kIdent);
    sceGxmSetFragmentTexture(g_gxm.ctx, 0, g_gxm.cur_2d_tex);
    sceGxmSetVertexStream(g_gxm.ctx, 0, g_gxm.vbuf[g_gxm.back_idx]);
    sceGxmDraw(g_gxm.ctx, SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_INDEX_FORMAT_U16,
               g_gxm.ibuf + g_gxm.cur_2d_start, g_gxm.cur_2d_count);
    g_gxm.cur_2d_start += g_gxm.cur_2d_count;
    g_gxm.cur_2d_count = 0;
}

static void gxm_push_2d_quad(const SceGxmTexture *tex, int blend,
                             float dx, float dy, float dw, float dh,
                             float u0, float v0, float u1, float v1, uint32_t col) {
    if (dw <= 0.0f || dh <= 0.0f) return;
    if (g_gxm.vbuf_used + 6u > GXM_MAX_VERTS_FRAME) return;
    if (g_gxm.cur_2d_tex != tex || g_gxm.cur_2d_blend != blend) {
        gxm_flush_2d();
        g_gxm.cur_2d_tex   = tex;
        g_gxm.cur_2d_blend = blend;
        g_gxm.cur_2d_start = g_gxm.vbuf_used;
        g_gxm.cur_2d_count = 0;
    }
    float x0 = (dx * (2.0f / (float)GXM_DISP_W)) - 1.0f;
    float x1 = ((dx + dw) * (2.0f / (float)GXM_DISP_W)) - 1.0f;
    float y0 = 1.0f - (dy * (2.0f / (float)GXM_DISP_H));
    float y1 = 1.0f - ((dy + dh) * (2.0f / (float)GXM_DISP_H));

    GxmVert *v = g_gxm.vbuf[g_gxm.back_idx] + g_gxm.vbuf_used;
    v[0] = (GxmVert){ x0, y0, 0.0f, 1.0f, u0, v0, col };
    v[1] = (GxmVert){ x1, y0, 0.0f, 1.0f, u1, v0, col };
    v[2] = (GxmVert){ x0, y1, 0.0f, 1.0f, u0, v1, col };
    v[3] = (GxmVert){ x1, y0, 0.0f, 1.0f, u1, v0, col };
    v[4] = (GxmVert){ x1, y1, 0.0f, 1.0f, u1, v1, col };
    v[5] = (GxmVert){ x0, y1, 0.0f, 1.0f, u0, v1, col };
    g_gxm.vbuf_used    += 6u;
    g_gxm.cur_2d_count += 6u;
}

static void gxm_draw_3d_scene(float vp_xoff, float vp_xscale, float vp_yoff, float vp_yscale,
                              int clip_en, uint32_t cx0, uint32_t cy0, uint32_t cx1, uint32_t cy1) {
    gxm_flush_2d();
    if (g_gxm.front_v_cnt == 0 || g_gxm.front_b_cnt == 0) return;
    if (g_gxm.vbuf_used + g_gxm.front_v_cnt > GXM_MAX_VERTS_FRAME) return;

    static const float kIdent[16] = {
        1,0,0,0,  0,1,0,0,  0,0,1,0,  0,0,0,1
    };

    uint32_t base_v = g_gxm.vbuf_used;
    memcpy(g_gxm.vbuf[g_gxm.back_idx] + base_v, g_gxm.tri_verts_front, g_gxm.front_v_cnt * sizeof(GxmVert));
    g_gxm.vbuf_used += g_gxm.front_v_cnt;

    sceGxmSetViewport(g_gxm.ctx, vp_xoff, vp_xscale, vp_yoff, vp_yscale, 0.5f, 0.5f);
    if (clip_en) sceGxmSetRegionClip(g_gxm.ctx, SCE_GXM_REGION_CLIP_OUTSIDE, cx0, cy0, cx1, cy1);
    sceGxmSetVertexProgram(g_gxm.ctx, g_gxm.ab_vp);
    gxm_set_wvp(kIdent);
    sceGxmSetVertexStream(g_gxm.ctx, 0, g_gxm.vbuf[g_gxm.back_idx]);
    sceGxmSetFrontDepthFunc(g_gxm.ctx, SCE_GXM_DEPTH_FUNC_LESS_EQUAL);
    sceGxmSetBackDepthFunc(g_gxm.ctx, SCE_GXM_DEPTH_FUNC_LESS_EQUAL);

    /* Pass 0: Solid opaque polygons (Z-write ON, Blend OFF, early-Z HSR)
     * Pass 2: Binary alpha-cutout polygons (Z-write ON, Blend OFF, hardware `discard` for a < 0.5)
     * Pass 1: Back-to-front depth-sorted translucent polygons (Z-test ON, Blend ON) */
    static const int kPassOrder[3] = { 0, 2, 1 };
    for (int pi = 0; pi < 3; pi++) {
        int pass = kPassOrder[pi];
        SceGxmFragmentProgram *fp = (pass == 0) ? g_gxm.ab_fp_opaque
                                  : (pass == 2) ? g_gxm.ab_fp_cutout
                                                : g_gxm.ab_fp_blend;
        sceGxmSetFragmentProgram(g_gxm.ctx, fp);
        int last_dw = -1;
        for (uint32_t bi = 0; bi < g_gxm.front_b_cnt; bi++) {
            const GxmBatch *b = &g_gxm.batches_front[bi];
            if ((int)b->pass_mode != pass) continue;
            int dw = (pass != 1) ? 1 : (int)b->depth_write;
            if (dw != last_dw) {
                SceGxmDepthWriteMode m = dw ? SCE_GXM_DEPTH_WRITE_ENABLED : SCE_GXM_DEPTH_WRITE_DISABLED;
                sceGxmSetFrontDepthWriteEnable(g_gxm.ctx, m);
                sceGxmSetBackDepthWriteEnable(g_gxm.ctx, m);
                last_dw = dw;
            }
            const SceGxmTexture *t = (b->tex_slot >= 0 && b->tex_slot < GXM_TEX_CACHE_SLOTS && g_gxm.tex_cache[b->tex_slot].used)
                                   ? &g_gxm.tex_cache[b->tex_slot].tex : &g_gxm.white_tex;
            sceGxmSetFragmentTexture(g_gxm.ctx, 0, t);
            sceGxmDraw(g_gxm.ctx, SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_INDEX_FORMAT_U16,
                       g_gxm.ibuf + base_v + b->first_vert, b->vert_count);
        }
    }
    if (clip_en) sceGxmSetRegionClip(g_gxm.ctx, SCE_GXM_REGION_CLIP_NONE, 0, 0, GXM_DISP_W - 1, GXM_DISP_H - 1);
    sceGxmSetViewport(g_gxm.ctx,
                      (float)GXM_DISP_W * 0.5f,  (float)GXM_DISP_W * 0.5f,
                      (float)GXM_DISP_H * 0.5f, -(float)GXM_DISP_H * 0.5f,
                      0.5f, 0.5f);
    g_gxm.cur_2d_tex   = NULL;
    g_gxm.cur_2d_blend = -1;
}

static void gxm_end_frame_ex(int sync_surface) {
    gxm_flush_2d();
    SceGxmNotification notif;
    const SceGxmNotification *fnotif = NULL;
    if (sync_surface) {
        volatile unsigned int *nr = sceGxmGetNotificationRegion();
        if (nr) {
            notif.address = nr;
            notif.value   = ++g_gxm.notif_seq;
            fnotif = &notif;
        }
    }
    sceGxmEndScene(g_gxm.ctx, NULL, fnotif);
    sceGxmPadHeartbeat(&g_gxm.disp_surf[g_gxm.back_idx], g_gxm.disp_sync[g_gxm.back_idx]);

    GxmDisplayCbData cb;
    cb.address = g_gxm.disp_data[g_gxm.back_idx];
    sceGxmDisplayQueueAddEntry(
        g_gxm.disp_sync[g_gxm.front_idx],
        g_gxm.disp_sync[g_gxm.back_idx],
        &cb);

    g_gxm.front_idx = g_gxm.back_idx;
    g_gxm.back_idx  = (g_gxm.back_idx + 1u) % GXM_DISP_BUFS;

    if (fnotif) {
        sceGxmNotificationWait(fnotif);
        sceGxmFinish(g_gxm.ctx);
        /* Trigger Vita3K VKSurfaceCache::check_for_surface GPU->CDRAM readback on disp_data[front_idx] */
        if (!g_gxm.readback_data) {
            g_gxm.readback_data = (uint32_t *)gxm_gpu_alloc(
                SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE,
                GXM_DISP_STRIDE * GXM_DISP_H * 4u, 4096u,
                SCE_GXM_MEMORY_ATTRIB_RW, &g_gxm.readback_uid);
        }
        if (g_gxm.readback_data) {
            sceGxmTransferCopy(
                GXM_DISP_W, GXM_DISP_H, 0, 0,
                SCE_GXM_TRANSFER_COLORKEY_NONE,
                SCE_GXM_TRANSFER_FORMAT_U8U8U8U8_ABGR, SCE_GXM_TRANSFER_LINEAR,
                g_gxm.disp_data[g_gxm.front_idx], 0, 0, GXM_DISP_STRIDE * 4,
                SCE_GXM_TRANSFER_FORMAT_U8U8U8U8_ABGR, SCE_GXM_TRANSFER_LINEAR,
                g_gxm.readback_data, 0, 0, GXM_DISP_STRIDE * 4,
                NULL, SCE_GXM_TRANSFER_FRAGMENT_SYNC, NULL);
            sceGxmTransferFinish();
        }
    }
}

static void gxm_end_frame(void) {
    gxm_end_frame_ex(0);
}

static const uint32_t *gxm_readback_front(void) {
    if (!g_gxm.inited) return NULL;
    sceGxmFinish(g_gxm.ctx);
    return (const uint32_t *)g_gxm.disp_data[g_gxm.front_idx];
}

static void vita_gxm_shutdown(void) {
    if (!g_gxm.inited) return;
    sceGxmDisplayQueueFinish();
    sceGxmFinish(g_gxm.ctx);
    sceGxmDestroyRenderTarget(g_gxm.rt);
    sceGxmShaderPatcherDestroy(g_gxm.patcher);
    sceGxmDestroyContext(g_gxm.ctx);
    sceGxmTerminate();
    g_gxm.inited = 0;
}

#endif /* PSZ_VITA_GXM_H */
