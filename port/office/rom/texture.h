/* Convert Nitro texture pages to the renderer's little endian RGBA.
 * See also the 4x4 modes in port/host_mac/psz_gx3d.h. */
typedef struct { uint32_t *pixels; int w,h; } StoryMap;
static uint32_t sb_color(unsigned c) {
    return 0xff000000u|((c&31)*255/31)|(((c>>5&31)*255/31)<<8)|(((c>>10&31)*255/31)<<16);
}
static unsigned sb_mix(unsigned a,unsigned b,unsigned w) {
    return (((a&0xff00ff)*w+(b&0xff00ff)*(8-w))>>3&0xff00ff) |
           (((a&0xff00)*w+(b&0xff00)*(8-w))>>3&0xff00) | 0xff000000;
}
static int sb_lookup(StoryData dict,const char *name) {
    if (!name || sb8(dict,1)==1) return 0;
    for (int i=0;i<sb8(dict,1);i++)
        if (!strncmp(sb_name(dict,i),name,16)) return i;
    return -1;
}
static StoryMap sb_texture(StoryData tex,const char *name,const char *palette,int mirror) {
    StoryData images=sb_tail(tex,sb16(tex,14));
    StoryData palettes=sb_tail(tex,sb32(tex,52));
    int ti=sb_lookup(images,name), pi=sb_lookup(palettes,palette);
    SB_CHECK(tex.b,ti>=0);
    uint32_t info=sb32(sb_dict(images,ti),0);
    int fmt=(info>>26)&7, w=8<<(info>>20&7), h=8<<(info>>23&7);
    int W=w*(1+(mirror&1)),H=h*(1+(mirror>>1&1));
    SB_CHECK(tex.b,W<=512 && H<=512 && fmt);
    size_t off=(info&65535)*8;
    StoryData pixels=sb_tail(tex,sb32(tex,fmt==5?36:20)+(uint64_t)off);
    StoryData colors=tex;
    if (fmt!=7) {
        SB_CHECK(tex.b,pi>=0);
        colors=sb_tail(tex,sb32(tex,56)+8ull*sb16(sb_dict(palettes,pi),0));
    }
    uint32_t *out=sb_alloc(tex.b,W*H*4);
    if (fmt==5) {
        StoryData modes=sb_tail(tex,sb32(tex,40)+off/2);
        int tile=0;
        for (int y=0;y<h;y+=4) for (int x=0;x<w;x+=4,tile++) {
            uint32_t bits=sb32(pixels,4*tile);
            int mode=sb16(modes,2*tile), start=4*(mode&16383);
            mode>>=14;
            uint32_t rgba[4]={0};
            int size=mode==2?4:mode==0?3:2;
            for (int j=0;j<size;j++) rgba[j]=sb_color(sb16(colors,start+2*j));
            if (mode==1) rgba[2]=sb_mix(rgba[0],rgba[1],4);
            if (mode==3) {
                rgba[2]=sb_mix(rgba[0],rgba[1],5);
                rgba[3]=sb_mix(rgba[0],rgba[1],3);
            }
            for (int j=0;j<16;j++,bits>>=2)
                out[(y+j/4)*W+x+j%4]=rgba[bits&3];
        }
    } else {
        for (int j=0;j<w*h;j++) {
            int index=0,alpha=255;
            if (fmt==7) {
                index=sb16(pixels,j*2);
                alpha=index&32768?255:0;
            } else if (fmt==1 || fmt==6) {
                int n=fmt==1?5:3, a=sb8(pixels,j);
                index=a&((1<<n)-1);
                alpha=(a>>n)*255/(255>>n);
            } else {
                int n=1<<(fmt-1), bit=j*n;
                index=(sb8(pixels,bit/8)>>(bit%8))&((1<<n)-1);
                if (!index && (info&(1<<29))) alpha=0;
            }
            uint32_t col=sb_color(fmt==7?index:sb16(colors,index*2));
            out[(j/w)*W+j%w]=(col&0xffffff)|((uint32_t)alpha<<24);
        }
    }
    if (W>w) for (int y=0;y<h;y++) for (int x=w;x<W;x++) out[y*W+x]=out[y*W+W-1-x];
    if (H>h) for (int y=h;y<H;y++) memcpy(out+y*W,out+(H-y-1)*W,W*4);
    return (StoryMap){out,W,H};
}
