/* Read-only NitroFS inputs. All slices are bounded, including nested
 * dictionaries. A bad input unwinds just the temporary pack, never the game.
 * See src/arm9/FUN_020c51dc.c for the PSZ PRS format. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct StoryBake StoryBake;
typedef struct { StoryBake *b; const uint8_t *p; size_t n; } StoryData;
typedef int (*StoryRead)(void *, const char *, const uint8_t **, size_t *);
struct StoryBake {
    StoryRead read;
    void *context;
    FILE *out;
    unsigned count;
    size_t used, written;
    uint8_t *arena;
    jmp_buf abort_build;
    char source[112];
};
#define STORY_WORK_BYTES (32u*1024*1024)
#define SB_CHECK(b,ok) do { if (!(ok)) { \
    fprintf(stderr,"[story] %s, %s:%d (%s)\n",(b)->source,__func__,__LINE__,#ok); \
    longjmp((b)->abort_build,1); } } while (0)

static void *sb_alloc(StoryBake *b, size_t bytes) {
    SB_CHECK(b, bytes<=STORY_WORK_BYTES-b->used);
    void *ptr=b->arena+b->used;
    b->used+=(bytes+15)&~(size_t)15;
    return ptr;
}
static StoryData sb_part(StoryData a, size_t off, size_t n) {
    SB_CHECK(a.b,off<=a.n && n<=a.n-off);
    return (StoryData){a.b,a.p+off,n};
}
static StoryData sb_tail(StoryData a, size_t off) { return sb_part(a,off,a.n-off); }
static int sb_tag(StoryData a,const char *s) { return a.n>=4 && !memcmp(a.p,s,4); }
static uint8_t sb8(StoryData a,size_t i) { SB_CHECK(a.b,i<a.n); return a.p[i]; }
static uint16_t sb16(StoryData a,size_t i) {
    uint16_t v; memcpy(&v,sb_part(a,i,2).p,2); return SDL_SwapLE16(v);
}
static uint32_t sb32(StoryData a,size_t i) {
    uint32_t v; memcpy(&v,sb_part(a,i,4).p,4); return SDL_SwapLE32(v);
}
static float sb_fx(StoryData a,size_t i) { return (int32_t)sb32(a,i)/4096.f; }
static float sb_half(StoryData a,size_t i) { return (int16_t)sb16(a,i)/4096.f; }

typedef struct { StoryData src; size_t pos; unsigned bits; } StoryStream;
static int sb_byte(StoryStream *s) { return sb8(s->src,s->pos++)^0x95; }
static int sb_bit(StoryStream *s) {
    if (s->bits==1) s->bits=256u+sb_byte(s);
    int bit=s->bits&1; s->bits>>=1;
    return bit;
}
static StoryData sb_prs(StoryData src,size_t cap) {
    StoryStream s={src,0,1};
    SB_CHECK(src.b,cap && cap<=4*1024*1024);
    uint8_t *out=sb_alloc(src.b,cap);
    size_t n=0;
    for (;;) {
        if (sb_bit(&s)) {
            SB_CHECK(src.b,n<cap);
            out[n++]=sb_byte(&s);
            continue;
        }
        size_t distance,run;
        if (sb_bit(&s)) {
            unsigned word=sb_byte(&s);
            word|=sb_byte(&s)<<8;
            if (!word) break;
            distance=8192-(word>>3);
            run=(word&7)?2+(word&7):10+sb_byte(&s);
        } else {
            run=2+2*sb_bit(&s);
            run+=sb_bit(&s);
            distance=256-sb_byte(&s);
        }
        SB_CHECK(src.b,distance<=n && run<=cap-n);
        while (run--) { out[n]=out[n-distance]; n++; }
    }
    return (StoryData){src.b,out,n};
}
static StoryData sb_file(StoryBake *b,const char *path) {
    StoryData a={.b=b};
    SDL_strlcpy(b->source,path,sizeof b->source);
    SB_CHECK(b,b->read(b->context,path,&a.p,&a.n) && a.p && a.n);
    if (sb_tag(a,"ZPR")) return sb_prs(sb_tail(a,16),sb32(a,8));
    return a;
}
static StoryData sb_entry(StoryData arc,unsigned i) {
    if (sb_tag(arc,"ZARC")) {
        SB_CHECK(arc.b,i<sb32(arc,16) && i<4096);
        unsigned pos=32+i*64;
        StoryData a=sb_part(arc,sb32(arc,pos),sb32(arc,pos+4));
        unsigned n=sb32(arc,pos+8);
        return n?sb_prs(a,n):a;
    }
    SB_CHECK(arc.b,sb_tag(arc,"NARC") && i<sb16(arc,24));
    StoryData names=sb_tail(arc,16ull+sb32(arc,20));
    StoryData data=sb_tail(names,8ull+sb32(names,4));
    size_t pos=sb32(arc,28+8*i);
    return sb_part(data,pos,sb32(arc,32+8*i)-pos);
}
static StoryData sb_block(StoryData file,const char *tag) {
    unsigned count=sb16(file,14);
    for (unsigned i=0;i<count;i++) {
        StoryData a=sb_tail(file,sb32(file,16+i*4));
        if (sb_tag(a,tag)) return sb_part(a,0,sb32(a,4));
    }
    SB_CHECK(file.b,0 && "missing Nitro block");
    return file;
}
static StoryData sb_dict(StoryData table,unsigned i) {
    SB_CHECK(table.b,i<sb8(table,1));
    StoryData entries=sb_tail(table,sb16(table,6));
    size_t w=sb16(entries,0);
    return sb_part(entries,4+i*w,w);
}
static const char *sb_name(StoryData table,unsigned i) {
    StoryData entries=sb_tail(table,sb16(table,6));
    return (const char *)sb_part(entries,sb16(entries,2)+16*i,16).p;
}
static StoryData sb_first(StoryData file,const char *tag) {
    StoryData a=sb_block(file,tag);
    return sb_tail(a,sb32(sb_dict(sb_tail(a,8),0),0));
}
static void sb_write(StoryBake *b,const void *p,size_t n) {
    SB_CHECK(b,n<=256u*1024*1024-b->written);
    SB_CHECK(b,fwrite(p,1,n,b->out)==n);
    b->written+=n;
}
