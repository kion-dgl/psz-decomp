/* DirectX 11 Hardware 3D Backend for Phantasy Star Zero (Windows).
 *
 * Dynamically loads d3d11.dll and d3dcompiler_47.dll (both inbox on Windows 10/11, zero
 * bundled DLLs). Renders DS 3D scenes into a headless B8G8R8A8_UNORM + D24S8 render target
 * with hardware alpha-test Pass 0 and premultiplied SrcOver Pass 1, reading back via a
 * D3D11_USAGE_STAGING texture directly into ARGB8888.
 */
#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>

#include "psz_gpu_types.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef HRESULT (WINAPI *PFN_D3D11CreateDevice)(
    IDXGIAdapter *, D3D_DRIVER_TYPE, HMODULE, UINT,
    const D3D_FEATURE_LEVEL *, UINT, UINT,
    ID3D11Device **, D3D_FEATURE_LEVEL *, ID3D11DeviceContext **);

typedef HRESULT (WINAPI *PFN_D3DCompile)(
    LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO *, ID3DInclude *,
    LPCSTR, LPCSTR, UINT, UINT, ID3DBlob **, ID3DBlob **);

static const char *k_psz_d3d11_hlsl =
    "Texture2D u_tex : register(t0);\n"
    "SamplerState u_samp : register(s0);\n"
    "struct VIn {\n"
    "    float4 pos : POSITION;\n"
    "    float2 uv  : TEXCOORD0;\n"
    "    float4 col : COLOR0;\n"
    "};\n"
    "struct VOut {\n"
    "    float4 pos : SV_POSITION;\n"
    "    float2 uv  : TEXCOORD0;\n"
    "    float4 col : COLOR0;\n"
    "};\n"
    "VOut vs_main(VIn v) {\n"
    "    VOut o;\n"
    "    o.pos = float4(v.pos.x, v.pos.y, 0.5f * (v.pos.z + v.pos.w), v.pos.w);\n"
    "    o.uv  = v.uv;\n"
    "    o.col = v.col;\n"
    "    return o;\n"
    "}\n"
    "float4 ps_main(VOut v) : SV_TARGET {\n"
    "    float4 c = u_tex.SampleLevel(u_samp, v.uv, 0.0f) * v.col;\n"
    "    if (c.a < 0.004f) discard;\n"
    "    return float4(c.rgb * c.a, c.a);\n"
    "}\n"
    "float4 ps_untex(VOut v) : SV_TARGET {\n"
    "    float4 c = v.col;\n"
    "    if (c.a < 0.004f) discard;\n"
    "    return float4(c.rgb * c.a, c.a);\n"
    "}\n";

typedef struct {
    int inited;
    HMODULE dll_d3d11;
    HMODULE dll_d3dc;

    ID3D11Device             *dev;
    ID3D11DeviceContext      *ctx;
    ID3D11VertexShader       *vs;
    ID3D11PixelShader        *ps;
    ID3D11PixelShader        *ps_untex;
    ID3D11InputLayout        *layout;
    ID3D11RasterizerState    *rs;
    ID3D11DepthStencilState  *ds_rw;
    ID3D11DepthStencilState  *ds_ro;
    ID3D11BlendState         *bs_opaque;
    ID3D11BlendState         *bs_blend;
    ID3D11SamplerState       *samplers[9];
    ID3D11Buffer             *vbuf;

    ID3D11Texture2D          *rt_tex;
    ID3D11RenderTargetView   *rtv;
    ID3D11Texture2D          *ds_tex;
    ID3D11DepthStencilView   *dsv;
    ID3D11Texture2D          *staging[2]; /* 2-slot pipelined readback ring to avoid WDDM GPU->CPU stall (#100) */
    int                       staging_idx;
    int                       staging_primed;
    int                       rt_w;
    int                       rt_h;

    ID3D11Texture2D          *tex_obj[PSZ_GPU_MAX_TEX_SLOTS];
    ID3D11ShaderResourceView *tex_srv[PSZ_GPU_MAX_TEX_SLOTS];
    int                       tex_w[PSZ_GPU_MAX_TEX_SLOTS];
    int                       tex_h[PSZ_GPU_MAX_TEX_SLOTS];
    uint8_t                   tex_samp[PSZ_GPU_MAX_TEX_SLOTS];
} PszD3D11State;

static PszD3D11State s_d11;

#define D11_RELEASE(p) do { if (p) { IUnknown_Release((IUnknown *)(p)); (p) = NULL; } } while (0)

static D3D11_TEXTURE_ADDRESS_MODE d11_addr(int m) {
    if (m == PSZ_GPU_ADDR_REPEAT) return D3D11_TEXTURE_ADDRESS_WRAP;
    if (m == PSZ_GPU_ADDR_MIRROR) return D3D11_TEXTURE_ADDRESS_MIRROR;
    return D3D11_TEXTURE_ADDRESS_CLAMP;
}

static void d11_destroy_rt(void) {
    D11_RELEASE(s_d11.staging[0]);
    D11_RELEASE(s_d11.staging[1]);
    s_d11.staging_idx = 0;
    s_d11.staging_primed = 0;
    D11_RELEASE(s_d11.dsv);
    D11_RELEASE(s_d11.ds_tex);
    D11_RELEASE(s_d11.rtv);
    D11_RELEASE(s_d11.rt_tex);
    s_d11.rt_w = s_d11.rt_h = 0;
}

static int d11_ensure_rt(int w, int h) {
    if (s_d11.rtv && s_d11.dsv && s_d11.staging[0] && s_d11.staging[1] && s_d11.rt_w == w && s_d11.rt_h == h) return 1;
    d11_destroy_rt();

    D3D11_TEXTURE2D_DESC td;
    memset(&td, 0, sizeof(td));
    td.Width = (UINT)w;
    td.Height = (UINT)h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    if (FAILED(ID3D11Device_CreateTexture2D(s_d11.dev, &td, NULL, &s_d11.rt_tex))) goto fail;
    if (FAILED(ID3D11Device_CreateRenderTargetView(s_d11.dev, (ID3D11Resource *)s_d11.rt_tex, NULL, &s_d11.rtv))) goto fail;

    td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    if (FAILED(ID3D11Device_CreateTexture2D(s_d11.dev, &td, NULL, &s_d11.ds_tex))) goto fail;
    if (FAILED(ID3D11Device_CreateDepthStencilView(s_d11.dev, (ID3D11Resource *)s_d11.ds_tex, NULL, &s_d11.dsv))) goto fail;

    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.Usage = D3D11_USAGE_STAGING;
    td.BindFlags = 0;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    if (FAILED(ID3D11Device_CreateTexture2D(s_d11.dev, &td, NULL, &s_d11.staging[0]))) goto fail;
    if (FAILED(ID3D11Device_CreateTexture2D(s_d11.dev, &td, NULL, &s_d11.staging[1]))) goto fail;

    s_d11.rt_w = w;
    s_d11.rt_h = h;
    return 1;
fail:
    d11_destroy_rt();
    return 0;
}

static void d11_clear_textures(void) {
    for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
        D11_RELEASE(s_d11.tex_srv[i]);
        D11_RELEASE(s_d11.tex_obj[i]);
        s_d11.tex_w[i] = s_d11.tex_h[i] = 0;
        s_d11.tex_samp[i] = 0;
    }
}

static void d11_shutdown(void) {
    d11_clear_textures();
    d11_destroy_rt();
    D11_RELEASE(s_d11.vbuf);
    for (int i = 0; i < 9; i++) D11_RELEASE(s_d11.samplers[i]);
    D11_RELEASE(s_d11.bs_blend);
    D11_RELEASE(s_d11.bs_opaque);
    D11_RELEASE(s_d11.ds_ro);
    D11_RELEASE(s_d11.ds_rw);
    D11_RELEASE(s_d11.rs);
    D11_RELEASE(s_d11.layout);
    D11_RELEASE(s_d11.ps_untex);
    D11_RELEASE(s_d11.ps);
    D11_RELEASE(s_d11.vs);
    D11_RELEASE(s_d11.ctx);
    D11_RELEASE(s_d11.dev);
    if (s_d11.dll_d3dc)  FreeLibrary(s_d11.dll_d3dc);
    if (s_d11.dll_d3d11) FreeLibrary(s_d11.dll_d3d11);
    memset(&s_d11, 0, sizeof(s_d11));
}

static int d11_init(void) {
    if (s_d11.inited) return 1;
    memset(&s_d11, 0, sizeof(s_d11));

    s_d11.dll_d3d11 = LoadLibraryA("d3d11.dll");
    s_d11.dll_d3dc  = LoadLibraryA("d3dcompiler_47.dll");
    if (!s_d11.dll_d3d11 || !s_d11.dll_d3dc) { d11_shutdown(); return 0; }

    PFN_D3D11CreateDevice fn_create = (PFN_D3D11CreateDevice)GetProcAddress(s_d11.dll_d3d11, "D3D11CreateDevice");
    PFN_D3DCompile fn_compile = (PFN_D3DCompile)GetProcAddress(s_d11.dll_d3dc, "D3DCompile");
    if (!fn_create || !fn_compile) { d11_shutdown(); return 0; }

    D3D_FEATURE_LEVEL levels[4] = {
        D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0
    };
    D3D_FEATURE_LEVEL got_fl = D3D_FEATURE_LEVEL_11_0;
    HRESULT hr = fn_create(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0,
                           levels, 4, D3D11_SDK_VERSION,
                           &s_d11.dev, &got_fl, &s_d11.ctx);
    if (FAILED(hr)) {
        hr = fn_create(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0,
                       &levels[1], 3, D3D11_SDK_VERSION,
                       &s_d11.dev, &got_fl, &s_d11.ctx);
    }
    if (FAILED(hr) || !s_d11.dev || !s_d11.ctx) { d11_shutdown(); return 0; }

    ID3DBlob *vs_blob = NULL, *ps_blob = NULL, *ps_untex_blob = NULL;
    size_t slen = strlen(k_psz_d3d11_hlsl);
    if (FAILED(fn_compile(k_psz_d3d11_hlsl, slen, "psz3d.hlsl", NULL, NULL,
                          "vs_main", "vs_4_0", 0, 0, &vs_blob, NULL)) || !vs_blob) {
        d11_shutdown();
        return 0;
    }
    if (FAILED(fn_compile(k_psz_d3d11_hlsl, slen, "psz3d.hlsl", NULL, NULL,
                          "ps_main", "ps_4_0", 0, 0, &ps_blob, NULL)) || !ps_blob) {
        D11_RELEASE(vs_blob);
        d11_shutdown();
        return 0;
    }
    if (FAILED(fn_compile(k_psz_d3d11_hlsl, slen, "psz3d.hlsl", NULL, NULL,
                          "ps_untex", "ps_4_0", 0, 0, &ps_untex_blob, NULL)) || !ps_untex_blob) {
        D11_RELEASE(ps_blob);
        D11_RELEASE(vs_blob);
        d11_shutdown();
        return 0;
    }

    hr = ID3D11Device_CreateVertexShader(s_d11.dev,
        ID3D10Blob_GetBufferPointer(vs_blob), ID3D10Blob_GetBufferSize(vs_blob), NULL, &s_d11.vs);
    if (SUCCEEDED(hr)) {
        hr = ID3D11Device_CreatePixelShader(s_d11.dev,
            ID3D10Blob_GetBufferPointer(ps_blob), ID3D10Blob_GetBufferSize(ps_blob), NULL, &s_d11.ps);
    }
    if (SUCCEEDED(hr)) {
        hr = ID3D11Device_CreatePixelShader(s_d11.dev,
            ID3D10Blob_GetBufferPointer(ps_untex_blob), ID3D10Blob_GetBufferSize(ps_untex_blob), NULL, &s_d11.ps_untex);
    }
    if (SUCCEEDED(hr)) {
        D3D11_INPUT_ELEMENT_DESC ied[3] = {
            { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, (UINT)offsetof(PszGpuVert, x),   D3D11_INPUT_PER_VERTEX_DATA, 0 },
            { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       0, (UINT)offsetof(PszGpuVert, u),   D3D11_INPUT_PER_VERTEX_DATA, 0 },
            { "COLOR",    0, DXGI_FORMAT_R8G8B8A8_UNORM,     0, (UINT)offsetof(PszGpuVert, col), D3D11_INPUT_PER_VERTEX_DATA, 0 },
        };
        hr = ID3D11Device_CreateInputLayout(s_d11.dev, ied, 3,
            ID3D10Blob_GetBufferPointer(vs_blob), ID3D10Blob_GetBufferSize(vs_blob), &s_d11.layout);
    }
    D11_RELEASE(ps_untex_blob);
    D11_RELEASE(vs_blob);
    D11_RELEASE(ps_blob);
    if (FAILED(hr)) { d11_shutdown(); return 0; }

    D3D11_RASTERIZER_DESC rsd;
    memset(&rsd, 0, sizeof(rsd));
    rsd.FillMode = D3D11_FILL_SOLID;
    rsd.CullMode = D3D11_CULL_NONE;
    rsd.DepthClipEnable = TRUE;
    if (FAILED(ID3D11Device_CreateRasterizerState(s_d11.dev, &rsd, &s_d11.rs))) { d11_shutdown(); return 0; }

    D3D11_DEPTH_STENCIL_DESC dsd;
    memset(&dsd, 0, sizeof(dsd));
    dsd.DepthEnable = TRUE;
    dsd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    dsd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    if (FAILED(ID3D11Device_CreateDepthStencilState(s_d11.dev, &dsd, &s_d11.ds_rw))) { d11_shutdown(); return 0; }
    dsd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    if (FAILED(ID3D11Device_CreateDepthStencilState(s_d11.dev, &dsd, &s_d11.ds_ro))) { d11_shutdown(); return 0; }

    D3D11_BLEND_DESC bsd;
    memset(&bsd, 0, sizeof(bsd));
    bsd.RenderTarget[0].BlendEnable = FALSE;
    bsd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (FAILED(ID3D11Device_CreateBlendState(s_d11.dev, &bsd, &s_d11.bs_opaque))) { d11_shutdown(); return 0; }

    bsd.RenderTarget[0].BlendEnable = TRUE;
    bsd.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
    bsd.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    bsd.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    bsd.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    bsd.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    bsd.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    if (FAILED(ID3D11Device_CreateBlendState(s_d11.dev, &bsd, &s_d11.bs_blend))) { d11_shutdown(); return 0; }

    for (int u = 0; u < 3; u++) {
        for (int v = 0; v < 3; v++) {
            D3D11_SAMPLER_DESC sd;
            memset(&sd, 0, sizeof(sd));
            sd.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
            sd.AddressU = d11_addr(u);
            sd.AddressV = d11_addr(v);
            sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
            sd.MaxAnisotropy = 1;
            sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
            sd.MinLOD = 0.0f;
            sd.MaxLOD = D3D11_FLOAT32_MAX;
            if (FAILED(ID3D11Device_CreateSamplerState(s_d11.dev, &sd, &s_d11.samplers[u * 3 + v]))) {
                d11_shutdown();
                return 0;
            }
        }
    }

    D3D11_BUFFER_DESC vbd;
    memset(&vbd, 0, sizeof(vbd));
    vbd.ByteWidth = PSZ_GPU_MAX_3D_VERTS * (UINT)sizeof(PszGpuVert);
    vbd.Usage = D3D11_USAGE_DYNAMIC;
    vbd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(ID3D11Device_CreateBuffer(s_d11.dev, &vbd, NULL, &s_d11.vbuf))) { d11_shutdown(); return 0; }

    s_d11.inited = 1;
    return 1;
}

static void d11_upload_texture(int slot, int w, int h, const uint32_t *rgba,
                               int addr_u, int addr_v) {
    if (!s_d11.inited || slot < 0 || slot >= PSZ_GPU_MAX_TEX_SLOTS) return;
    /* Always recreate as D3D11_USAGE_IMMUTABLE with full initial data + explicit SRV desc.
     * Avoids UpdateSubresource resource-renaming/coherency hazards on Intel Gen9/UHD 620
     * D3D11 drivers when DS room loads overwrite VRAM slots at identical dimensions! */
    D11_RELEASE(s_d11.tex_srv[slot]);
    D11_RELEASE(s_d11.tex_obj[slot]);
    s_d11.tex_w[slot] = 0;
    s_d11.tex_h[slot] = 0;
    D3D11_TEXTURE2D_DESC td;
    memset(&td, 0, sizeof(td));
    td.Width = (UINT)w;
    td.Height = (UINT)h;
    td.MipLevels = 1;
    td.ArraySize = 1;
    td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_IMMUTABLE;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA srd = { rgba, (UINT)w * 4u, 0 };
    HRESULT hr = ID3D11Device_CreateTexture2D(s_d11.dev, &td, &srd, &s_d11.tex_obj[slot]);
    if (FAILED(hr)) {
        static int s_tex_err_logged = 0;
        if (!s_tex_err_logged) {
            s_tex_err_logged = 1;
            fprintf(stderr, "[gpu/d3d11] CreateTexture2D(%dx%d slot=%d) failed hr=0x%08lx\n",
                    w, h, slot, (unsigned long)hr);
        }
        return;
    }
    D3D11_SHADER_RESOURCE_VIEW_DESC srvd;
    memset(&srvd, 0, sizeof(srvd));
    srvd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    srvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvd.Texture2D.MostDetailedMip = 0;
    srvd.Texture2D.MipLevels = 1;
    hr = ID3D11Device_CreateShaderResourceView(s_d11.dev, (ID3D11Resource *)s_d11.tex_obj[slot], &srvd, &s_d11.tex_srv[slot]);
    if (FAILED(hr)) {
        static int s_srv_err_logged = 0;
        if (!s_srv_err_logged) {
            s_srv_err_logged = 1;
            fprintf(stderr, "[gpu/d3d11] CreateSRV(%dx%d slot=%d) failed hr=0x%08lx\n",
                    w, h, slot, (unsigned long)hr);
        }
        D11_RELEASE(s_d11.tex_obj[slot]);
        return;
    }
    s_d11.tex_w[slot] = w;
    s_d11.tex_h[slot] = h;
    int su = (addr_u >= 0 && addr_u <= 2) ? addr_u : 0;
    int sv = (addr_v >= 0 && addr_v <= 2) ? addr_v : 0;
    s_d11.tex_samp[slot] = (uint8_t)(su * 3 + sv);
}

static int d11_render_frame(int w, int h, uint32_t clear_argb,
                            const PszGpuVert *verts, uint32_t vert_cnt,
                            const PszGpuBatch *batches, uint32_t batch_cnt,
                            uint32_t *out_argb) {
    if (!s_d11.inited || w <= 0 || h <= 0 || !out_argb) return 0;
    if (!d11_ensure_rt(w, h)) return 0;

    float ca = (float)(clear_argb >> 24) * (1.0f / 255.0f);
    float clr[4] = {
        (float)((clear_argb >> 16) & 0xffu) * (1.0f / 255.0f) * ca,
        (float)((clear_argb >> 8) & 0xffu)  * (1.0f / 255.0f) * ca,
        (float)(clear_argb & 0xffu)         * (1.0f / 255.0f) * ca,
        ca
    };

    ID3D11DeviceContext_OMSetRenderTargets(s_d11.ctx, 1, &s_d11.rtv, s_d11.dsv);
    ID3D11DeviceContext_ClearRenderTargetView(s_d11.ctx, s_d11.rtv, clr);
    ID3D11DeviceContext_ClearDepthStencilView(s_d11.ctx, s_d11.dsv, D3D11_CLEAR_DEPTH, 1.0f, 0);

    D3D11_VIEWPORT vp = { 0.0f, 0.0f, (float)w, (float)h, 0.0f, 1.0f };
    ID3D11DeviceContext_RSSetViewports(s_d11.ctx, 1, &vp);
    ID3D11DeviceContext_RSSetState(s_d11.ctx, s_d11.rs);

    if (vert_cnt > 0 && batch_cnt > 0) {
        D3D11_MAPPED_SUBRESOURCE mv;
        if (FAILED(ID3D11DeviceContext_Map(s_d11.ctx, (ID3D11Resource *)s_d11.vbuf, 0, D3D11_MAP_WRITE_DISCARD, 0, &mv))) {
            ID3D11DeviceContext_OMSetRenderTargets(s_d11.ctx, 0, NULL, NULL);
            return 0;
        }
        memcpy(mv.pData, verts, (size_t)vert_cnt * sizeof(PszGpuVert));
        ID3D11DeviceContext_Unmap(s_d11.ctx, (ID3D11Resource *)s_d11.vbuf, 0);

        UINT stride = (UINT)sizeof(PszGpuVert), offset = 0;
        ID3D11DeviceContext_IASetInputLayout(s_d11.ctx, s_d11.layout);
        ID3D11DeviceContext_IASetVertexBuffers(s_d11.ctx, 0, 1, &s_d11.vbuf, &stride, &offset);
        ID3D11DeviceContext_IASetPrimitiveTopology(s_d11.ctx, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ID3D11DeviceContext_VSSetShader(s_d11.ctx, s_d11.vs, NULL, 0);

        /* Use a dedicated untextured pixel shader (ps_untex) instead of binding a 1x1
         * immutable white_srv at t0: Windows/Intel D3D11 drivers can stick t0 on a 1x1
         * immutable SRV for the remainder of a pass (e.g. Dairon City Teleporter Room
         * s00e_sa3, whose bi=0 is untextured before all Pass-0 room/player draws) until
         * OM blend/depth state changes in Pass 1. Also clear t0 before rebinding SRVs
         * to prevent stale driver SRV descriptor caching across draws. */
        int cur_pass = -1, cur_dw = -1, cur_samp = -1, cur_ps = -1;
        ID3D11ShaderResourceView *cur_srv = NULL;
        ID3D11ShaderResourceView *null_srv = NULL;
        float bf[4] = { 0, 0, 0, 0 };

        for (uint32_t bi = 0; bi < batch_cnt; bi++) {
            const PszGpuBatch *b = &batches[bi];
            if (b->vert_count == 0) continue;
            if ((int)b->pass_mode != cur_pass) {
                cur_pass = (int)b->pass_mode;
                ID3D11DeviceContext_OMSetBlendState(s_d11.ctx, cur_pass == 0 ? s_d11.bs_opaque : s_d11.bs_blend, bf, 0xffffffffu);
            }
            if ((int)b->depth_write != cur_dw) {
                cur_dw = (int)b->depth_write;
                ID3D11DeviceContext_OMSetDepthStencilState(s_d11.ctx, cur_dw ? s_d11.ds_rw : s_d11.ds_ro, 0);
            }
            ID3D11ShaderResourceView *srv = NULL;
            int samp = 0;
            if (b->tex_slot >= 0 && b->tex_slot < PSZ_GPU_MAX_TEX_SLOTS && s_d11.tex_srv[b->tex_slot]) {
                srv = s_d11.tex_srv[b->tex_slot];
                samp = (int)s_d11.tex_samp[b->tex_slot];
            }
            if (srv) {
                if (cur_ps != 1) {
                    cur_ps = 1;
                    ID3D11DeviceContext_PSSetShader(s_d11.ctx, s_d11.ps, NULL, 0);
                }
                if (srv != cur_srv) {
                    cur_srv = srv;
                    ID3D11DeviceContext_PSSetShaderResources(s_d11.ctx, 0, 1, &srv);
                }
                if (samp != cur_samp) {
                    cur_samp = samp;
                    ID3D11DeviceContext_PSSetSamplers(s_d11.ctx, 0, 1, &s_d11.samplers[samp]);
                }
            } else {
                if (cur_ps != 0) {
                    cur_ps = 0;
                    ID3D11DeviceContext_PSSetShader(s_d11.ctx, s_d11.ps_untex, NULL, 0);
                }
                if (cur_srv != NULL) {
                    cur_srv = NULL;
                    ID3D11DeviceContext_PSSetShaderResources(s_d11.ctx, 0, 1, &null_srv);
                }
            }
            ID3D11DeviceContext_Draw(s_d11.ctx, b->vert_count, b->first_vert);
        }
    }

    /* Explicitly unbind PS SRV/Sampler and OM RTV/DSV before CopyResource / subsequent texture uploads */
    {
        ID3D11ShaderResourceView *null_srv = NULL;
        ID3D11SamplerState *null_samp = NULL;
        ID3D11DeviceContext_PSSetShaderResources(s_d11.ctx, 0, 1, &null_srv);
        ID3D11DeviceContext_PSSetSamplers(s_d11.ctx, 0, 1, &null_samp);
        ID3D11DeviceContext_OMSetRenderTargets(s_d11.ctx, 0, NULL, NULL);
    }

    /* 2-slot pipelined staging readback (#100): copy frame N to staging[cur] and map
     * staging[cur ^ 1] (already finished on GPU during the prior frame) so Intel WDDM
     * drivers don't synchronously stall the CPU waiting for GPU drain every frame! */
    int cur_st = s_d11.staging_idx & 1;
    int read_st = s_d11.staging_primed ? (cur_st ^ 1) : cur_st;
    ID3D11DeviceContext_CopyResource(s_d11.ctx, (ID3D11Resource *)s_d11.staging[cur_st], (ID3D11Resource *)s_d11.rt_tex);
    s_d11.staging_idx = cur_st ^ 1;
    s_d11.staging_primed = 1;

    D3D11_MAPPED_SUBRESOURCE ms;
    if (FAILED(ID3D11DeviceContext_Map(s_d11.ctx, (ID3D11Resource *)s_d11.staging[read_st], 0, D3D11_MAP_READ, 0, &ms))) {
        (void)ID3D11Device_GetDeviceRemovedReason(s_d11.dev);
        return 0;
    }
    const uint8_t *src = (const uint8_t *)ms.pData;
    size_t row_bytes = (size_t)w * 4u;
    if (ms.RowPitch == (UINT)row_bytes) {
        memcpy(out_argb, src, row_bytes * (size_t)h);
    } else {
        for (int y = 0; y < h; y++) {
            memcpy(out_argb + (size_t)y * (size_t)w, src + (size_t)y * ms.RowPitch, row_bytes);
        }
    }
    ID3D11DeviceContext_Unmap(s_d11.ctx, (ID3D11Resource *)s_d11.staging[read_st], 0);
    return 1;
}

const PszGpuOps g_psz_gpu_d3d11 = {
    PSZ_GPU_D3D11,
    "D3D11",
    "DIRECTX 11",
    "direct3d11",
    d11_init,
    d11_shutdown,
    d11_upload_texture,
    d11_clear_textures,
    d11_render_frame,
};

#endif /* _WIN32 */
