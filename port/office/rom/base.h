/* The compiled base contains geometry and the names of materials to bind.
 * The meshes that use retail textures are completed only on the client. */
static void sb_base_meshes(StoryBake *b,StoryData base) {
    unsigned count=sb32(base,0);
    base=sb_tail(base,4);
    for (unsigned i=0;i<count;i++) {
        const char *name=(const char *)sb_part(base,0,16).p;
        StoryData header=sb_part(base,16,40);
        size_t n=sb32(header,4),indices=sb32(header,8),frames=sb32(header,12)+sb32(header,16);
        size_t pixels=(size_t)sb32(header,20)*sb32(header,24);
        size_t bytes=4*(3*n*(1+frames)+indices);
        if (!*name) {
            sb_write(b,sb_part(base,16,40+4*pixels+bytes).p,40+4*pixels+bytes);
        } else {
            size_t mark=b->used;
            StoryData tex;
            if (!strncmp(name,"tentacle_04",16)) {
                tex=sb_entry(sb_file(b,"enemy/boss_octopus.narc"),80);
            } else {
                const char *path=!strncmp(name,"s08",3)?"scene/08/7/s087_na1.nsbtx":
                                 !strncmp(name,"s07",3)?"scene/07/a/s07a_sa1.nsbtx":
                                                        "scene/06/b/s06b_sa1.nsbtx";
                tex=sb_file(b,path);
            }
            char pal[21];
            snprintf(pal,sizeof pal,"%.16s_pl",name);
            StoryMap map=sb_texture(sb_block(tex,"TEX0"),name,pal,0);
            uint32_t size[2]={map.w,map.h};
            sb_write(b,header.p,20);sb_write(b,size,8);sb_write(b,header.p+28,12);
            sb_write(b,map.pixels,map.w*map.h*4);
            sb_write(b,sb_part(base,56+4*pixels,bytes).p,bytes);
            b->used=mark;
        }
        base=sb_tail(base,56+4*pixels+bytes);
        b->count++;
    }
    SB_CHECK(b,!base.n);
}

/* C24E's Latin NFTR page. Repack 9x9 glyphs into the existing proportional
 * atlas layout. Leave padding around the masks for linear filtering. */
static void sb_font(StoryBake *b) {
    size_t mark=b->used;
    StoryData font=sb_file(b,"font_u16_10x10.NFTR");
    SB_CHECK(b,sb_tag(font,"RTFN"));
    StoryData glyph=sb_tail(font,sb32(font,32)),map=sb_tail(font,sb32(font,40));
    SB_CHECK(b,sb8(glyph,0)==9 && sb8(glyph,1)==9 && sb16(glyph,2)==11 && sb8(glyph,6)==1);
    SB_CHECK(b,sb16(map,0)==32 && sb16(map,2)>=126 && sb16(map,4)==1);
    uint32_t advance[96]={0};
    uint32_t *atlas=sb_alloc(b,768*288*4);
    memset(atlas,0,768*288*4);
    for (int k=0;k<95;k++) {
        int id=sb16(map,12+k*2);
        if (id==65535) id=sb16(map,12+7*2); /* use apostrophe for the missing grave accent */
        StoryData tile=sb_part(glyph,8+id*11,11);
        int left=9,right=-1;
        for (int j=0;j<81;j++) if (tile.p[j/8]&(128>>(j%8))) {
            if (j%9<left) left=j%9;
            if (j%9>right) right=j%9;
        }
        advance[k]=right<0?11:4*(right-left+2);
        for (int j=0;j<81;j++) if (tile.p[j/8]&(128>>(j%8))) {
            int x=k%16*48+4+(j%9-left)*4,y=k/16*48+5+j/9*4;
            for (int a=0;a<4;a++) for (int c=0;c<4;c++) atlas[(y+a)*768+x+c]=0xffffffff;
        }
    }
    sb_write(b,advance,sizeof advance);
    sb_write(b,atlas,768*288*4);
    b->used=mark;
}
static void sb_build(StoryBake *b,StoryData base) {
    SB_CHECK(b,sb_tag(base,"PSZB") && sb32(base,4)==1);
    int count=sb32(base,8);
    SB_CHECK(b,count>0 && count<=96);
    StoryLocation locations[99];
    base=sb_tail(base,12);
    uint32_t header[]={0x4f5a5350,13,0,count};
    sb_write(b,header,sizeof header);
    for (int i=0;i<count+3;i++) {
        StoryLocation *p=locations+i;
        p->bg=sb32(base,0);p->mask=sb32(base,4);
        memcpy(p->name,sb_part(base,8,16).p,16);
        float xyz[4]; memcpy(xyz,sb_part(base,24,16).p,16);
        p->x=xyz[0];p->y=xyz[1];p->z=xyz[2];p->yaw=xyz[3];
        if (i>=3) sb_write(b,base.p,8);
        base=sb_tail(base,40);
    }
    float dist=hypotf(1.28003f,4.81958f);
    float camera[]={2.02002f,dist,atan2f(.52002f,dist),1.23793f};
    sb_write(b,camera,sizeof camera);
    sb_font(b);
    sb_base_meshes(b,base);
    sb_party(b);
    sb_market(b);
    for (int i=0;i<count+3;i++)
        if (*locations[i].name) sb_stage(b,i<2?19+i:i+78,locations[i]);
    sb_threats(b,81+count);
    sb_looks(b);
    SB_CHECK(b,!fseek(b->out,8,SEEK_SET));
    sb_write(b,&b->count,4);
}
