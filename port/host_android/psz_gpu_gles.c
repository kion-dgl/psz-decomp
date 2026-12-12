/* Headless EGL + OpenGL ES 3.0 Hardware 3D Backend for Phantasy Star Zero (Android).
 *
 * Creates a headless 1x1 EGL Pbuffer context on the calling game thread and renders DS 3D
 * scenes into an offscreen RGBA8 + DEPTH24_STENCIL8 FBO with hardware alpha-test Pass 0
 * and premultiplied SrcOver Pass 1. Swaps B/R in the fragment shader + negates Y in the
 * vertex shader so glReadPixels(..., GL_RGBA, GL_UNSIGNED_BYTE) outputs premultiplied
 * ARGB8888 top-down directly into g_gx.fb_front with zero CPU swizzle or flip.
 */
#ifdef __ANDROID__

#include "gpu/psz_gpu_types.h"

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define GLES_LOGI(...) __android_log_print(ANDROID_LOG_INFO,  "PSZ_GLES", __VA_ARGS__)
#define GLES_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "PSZ_GLES", __VA_ARGS__)

typedef struct {
    int        inited;
    EGLDisplay dpy;
    EGLContext ctx;
    EGLSurface surf;
    GLuint     prog;
    GLuint     vao;
    GLuint     vbo;
    GLuint     fbo;
    GLuint     color_tex;
    GLuint     depth_rb;
    int        rt_w;
    int        rt_h;
    GLuint     white_tex;
    GLuint     tex_ids[PSZ_GPU_MAX_TEX_SLOTS];
} PszGlesState;

static PszGlesState s_gles;

static int gles_ensure_current(void) {
    if (!s_gles.inited || s_gles.dpy == EGL_NO_DISPLAY || s_gles.ctx == EGL_NO_CONTEXT) return 0;
    if (eglGetCurrentContext() != s_gles.ctx) {
        if (!eglMakeCurrent(s_gles.dpy, s_gles.surf, s_gles.surf, s_gles.ctx)) {
            return 0;
        }
    }
    return 1;
}

static GLint gles_wrap_mode(int addr) {
    if (addr == PSZ_GPU_ADDR_REPEAT) return GL_REPEAT;
    if (addr == PSZ_GPU_ADDR_MIRROR) return GL_MIRRORED_REPEAT;
    return GL_CLAMP_TO_EDGE;
}

static GLuint gles_compile_shader(GLenum type, const char *src) {
    GLuint sh = glCreateShader(type);
    if (!sh) return 0;
    glShaderSource(sh, 1, &src, NULL);
    glCompileShader(sh);
    GLint ok = 0;
    glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[256];
        glGetShaderInfoLog(sh, (GLsizei)sizeof(log), NULL, log);
        GLES_LOGE("Shader compile failed: %s", log);
        glDeleteShader(sh);
        return 0;
    }
    return sh;
}

static int gles_ensure_fbo(int w, int h) {
    if (s_gles.fbo && s_gles.rt_w == w && s_gles.rt_h == h) return 1;
    if (s_gles.color_tex) { glDeleteTextures(1, &s_gles.color_tex); s_gles.color_tex = 0; }
    if (s_gles.depth_rb)  { glDeleteRenderbuffers(1, &s_gles.depth_rb); s_gles.depth_rb = 0; }
    if (!s_gles.fbo)      { glGenFramebuffers(1, &s_gles.fbo); }

    glBindFramebuffer(GL_FRAMEBUFFER, s_gles.fbo);

    glGenTextures(1, &s_gles.color_tex);
    glBindTexture(GL_TEXTURE_2D, s_gles.color_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_gles.color_tex, 0);

    glGenRenderbuffers(1, &s_gles.depth_rb);
    glBindRenderbuffer(GL_RENDERBUFFER, s_gles.depth_rb);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, s_gles.depth_rb);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        GLES_LOGE("FBO incomplete (%dx%d)", w, h);
        return 0;
    }
    s_gles.rt_w = w;
    s_gles.rt_h = h;
    return 1;
}

static void gles_shutdown(void) {
    if (s_gles.dpy != EGL_NO_DISPLAY) {
        if (s_gles.ctx != EGL_NO_CONTEXT && s_gles.surf != EGL_NO_SURFACE &&
            eglMakeCurrent(s_gles.dpy, s_gles.surf, s_gles.surf, s_gles.ctx)) {
            for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
                if (s_gles.tex_ids[i]) glDeleteTextures(1, &s_gles.tex_ids[i]);
            }
            if (s_gles.white_tex) glDeleteTextures(1, &s_gles.white_tex);
            if (s_gles.color_tex) glDeleteTextures(1, &s_gles.color_tex);
            if (s_gles.depth_rb)  glDeleteRenderbuffers(1, &s_gles.depth_rb);
            if (s_gles.fbo)       glDeleteFramebuffers(1, &s_gles.fbo);
            if (s_gles.vbo)       glDeleteBuffers(1, &s_gles.vbo);
            if (s_gles.vao)       glDeleteVertexArrays(1, &s_gles.vao);
            if (s_gles.prog)      glDeleteProgram(s_gles.prog);
            eglMakeCurrent(s_gles.dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        }
        if (s_gles.ctx != EGL_NO_CONTEXT) eglDestroyContext(s_gles.dpy, s_gles.ctx);
        if (s_gles.surf != EGL_NO_SURFACE) eglDestroySurface(s_gles.dpy, s_gles.surf);
        eglTerminate(s_gles.dpy);
    }
    memset(&s_gles, 0, sizeof(s_gles));
    s_gles.dpy = EGL_NO_DISPLAY;
    s_gles.ctx = EGL_NO_CONTEXT;
    s_gles.surf = EGL_NO_SURFACE;
}

static int gles_init(void) {
    if (s_gles.inited) return 1;
    memset(&s_gles, 0, sizeof(s_gles));
    s_gles.dpy = EGL_NO_DISPLAY;
    s_gles.ctx = EGL_NO_CONTEXT;
    s_gles.surf = EGL_NO_SURFACE;

    s_gles.dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (s_gles.dpy == EGL_NO_DISPLAY) return 0;
    if (!eglInitialize(s_gles.dpy, NULL, NULL)) { gles_shutdown(); return 0; }

    static const EGLint k_cfg_attr[] = {
        EGL_SURFACE_TYPE,    EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,        8,
        EGL_GREEN_SIZE,      8,
        EGL_BLUE_SIZE,       8,
        EGL_ALPHA_SIZE,      8,
        EGL_NONE
    };
    EGLConfig cfg = NULL;
    EGLint ncfg = 0;
    if (!eglChooseConfig(s_gles.dpy, k_cfg_attr, &cfg, 1, &ncfg) || ncfg < 1) {
        gles_shutdown();
        return 0;
    }

    static const EGLint k_pb_attr[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    s_gles.surf = eglCreatePbufferSurface(s_gles.dpy, cfg, k_pb_attr);
    if (s_gles.surf == EGL_NO_SURFACE) { gles_shutdown(); return 0; }

    static const EGLint k_ctx_attr[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    s_gles.ctx = eglCreateContext(s_gles.dpy, cfg, EGL_NO_CONTEXT, k_ctx_attr);
    if (s_gles.ctx == EGL_NO_CONTEXT) { gles_shutdown(); return 0; }

    if (!eglMakeCurrent(s_gles.dpy, s_gles.surf, s_gles.surf, s_gles.ctx)) {
        gles_shutdown();
        return 0;
    }

    /* Use highp float in BOTH VS and FS: ARM Mali-G52 (Helio G88) implements mediump as true FP16,
     * which quantizes DS repeated UVs and alpha threshold 0.004 and causes varying mismatch artifacts (#86). */
    static const char *k_vs =
        "#version 300 es\n"
        "precision highp float;\n"
        "layout(location = 0) in vec4 a_pos;\n"
        "layout(location = 1) in vec2 a_uv;\n"
        "layout(location = 2) in vec4 a_col;\n"
        "out vec2 v_uv;\n"
        "out vec4 v_col;\n"
        "void main() {\n"
        "    gl_Position = vec4(a_pos.x, -a_pos.y, a_pos.z, a_pos.w);\n"
        "    v_uv = a_uv;\n"
        "    v_col = a_col;\n"
        "}\n";

    /* Swap B/R so GL_RGBA readPixels writes premultiplied ARGB8888 directly into g_gx.fb_front */
    static const char *k_fs =
        "#version 300 es\n"
        "precision highp float;\n"
        "uniform sampler2D u_tex;\n"
        "in vec2 v_uv;\n"
        "in vec4 v_col;\n"
        "out vec4 o_col;\n"
        "void main() {\n"
        "    vec4 c = texture(u_tex, v_uv) * v_col;\n"
        "    if (c.a < 0.004) discard;\n"
        "    o_col = vec4(c.b * c.a, c.g * c.a, c.r * c.a, c.a);\n"
        "}\n";

    GLuint vs = gles_compile_shader(GL_VERTEX_SHADER, k_vs);
    GLuint fs = gles_compile_shader(GL_FRAGMENT_SHADER, k_fs);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        gles_shutdown();
        return 0;
    }
    s_gles.prog = glCreateProgram();
    glAttachShader(s_gles.prog, vs);
    glAttachShader(s_gles.prog, fs);
    glLinkProgram(s_gles.prog);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = 0;
    glGetProgramiv(s_gles.prog, GL_LINK_STATUS, &linked);
    if (!linked) { gles_shutdown(); return 0; }

    glUseProgram(s_gles.prog);
    glUniform1i(glGetUniformLocation(s_gles.prog, "u_tex"), 0);

    glGenVertexArrays(1, &s_gles.vao);
    glBindVertexArray(s_gles.vao);
    glGenBuffers(1, &s_gles.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, s_gles.vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(PSZ_GPU_MAX_3D_VERTS * sizeof(PszGpuVert)), NULL, GL_STREAM_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, (GLsizei)sizeof(PszGpuVert), (const void *)offsetof(PszGpuVert, x));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, (GLsizei)sizeof(PszGpuVert), (const void *)offsetof(PszGpuVert, u));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, (GLsizei)sizeof(PszGpuVert), (const void *)offsetof(PszGpuVert, col));

    uint32_t white = 0xffffffffu;
    glGenTextures(1, &s_gles.white_tex);
    glBindTexture(GL_TEXTURE_2D, s_gles.white_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    s_gles.inited = 1;
    GLES_LOGI("OpenGL ES 3.0 headless 3D renderer initialized (%s)", (const char *)glGetString(GL_RENDERER));
    return 1;
}

static void gles_upload_texture(int slot, int w, int h, const uint32_t *rgba,
                                int addr_u, int addr_v) {
    if (slot < 0 || slot >= PSZ_GPU_MAX_TEX_SLOTS || !gles_ensure_current()) return;
    if (!s_gles.tex_ids[slot]) glGenTextures(1, &s_gles.tex_ids[slot]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, s_gles.tex_ids[slot]);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, gles_wrap_mode(addr_u));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, gles_wrap_mode(addr_v));
}

static void gles_clear_textures(void) {
    if (!gles_ensure_current()) return;
    for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
        if (s_gles.tex_ids[i]) {
            glDeleteTextures(1, &s_gles.tex_ids[i]);
            s_gles.tex_ids[i] = 0;
        }
    }
}

static int gles_render_frame(int w, int h, uint32_t clear_argb,
                             const PszGpuVert *verts, uint32_t vert_cnt,
                             const PszGpuBatch *batches, uint32_t batch_cnt,
                             uint32_t *out_argb) {
    if (w <= 0 || h <= 0 || !out_argb || !gles_ensure_current()) return 0;
    if (!gles_ensure_fbo(w, h)) return 0;

    glBindFramebuffer(GL_FRAMEBUFFER, s_gles.fbo);
    glViewport(0, 0, w, h);

    float ca = (float)(clear_argb >> 24) * (1.0f / 255.0f);
    float cr = (float)((clear_argb >> 16) & 0xffu) * (1.0f / 255.0f) * ca;
    float cg = (float)((clear_argb >> 8) & 0xffu)  * (1.0f / 255.0f) * ca;
    float cb = (float)(clear_argb & 0xffu)         * (1.0f / 255.0f) * ca;
    glDepthMask(GL_TRUE);
    glClearColor(cb, cg, cr, ca); /* B/R swapped to match fragment shader ARGB8888 layout */
    glClearDepthf(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (vert_cnt > 0 && batch_cnt > 0) {
        glDisable(GL_CULL_FACE);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glBlendEquation(GL_FUNC_ADD);
        glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

        glUseProgram(s_gles.prog);
        glBindVertexArray(s_gles.vao);
        glBindBuffer(GL_ARRAY_BUFFER, s_gles.vbo);
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(vert_cnt * sizeof(PszGpuVert)), verts, GL_STREAM_DRAW);
        glActiveTexture(GL_TEXTURE0);

        int cur_pass = -1, cur_dw = -1;
        GLuint cur_tex = 0;

        for (uint32_t bi = 0; bi < batch_cnt; bi++) {
            const PszGpuBatch *b = &batches[bi];
            if (b->vert_count == 0) continue;
            if ((int)b->pass_mode != cur_pass) {
                cur_pass = (int)b->pass_mode;
                if (cur_pass == 0) glDisable(GL_BLEND);
                else               glEnable(GL_BLEND);
            }
            if ((int)b->depth_write != cur_dw) {
                cur_dw = (int)b->depth_write;
                glDepthMask(cur_dw ? GL_TRUE : GL_FALSE);
            }
            GLuint tex = (b->tex_slot >= 0 && b->tex_slot < PSZ_GPU_MAX_TEX_SLOTS && s_gles.tex_ids[b->tex_slot])
                       ? s_gles.tex_ids[b->tex_slot] : s_gles.white_tex;
            if (tex != cur_tex) {
                cur_tex = tex;
                glBindTexture(GL_TEXTURE_2D, tex);
            }
            glDrawArrays(GL_TRIANGLES, (GLint)b->first_vert, (GLsizei)b->vert_count);
        }
    }

    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glPixelStorei(GL_PACK_ROW_LENGTH, 0);
    glFinish();
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, out_argb);
    return 1;
}

const PszGpuOps g_psz_gpu_gles3 = {
    PSZ_GPU_GLES3,
    "GLES3",
    "OPENGL ES 3.0",
    NULL,
    gles_init,
    gles_shutdown,
    gles_upload_texture,
    gles_clear_textures,
    gles_render_frame,
};

#endif /* __ANDROID__ */
