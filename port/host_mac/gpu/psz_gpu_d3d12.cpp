/* DirectX 12 Hardware 3D Backend for Phantasy Star Zero (Windows).
 *
 * Compiled with -fno-exceptions -fno-rtti (zero C++ runtime / libstdc++ dependency) so
 * d3d12.h COM C++ wrappers work cleanly across all MinGW-w64 UCRT64 and MSVC toolchains.
 * Dynamically loads d3d12.dll and d3dcompiler_47.dll (inbox on Windows 10/11).
 * Renders DS 3D scenes into a headless B8G8R8A8_UNORM + D24S8 target with hardware
 * alpha-test Pass 0, premultiplied SrcOver Pass 1, and aligned READBACK heap copy.
 */
#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d12.h>
#include <d3dcompiler.h>

#include "psz_gpu_types.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef HRESULT (WINAPI *PFN_D3D12CreateDevice)(IUnknown *, D3D_FEATURE_LEVEL, REFIID, void **);
typedef HRESULT (WINAPI *PFN_D3D12SerializeRootSignature)(
    const D3D12_ROOT_SIGNATURE_DESC *, D3D_ROOT_SIGNATURE_VERSION, ID3DBlob **, ID3DBlob **);
typedef HRESULT (WINAPI *PFN_D3DCompile)(
    LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO *, ID3DInclude *,
    LPCSTR, LPCSTR, UINT, UINT, ID3DBlob **, ID3DBlob **);

static const char *k_psz_d3d12_hlsl =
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
    "}\n";

#define D12_UPLOAD_BUF_BYTES   (8u * 1024u * 1024u)
#define D12_READBACK_BUF_BYTES (16u * 1024u * 1024u)
#define D12_ALIGN(v, a) (((v) + ((a) - 1u)) & ~((a) - 1u))

/* Explicit official D3D12 COM IIDs (avoids MSVC __uuidof and -ldxguid link dependency on MinGW) */
static const GUID k_iid_d3d12_device    = { 0x189819f1, 0x1db6, 0x4b57, { 0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7 } };
static const GUID k_iid_d3d12_queue     = { 0x0ec870a6, 0x5d7e, 0x4c22, { 0x8c, 0xfc, 0x5b, 0xaa, 0xe0, 0x76, 0x16, 0xed } };
static const GUID k_iid_d3d12_alloc     = { 0x6102dee4, 0xaf59, 0x4b09, { 0xb9, 0x99, 0xb4, 0x4d, 0x73, 0xf0, 0x9b, 0x24 } };
static const GUID k_iid_d3d12_cmdlist   = { 0x5b160d0f, 0xac1b, 0x4185, { 0x8b, 0xa8, 0xb3, 0xae, 0x42, 0xa5, 0xa4, 0x55 } };
static const GUID k_iid_d3d12_fence     = { 0x0a753dcf, 0xc4d8, 0x4b91, { 0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76 } };
static const GUID k_iid_d3d12_descheap  = { 0x8efb471d, 0x616c, 0x4f49, { 0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51 } };
static const GUID k_iid_d3d12_rootsig   = { 0xc54a6b66, 0x72df, 0x4ee8, { 0x8b, 0xe5, 0xa9, 0x46, 0xa1, 0x42, 0x92, 0x14 } };
static const GUID k_iid_d3d12_pso       = { 0x765a30f3, 0xf624, 0x4c6f, { 0xa8, 0x28, 0xac, 0xe9, 0x48, 0x62, 0x24, 0x45 } };
static const GUID k_iid_d3d12_resource  = { 0x696442be, 0xa72e, 0x4059, { 0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad } };

struct PszD3D12State {
    int inited;
    HMODULE dll_d3d12;
    HMODULE dll_d3dc;

    ID3D12Device              *dev;
    ID3D12CommandQueue        *queue;
    ID3D12CommandAllocator    *alloc;
    ID3D12GraphicsCommandList *cmd;
    ID3D12Fence               *fence;
    HANDLE                     fence_ev;
    uint64_t                   fence_val;

    ID3D12RootSignature       *rsig;
    ID3D12PipelineState       *pso_opaque;
    ID3D12PipelineState       *pso_blend;
    ID3D12PipelineState       *pso_blend_dw;

    ID3D12DescriptorHeap      *rtv_heap;
    ID3D12DescriptorHeap      *dsv_heap;
    ID3D12DescriptorHeap      *srv_heap;
    ID3D12DescriptorHeap      *samp_heap;
    UINT                       srv_inc;
    UINT                       samp_inc;

    ID3D12Resource            *vbuf;
    void                      *vbuf_ptr;
    ID3D12Resource            *up_buf;
    void                      *up_ptr;
    ID3D12Resource            *rb_buf;
    void                      *rb_ptr;

    ID3D12Resource            *rt_res;
    ID3D12Resource            *ds_res;
    int                        rt_w;
    int                        rt_h;

    /* 0..PSZ_GPU_MAX_TEX_SLOTS-1 + white tex at PSZ_GPU_MAX_TEX_SLOTS */
    ID3D12Resource            *tex_res[PSZ_GPU_MAX_TEX_SLOTS + 1];
    int                        tex_w[PSZ_GPU_MAX_TEX_SLOTS + 1];
    int                        tex_h[PSZ_GPU_MAX_TEX_SLOTS + 1];
    uint8_t                    tex_samp[PSZ_GPU_MAX_TEX_SLOTS + 1];
};

static PszD3D12State s_d12;

#define D12_RELEASE(p) do { if (p) { (p)->Release(); (p) = NULL; } } while (0)

static D3D12_TEXTURE_ADDRESS_MODE d12_addr(int m) {
    if (m == PSZ_GPU_ADDR_REPEAT) return D3D12_TEXTURE_ADDRESS_MODE_WRAP;
    if (m == PSZ_GPU_ADDR_MIRROR) return D3D12_TEXTURE_ADDRESS_MODE_MIRROR;
    return D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
}

static void d12_wait_gpu(void) {
    if (!s_d12.queue || !s_d12.fence || !s_d12.fence_ev) return;
    s_d12.fence_val++;
    if (SUCCEEDED(s_d12.queue->Signal(s_d12.fence, s_d12.fence_val))) {
        if (s_d12.fence->GetCompletedValue() < s_d12.fence_val) {
            s_d12.fence->SetEventOnCompletion(s_d12.fence_val, s_d12.fence_ev);
            WaitForSingleObject(s_d12.fence_ev, INFINITE);
        }
    }
}

static int d12_create_buf(uint64_t bytes, D3D12_HEAP_TYPE htype, D3D12_RESOURCE_STATES st,
                          ID3D12Resource **out_res, void **out_ptr) {
    D3D12_HEAP_PROPERTIES hp;
    memset(&hp, 0, sizeof(hp));
    hp.Type = htype;

    D3D12_RESOURCE_DESC rd;
    memset(&rd, 0, sizeof(rd));
    rd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    rd.Width = bytes;
    rd.Height = 1;
    rd.DepthOrArraySize = 1;
    rd.MipLevels = 1;
    rd.Format = DXGI_FORMAT_UNKNOWN;
    rd.SampleDesc.Count = 1;
    rd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

    if (FAILED(s_d12.dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd, st,
                                                  NULL, k_iid_d3d12_resource, (void **)out_res))) {
        return 0;
    }
    if (out_ptr) {
        D3D12_RANGE r = { 0, 0 };
        if (FAILED((*out_res)->Map(0, (htype == D3D12_HEAP_TYPE_UPLOAD) ? &r : NULL, out_ptr))) {
            D12_RELEASE(*out_res);
            return 0;
        }
    }
    return 1;
}

static void d12_destroy_rt(void) {
    D12_RELEASE(s_d12.ds_res);
    D12_RELEASE(s_d12.rt_res);
    s_d12.rt_w = s_d12.rt_h = 0;
}

static int d12_ensure_rt(int w, int h) {
    if (s_d12.rt_res && s_d12.ds_res && s_d12.rt_w == w && s_d12.rt_h == h) return 1;
    uint32_t row_pitch = D12_ALIGN((uint32_t)w * 4u, D3D12_TEXTURE_DATA_PITCH_ALIGNMENT);
    if ((uint64_t)row_pitch * (uint64_t)h > D12_READBACK_BUF_BYTES) return 0;

    d12_wait_gpu();
    d12_destroy_rt();

    D3D12_HEAP_PROPERTIES hp;
    memset(&hp, 0, sizeof(hp));
    hp.Type = D3D12_HEAP_TYPE_DEFAULT;

    D3D12_RESOURCE_DESC rd;
    memset(&rd, 0, sizeof(rd));
    rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rd.Width = (UINT64)w;
    rd.Height = (UINT)h;
    rd.DepthOrArraySize = 1;
    rd.MipLevels = 1;
    rd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    rd.SampleDesc.Count = 1;
    rd.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    rd.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

    if (FAILED(s_d12.dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd,
                                                  D3D12_RESOURCE_STATE_RENDER_TARGET, NULL,
                                                  k_iid_d3d12_resource, (void **)&s_d12.rt_res))) {
        d12_destroy_rt();
        return 0;
    }
    s_d12.dev->CreateRenderTargetView(s_d12.rt_res, NULL, s_d12.rtv_heap->GetCPUDescriptorHandleForHeapStart());

    rd.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    rd.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
    D3D12_CLEAR_VALUE dcv;
    memset(&dcv, 0, sizeof(dcv));
    dcv.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    dcv.DepthStencil.Depth = 1.0f;
    if (FAILED(s_d12.dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd,
                                                  D3D12_RESOURCE_STATE_DEPTH_WRITE, &dcv,
                                                  k_iid_d3d12_resource, (void **)&s_d12.ds_res))) {
        d12_destroy_rt();
        return 0;
    }
    s_d12.dev->CreateDepthStencilView(s_d12.ds_res, NULL, s_d12.dsv_heap->GetCPUDescriptorHandleForHeapStart());

    s_d12.rt_w = w;
    s_d12.rt_h = h;
    return 1;
}

static void d12_upload_slot_internal(int slot, int w, int h, const uint32_t *rgba, int addr_u, int addr_v) {
    uint32_t row_pitch = D12_ALIGN((uint32_t)w * 4u, D3D12_TEXTURE_DATA_PITCH_ALIGNMENT);
    uint64_t total_bytes = (uint64_t)row_pitch * (uint64_t)h;
    if (total_bytes == 0 || total_bytes > D12_UPLOAD_BUF_BYTES) return;

    int created_new = 0;
    if (!s_d12.tex_res[slot] || s_d12.tex_w[slot] != w || s_d12.tex_h[slot] != h) {
        if (s_d12.tex_res[slot]) {
            d12_wait_gpu();
            D12_RELEASE(s_d12.tex_res[slot]);
            s_d12.tex_w[slot] = 0;
            s_d12.tex_h[slot] = 0;
        }
        D3D12_HEAP_PROPERTIES hp;
        memset(&hp, 0, sizeof(hp));
        hp.Type = D3D12_HEAP_TYPE_DEFAULT;

        D3D12_RESOURCE_DESC rd;
        memset(&rd, 0, sizeof(rd));
        rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        rd.Width = (UINT64)w;
        rd.Height = (UINT)h;
        rd.DepthOrArraySize = 1;
        rd.MipLevels = 1;
        rd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        rd.SampleDesc.Count = 1;
        rd.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;

        if (FAILED(s_d12.dev->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &rd,
                                                      D3D12_RESOURCE_STATE_COPY_DEST, NULL,
                                                      k_iid_d3d12_resource, (void **)&s_d12.tex_res[slot]))) {
            return;
        }
        s_d12.tex_w[slot] = w;
        s_d12.tex_h[slot] = h;
        created_new = 1;

        D3D12_SHADER_RESOURCE_VIEW_DESC srvd;
        memset(&srvd, 0, sizeof(srvd));
        srvd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        srvd.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
        srvd.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        srvd.Texture2D.MipLevels = 1;
        D3D12_CPU_DESCRIPTOR_HANDLE ch = s_d12.srv_heap->GetCPUDescriptorHandleForHeapStart();
        ch.ptr += (SIZE_T)slot * (SIZE_T)s_d12.srv_inc;
        s_d12.dev->CreateShaderResourceView(s_d12.tex_res[slot], &srvd, ch);
    }

    uint8_t *dst = (uint8_t *)s_d12.up_ptr;
    size_t src_row = (size_t)w * 4u;
    for (int y = 0; y < h; y++) {
        memcpy(dst + (size_t)y * row_pitch, rgba + (size_t)y * (size_t)w, src_row);
    }

    s_d12.alloc->Reset();
    s_d12.cmd->Reset(s_d12.alloc, NULL);

    if (!created_new) {
        D3D12_RESOURCE_BARRIER b;
        memset(&b, 0, sizeof(b));
        b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b.Transition.pResource = s_d12.tex_res[slot];
        b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
        b.Transition.StateBefore = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        b.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;
        s_d12.cmd->ResourceBarrier(1, &b);
    }

    D3D12_TEXTURE_COPY_LOCATION dloc;
    memset(&dloc, 0, sizeof(dloc));
    dloc.pResource = s_d12.tex_res[slot];
    dloc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    dloc.SubresourceIndex = 0;

    D3D12_TEXTURE_COPY_LOCATION sloc;
    memset(&sloc, 0, sizeof(sloc));
    sloc.pResource = s_d12.up_buf;
    sloc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    sloc.PlacedFootprint.Offset = 0;
    sloc.PlacedFootprint.Footprint.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sloc.PlacedFootprint.Footprint.Width = (UINT)w;
    sloc.PlacedFootprint.Footprint.Height = (UINT)h;
    sloc.PlacedFootprint.Footprint.Depth = 1;
    sloc.PlacedFootprint.Footprint.RowPitch = row_pitch;
    s_d12.cmd->CopyTextureRegion(&dloc, 0, 0, 0, &sloc, NULL);

    D3D12_RESOURCE_BARRIER b2;
    memset(&b2, 0, sizeof(b2));
    b2.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b2.Transition.pResource = s_d12.tex_res[slot];
    b2.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b2.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_DEST;
    b2.Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    s_d12.cmd->ResourceBarrier(1, &b2);

    s_d12.cmd->Close();
    ID3D12CommandList *cl[1] = { s_d12.cmd };
    s_d12.queue->ExecuteCommandLists(1, cl);
    d12_wait_gpu();

    int su = (addr_u >= 0 && addr_u <= 2) ? addr_u : 0;
    int sv = (addr_v >= 0 && addr_v <= 2) ? addr_v : 0;
    s_d12.tex_samp[slot] = (uint8_t)(su * 3 + sv);
}

static void d12_clear_textures(void) {
    if (!s_d12.inited) return;
    d12_wait_gpu();
    for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
        D12_RELEASE(s_d12.tex_res[i]);
        s_d12.tex_w[i] = s_d12.tex_h[i] = 0;
        s_d12.tex_samp[i] = 0;
    }
}

static void d12_shutdown(void) {
    d12_wait_gpu();
    for (int i = 0; i <= PSZ_GPU_MAX_TEX_SLOTS; i++) D12_RELEASE(s_d12.tex_res[i]);
    d12_destroy_rt();
    D12_RELEASE(s_d12.rb_buf);
    D12_RELEASE(s_d12.up_buf);
    D12_RELEASE(s_d12.vbuf);
    D12_RELEASE(s_d12.samp_heap);
    D12_RELEASE(s_d12.srv_heap);
    D12_RELEASE(s_d12.dsv_heap);
    D12_RELEASE(s_d12.rtv_heap);
    D12_RELEASE(s_d12.pso_blend_dw);
    D12_RELEASE(s_d12.pso_blend);
    D12_RELEASE(s_d12.pso_opaque);
    D12_RELEASE(s_d12.rsig);
    if (s_d12.fence_ev) CloseHandle(s_d12.fence_ev);
    D12_RELEASE(s_d12.fence);
    D12_RELEASE(s_d12.cmd);
    D12_RELEASE(s_d12.alloc);
    D12_RELEASE(s_d12.queue);
    D12_RELEASE(s_d12.dev);
    if (s_d12.dll_d3dc)  FreeLibrary(s_d12.dll_d3dc);
    if (s_d12.dll_d3d12) FreeLibrary(s_d12.dll_d3d12);
    memset(&s_d12, 0, sizeof(s_d12));
}

static int d12_init(void) {
    if (s_d12.inited) return 1;
    memset(&s_d12, 0, sizeof(s_d12));

    s_d12.dll_d3d12 = LoadLibraryA("d3d12.dll");
    s_d12.dll_d3dc  = LoadLibraryA("d3dcompiler_47.dll");
    if (!s_d12.dll_d3d12 || !s_d12.dll_d3dc) { d12_shutdown(); return 0; }

    PFN_D3D12CreateDevice fn_create = (PFN_D3D12CreateDevice)GetProcAddress(s_d12.dll_d3d12, "D3D12CreateDevice");
    PFN_D3D12SerializeRootSignature fn_ser = (PFN_D3D12SerializeRootSignature)GetProcAddress(s_d12.dll_d3d12, "D3D12SerializeRootSignature");
    PFN_D3DCompile fn_compile = (PFN_D3DCompile)GetProcAddress(s_d12.dll_d3dc, "D3DCompile");
    if (!fn_create || !fn_ser || !fn_compile) { d12_shutdown(); return 0; }

    if (FAILED(fn_create(NULL, D3D_FEATURE_LEVEL_11_0, k_iid_d3d12_device, (void **)&s_d12.dev)) || !s_d12.dev) {
        d12_shutdown();
        return 0;
    }

    D3D12_COMMAND_QUEUE_DESC qd;
    memset(&qd, 0, sizeof(qd));
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    if (FAILED(s_d12.dev->CreateCommandQueue(&qd, k_iid_d3d12_queue, (void **)&s_d12.queue))) { d12_shutdown(); return 0; }
    if (FAILED(s_d12.dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, k_iid_d3d12_alloc, (void **)&s_d12.alloc))) { d12_shutdown(); return 0; }
    if (FAILED(s_d12.dev->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, s_d12.alloc, NULL, k_iid_d3d12_cmdlist, (void **)&s_d12.cmd))) { d12_shutdown(); return 0; }
    s_d12.cmd->Close();

    if (FAILED(s_d12.dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, k_iid_d3d12_fence, (void **)&s_d12.fence))) { d12_shutdown(); return 0; }
    s_d12.fence_ev = CreateEventA(NULL, FALSE, FALSE, NULL);
    if (!s_d12.fence_ev) { d12_shutdown(); return 0; }

    /* Descriptor heaps: 1 RTV, 1 DSV, 1025 SRVs, 9 Samplers */
    D3D12_DESCRIPTOR_HEAP_DESC hd;
    memset(&hd, 0, sizeof(hd));
    hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    hd.NumDescriptors = 1;
    if (FAILED(s_d12.dev->CreateDescriptorHeap(&hd, k_iid_d3d12_descheap, (void **)&s_d12.rtv_heap))) { d12_shutdown(); return 0; }

    hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
    hd.NumDescriptors = 1;
    if (FAILED(s_d12.dev->CreateDescriptorHeap(&hd, k_iid_d3d12_descheap, (void **)&s_d12.dsv_heap))) { d12_shutdown(); return 0; }

    hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    hd.NumDescriptors = PSZ_GPU_MAX_TEX_SLOTS + 1;
    hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
    if (FAILED(s_d12.dev->CreateDescriptorHeap(&hd, k_iid_d3d12_descheap, (void **)&s_d12.srv_heap))) { d12_shutdown(); return 0; }
    s_d12.srv_inc = s_d12.dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

    hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER;
    hd.NumDescriptors = 9;
    hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
    if (FAILED(s_d12.dev->CreateDescriptorHeap(&hd, k_iid_d3d12_descheap, (void **)&s_d12.samp_heap))) { d12_shutdown(); return 0; }
    s_d12.samp_inc = s_d12.dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);

    for (int u = 0; u < 3; u++) {
        for (int v = 0; v < 3; v++) {
            D3D12_SAMPLER_DESC sd;
            memset(&sd, 0, sizeof(sd));
            sd.Filter = D3D12_FILTER_MIN_MAG_MIP_POINT;
            sd.AddressU = d12_addr(u);
            sd.AddressV = d12_addr(v);
            sd.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            sd.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
            sd.MaxLOD = D3D12_FLOAT32_MAX;
            D3D12_CPU_DESCRIPTOR_HANDLE sh = s_d12.samp_heap->GetCPUDescriptorHandleForHeapStart();
            sh.ptr += (SIZE_T)(u * 3 + v) * (SIZE_T)s_d12.samp_inc;
            s_d12.dev->CreateSampler(&sd, sh);
        }
    }

    /* Root signature: param 0 = SRV table (t0), param 1 = Sampler table (s0) */
    D3D12_DESCRIPTOR_RANGE r_srv;
    memset(&r_srv, 0, sizeof(r_srv));
    r_srv.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
    r_srv.NumDescriptors = 1;
    r_srv.BaseShaderRegister = 0;
    r_srv.OffsetInDescriptorsFromTableStart = 0;

    D3D12_DESCRIPTOR_RANGE r_samp;
    memset(&r_samp, 0, sizeof(r_samp));
    r_samp.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
    r_samp.NumDescriptors = 1;
    r_samp.BaseShaderRegister = 0;
    r_samp.OffsetInDescriptorsFromTableStart = 0;

    D3D12_ROOT_PARAMETER rparams[2];
    memset(rparams, 0, sizeof(rparams));
    rparams[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rparams[0].DescriptorTable.NumDescriptorRanges = 1;
    rparams[0].DescriptorTable.pDescriptorRanges = &r_srv;
    rparams[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

    rparams[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rparams[1].DescriptorTable.NumDescriptorRanges = 1;
    rparams[1].DescriptorTable.pDescriptorRanges = &r_samp;
    rparams[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

    D3D12_ROOT_SIGNATURE_DESC rsd;
    memset(&rsd, 0, sizeof(rsd));
    rsd.NumParameters = 2;
    rsd.pParameters = rparams;
    rsd.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    ID3DBlob *rs_blob = NULL;
    if (FAILED(fn_ser(&rsd, D3D_ROOT_SIGNATURE_VERSION_1, &rs_blob, NULL)) || !rs_blob) { d12_shutdown(); return 0; }
    HRESULT hr = s_d12.dev->CreateRootSignature(0, rs_blob->GetBufferPointer(), rs_blob->GetBufferSize(),
                                                k_iid_d3d12_rootsig, (void **)&s_d12.rsig);
    D12_RELEASE(rs_blob);
    if (FAILED(hr)) { d12_shutdown(); return 0; }

    ID3DBlob *vs_blob = NULL, *ps_blob = NULL;
    size_t slen = strlen(k_psz_d3d12_hlsl);
    if (FAILED(fn_compile(k_psz_d3d12_hlsl, slen, "psz3d.hlsl", NULL, NULL,
                          "vs_main", "vs_5_0", 0, 0, &vs_blob, NULL)) || !vs_blob) {
        d12_shutdown();
        return 0;
    }
    if (FAILED(fn_compile(k_psz_d3d12_hlsl, slen, "psz3d.hlsl", NULL, NULL,
                          "ps_main", "ps_5_0", 0, 0, &ps_blob, NULL)) || !ps_blob) {
        D12_RELEASE(vs_blob);
        d12_shutdown();
        return 0;
    }

    D3D12_INPUT_ELEMENT_DESC ied[3] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, (UINT)offsetof(PszGpuVert, x),   D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       0, (UINT)offsetof(PszGpuVert, u),   D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
        { "COLOR",    0, DXGI_FORMAT_R8G8B8A8_UNORM,     0, (UINT)offsetof(PszGpuVert, col), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    };

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pd;
    memset(&pd, 0, sizeof(pd));
    pd.pRootSignature = s_d12.rsig;
    pd.VS.pShaderBytecode = vs_blob->GetBufferPointer();
    pd.VS.BytecodeLength  = vs_blob->GetBufferSize();
    pd.PS.pShaderBytecode = ps_blob->GetBufferPointer();
    pd.PS.BytecodeLength  = ps_blob->GetBufferSize();
    pd.BlendState.RenderTarget[0].BlendEnable = FALSE;
    pd.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
    pd.SampleMask = 0xffffffffu;
    pd.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
    pd.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
    pd.RasterizerState.DepthClipEnable = TRUE;
    pd.DepthStencilState.DepthEnable = TRUE;
    pd.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
    pd.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;
    pd.InputLayout.pInputElementDescs = ied;
    pd.InputLayout.NumElements = 3;
    pd.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pd.NumRenderTargets = 1;
    pd.RTVFormats[0] = DXGI_FORMAT_B8G8R8A8_UNORM;
    pd.DSVFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
    pd.SampleDesc.Count = 1;

    HRESULT hr1 = s_d12.dev->CreateGraphicsPipelineState(&pd, k_iid_d3d12_pso, (void **)&s_d12.pso_opaque);

    pd.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO;
    pd.BlendState.RenderTarget[0].BlendEnable = TRUE;
    pd.BlendState.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;
    pd.BlendState.RenderTarget[0].DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
    pd.BlendState.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;
    pd.BlendState.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;
    pd.BlendState.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
    pd.BlendState.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;
    HRESULT hr2 = s_d12.dev->CreateGraphicsPipelineState(&pd, k_iid_d3d12_pso, (void **)&s_d12.pso_blend);
    pd.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
    HRESULT hr3 = s_d12.dev->CreateGraphicsPipelineState(&pd, k_iid_d3d12_pso, (void **)&s_d12.pso_blend_dw);

    D12_RELEASE(vs_blob);
    D12_RELEASE(ps_blob);
    if (FAILED(hr1) || FAILED(hr2) || FAILED(hr3)) { d12_shutdown(); return 0; }

    if (!d12_create_buf((uint64_t)PSZ_GPU_MAX_3D_VERTS * sizeof(PszGpuVert),
                        D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ,
                        &s_d12.vbuf, &s_d12.vbuf_ptr)) { d12_shutdown(); return 0; }
    if (!d12_create_buf(D12_UPLOAD_BUF_BYTES,
                        D3D12_HEAP_TYPE_UPLOAD, D3D12_RESOURCE_STATE_GENERIC_READ,
                        &s_d12.up_buf, &s_d12.up_ptr)) { d12_shutdown(); return 0; }
    if (!d12_create_buf(D12_READBACK_BUF_BYTES,
                        D3D12_HEAP_TYPE_READBACK, D3D12_RESOURCE_STATE_COPY_DEST,
                        &s_d12.rb_buf, &s_d12.rb_ptr)) { d12_shutdown(); return 0; }

    uint32_t white = 0xffffffffu;
    d12_upload_slot_internal(PSZ_GPU_MAX_TEX_SLOTS, 1, 1, &white, PSZ_GPU_ADDR_CLAMP, PSZ_GPU_ADDR_CLAMP);

    s_d12.inited = 1;
    return 1;
}

static void d12_upload_texture(int slot, int w, int h, const uint32_t *rgba,
                               int addr_u, int addr_v) {
    if (!s_d12.inited || slot < 0 || slot >= PSZ_GPU_MAX_TEX_SLOTS) return;
    d12_upload_slot_internal(slot, w, h, rgba, addr_u, addr_v);
}

static int d12_render_frame(int w, int h, uint32_t clear_argb,
                            const PszGpuVert *verts, uint32_t vert_cnt,
                            const PszGpuBatch *batches, uint32_t batch_cnt,
                            uint32_t *out_argb) {
    if (!s_d12.inited || w <= 0 || h <= 0 || !out_argb) return 0;
    if (!d12_ensure_rt(w, h)) return 0;

    if (vert_cnt > 0) {
        memcpy(s_d12.vbuf_ptr, verts, (size_t)vert_cnt * sizeof(PszGpuVert));
    }

    s_d12.alloc->Reset();
    s_d12.cmd->Reset(s_d12.alloc, s_d12.pso_opaque);

    D3D12_CPU_DESCRIPTOR_HANDLE rtv = s_d12.rtv_heap->GetCPUDescriptorHandleForHeapStart();
    D3D12_CPU_DESCRIPTOR_HANDLE dsv = s_d12.dsv_heap->GetCPUDescriptorHandleForHeapStart();

    float ca = (float)(clear_argb >> 24) * (1.0f / 255.0f);
    float clr[4] = {
        (float)((clear_argb >> 16) & 0xffu) * (1.0f / 255.0f) * ca,
        (float)((clear_argb >> 8) & 0xffu)  * (1.0f / 255.0f) * ca,
        (float)(clear_argb & 0xffu)         * (1.0f / 255.0f) * ca,
        ca
    };
    s_d12.cmd->OMSetRenderTargets(1, &rtv, FALSE, &dsv);
    s_d12.cmd->ClearRenderTargetView(rtv, clr, 0, NULL);
    s_d12.cmd->ClearDepthStencilView(dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, NULL);

    D3D12_VIEWPORT vp = { 0.0f, 0.0f, (float)w, (float)h, 0.0f, 1.0f };
    D3D12_RECT sc = { 0, 0, (LONG)w, (LONG)h };
    s_d12.cmd->RSSetViewports(1, &vp);
    s_d12.cmd->RSSetScissorRects(1, &sc);

    if (vert_cnt > 0 && batch_cnt > 0) {
        ID3D12DescriptorHeap *heaps[2] = { s_d12.srv_heap, s_d12.samp_heap };
        s_d12.cmd->SetDescriptorHeaps(2, heaps);
        s_d12.cmd->SetGraphicsRootSignature(s_d12.rsig);

        D3D12_VERTEX_BUFFER_VIEW vbv;
        vbv.BufferLocation = s_d12.vbuf->GetGPUVirtualAddress();
        vbv.SizeInBytes = vert_cnt * (UINT)sizeof(PszGpuVert);
        vbv.StrideInBytes = (UINT)sizeof(PszGpuVert);
        s_d12.cmd->IASetVertexBuffers(0, 1, &vbv);
        s_d12.cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        D3D12_GPU_DESCRIPTOR_HANDLE srv_base = s_d12.srv_heap->GetGPUDescriptorHandleForHeapStart();
        D3D12_GPU_DESCRIPTOR_HANDLE samp_base = s_d12.samp_heap->GetGPUDescriptorHandleForHeapStart();

        int cur_pso = 0, cur_slot = -2, cur_samp = -1;
        for (uint32_t bi = 0; bi < batch_cnt; bi++) {
            const PszGpuBatch *b = &batches[bi];
            if (b->vert_count == 0) continue;
            int want_pso = (b->pass_mode == 0u) ? 0 : (b->depth_write ? 2 : 1);
            if (want_pso != cur_pso) {
                cur_pso = want_pso;
                ID3D12PipelineState *pso = (want_pso == 0) ? s_d12.pso_opaque
                                         : (want_pso == 2 ? s_d12.pso_blend_dw : s_d12.pso_blend);
                s_d12.cmd->SetPipelineState(pso);
            }
            int slot = (b->tex_slot >= 0 && b->tex_slot < PSZ_GPU_MAX_TEX_SLOTS && s_d12.tex_res[b->tex_slot])
                     ? (int)b->tex_slot : PSZ_GPU_MAX_TEX_SLOTS;
            int samp = (slot < PSZ_GPU_MAX_TEX_SLOTS) ? (int)s_d12.tex_samp[slot] : 0;
            if (slot != cur_slot) {
                cur_slot = slot;
                D3D12_GPU_DESCRIPTOR_HANDLE gh = srv_base;
                gh.ptr += (UINT64)slot * (UINT64)s_d12.srv_inc;
                s_d12.cmd->SetGraphicsRootDescriptorTable(0, gh);
            }
            if (samp != cur_samp) {
                cur_samp = samp;
                D3D12_GPU_DESCRIPTOR_HANDLE gh = samp_base;
                gh.ptr += (UINT64)samp * (UINT64)s_d12.samp_inc;
                s_d12.cmd->SetGraphicsRootDescriptorTable(1, gh);
            }
            s_d12.cmd->DrawInstanced(b->vert_count, 1, b->first_vert, 0);
        }
    }

    D3D12_RESOURCE_BARRIER b1;
    memset(&b1, 0, sizeof(b1));
    b1.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b1.Transition.pResource = s_d12.rt_res;
    b1.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b1.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
    b1.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_SOURCE;
    s_d12.cmd->ResourceBarrier(1, &b1);

    uint32_t row_pitch = D12_ALIGN((uint32_t)w * 4u, D3D12_TEXTURE_DATA_PITCH_ALIGNMENT);
    D3D12_TEXTURE_COPY_LOCATION dloc;
    memset(&dloc, 0, sizeof(dloc));
    dloc.pResource = s_d12.rb_buf;
    dloc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    dloc.PlacedFootprint.Offset = 0;
    dloc.PlacedFootprint.Footprint.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    dloc.PlacedFootprint.Footprint.Width = (UINT)w;
    dloc.PlacedFootprint.Footprint.Height = (UINT)h;
    dloc.PlacedFootprint.Footprint.Depth = 1;
    dloc.PlacedFootprint.Footprint.RowPitch = row_pitch;

    D3D12_TEXTURE_COPY_LOCATION sloc;
    memset(&sloc, 0, sizeof(sloc));
    sloc.pResource = s_d12.rt_res;
    sloc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    sloc.SubresourceIndex = 0;
    s_d12.cmd->CopyTextureRegion(&dloc, 0, 0, 0, &sloc, NULL);

    D3D12_RESOURCE_BARRIER b2 = b1;
    b2.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_SOURCE;
    b2.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
    s_d12.cmd->ResourceBarrier(1, &b2);

    s_d12.cmd->Close();
    ID3D12CommandList *cl[1] = { s_d12.cmd };
    s_d12.queue->ExecuteCommandLists(1, cl);
    d12_wait_gpu();

    const uint8_t *src = (const uint8_t *)s_d12.rb_ptr;
    size_t row_bytes = (size_t)w * 4u;
    if (row_pitch == (uint32_t)row_bytes) {
        memcpy(out_argb, src, row_bytes * (size_t)h);
    } else {
        for (int y = 0; y < h; y++) {
            memcpy(out_argb + (size_t)y * (size_t)w, src + (size_t)y * row_pitch, row_bytes);
        }
    }
    return 1;
}

extern "C" const PszGpuOps g_psz_gpu_d3d12 = {
    PSZ_GPU_D3D12,
    "D3D12",
    "DIRECTX 12",
    "direct3d12",
    d12_init,
    d12_shutdown,
    d12_upload_texture,
    d12_clear_textures,
    d12_render_frame,
};

#endif /* _WIN32 */
