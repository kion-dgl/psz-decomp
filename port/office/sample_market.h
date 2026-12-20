/* Offline only. Sample the animated models missing from the Godot level
 * before GX clips or culls their triangles. No screen pixels are recorded. */
#include "psz_frontend_state.h"
static int sample_mag;

/* Run the existing isolated Human character creation test, changing just
 * the color selection on the Mag row. Each run has its own blank save. */
static uint16_t sample_buttons(w2c_psz__game *game, uint16_t keys) {
    if (keys!=128 || !sample_mag) return keys;
    uint32_t ptr=w2c_psz__game_psz_port_query_frontend_ui(game);
    const PszFrontendUiState *fe=(const void *)(w2c_psz__game_memory(game)->data+ptr);
    if (fe->gs==9 && fe->page_id==1 && fe->cursor==5 && fe->cc_mag_col!=sample_mag)
        return 16; /* right instead of down */
    return keys;
}

static void sample_market(const uint8_t *ram, const GxVert *a, const GxVert *b, const GxVert *c) {
    /* The first playable s00e_sa1 view has the same projection on all
     * aspects. Ignore character creation, the title and story artwork. */
    if (fabsf(g_gx.mtx_proj[0]-1.795f)>.005f || fabsf(g_gx.mtx_proj[5]-2.463f)>.005f) return;
    /* US ROM material bindings for the initial Human city visit. */
    static const uint32_t materials[]={
        0x15231900,0x15231a20,0x15231b40, /* clerks */
        0x16331b60,0x15b31c80,0x15b31d20,0x15231dc0, /* residents, birds */
        0x552f1f40, /* wheels */
        0x59a35e00,0x59b35f00, /* light shafts and clouds */
        0x16432020, /* HUmar city idle */
        0x05b364c0 /* starter Mag */
    };
    static FILE *file;
    static uint32_t last_frame[SDL_arraysize(materials)];
    uint32_t tex=g_gx.teximage_param;
    unsigned slot=0;
    while (slot<SDL_arraysize(materials) && materials[slot]!=tex) ++slot;
    if (slot==SDL_arraysize(materials) || (sample_mag && slot!=11)) return;
    if (!file) {
        file=fopen("market.bin","wb");
        if (!file) { perror("market.bin"); exit(1); }
    }
    /* Stream one texture, then a sequence of poses per material. */
    if (last_frame[slot]!=g_gx.swap_count) {
        int first=!last_frame[slot];
        last_frame[slot]=g_gx.swap_count;
        uint32_t header[]={first?0:1,slot+sample_mag};
        fwrite(header,sizeof(header),1,file);
        if (first) {
            GxTexCtx ctx;
            gx_prepare_tex_ctx(&ctx,ram,tex,g_gx.pltt_base);
            uint32_t size[]={ctx.tw,ctx.th};
            fwrite(size,sizeof(size),1,file);
            for (int y=0;y<ctx.th;y++) for (int x=0;x<ctx.tw;x++) {
                uint32_t p=gx_sample_tex_fast(&ctx,x+.5f,y+.5f);
                unsigned alpha=(g_gx.poly_attr>>16)&31;
                uint8_t rgba[]={p>>16,p>>8,p,(p>>24)*alpha/31};
                fwrite(rgba,4,1,file);
            }
        }
    }
    uint32_t triangle=3;
    fwrite(&triangle,4,1,file);
    fwrite(a,sizeof(*a),1,file);
    fwrite(b,sizeof(*b),1,file);
    fwrite(c,sizeof(*c),1,file);
    if (ferror(file)) { perror("market.bin"); exit(1); }
}
