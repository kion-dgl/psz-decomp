/* Clip each static room to the conversation camera's near plane before
 * packing. Dropping tris that straddle it would open holes in the floor. */
typedef struct { int bg,mask; char name[16]; float x,y,z,yaw; } StoryLocation;

static StoryVertex sb_edge(StoryVertex a,StoryVertex c,float t) {
    for (int j=0;j<3;j++) a.xyz[j]+=t*(c.xyz[j]-a.xyz[j]);
    for (int j=0;j<2;j++) a.uv[j]+=t*(c.uv[j]-a.uv[j]);
    uint32_t col=0;
    for (int j=0;j<24;j+=8) {
        float x=(a.rgb>>j)&255,y=(c.rgb>>j)&255;
        col|=(uint32_t)(x+(y-x)*t+.5f)<<j;
    }
    a.rgb=col;
    return a;
}
static float sb_depth(const StoryVertex *v,float slope) {
    return 4.5f-v->xyz[2]-slope*v->xyz[1];
}
static StoryShape sb_clip_room(StoryBake *b,StoryShape src,int id) {
    StoryShape out={sb_alloc(b,src.count*2*sizeof(StoryVertex)),sb_alloc(b,src.count*8)};
    float slope=id>=81?.19891237f:0;
    for (int i=0;i<src.count;i+=3) {
        StoryVertex *prev=src.v+src.indices[i+2];
        int first=out.n;
        int is_far=1,bad=0;
        for (int j=0;j<3;j++) {
            StoryVertex *v=src.v+src.indices[i+j];
            if (v->xyz[2]>(id==19 || id>=81?-190:-80)) is_far=0;
            for (int k=0;k<3;k++) if (!(fabsf(v->xyz[k])<255)) bad=1;
            float da=sb_depth(prev,slope),db=sb_depth(v,slope);
            if ((da<0)!=(db<0)) out.v[out.n++]=sb_edge(*prev,*v,da/(da-db));
            if (db>=0) out.v[out.n++]=*v;
            prev=v;
        }
        if (is_far || bad || out.n-first<3) { out.n=first; continue; }
        for (int j=first+2;j<out.n;j++) {
            out.indices[out.count++]=first;out.indices[out.count++]=j-1;out.indices[out.count++]=j;
        }
    }
    return out;
}
static void sb_room(StoryBake *b,int id,StoryLocation loc,StoryData file,StoryData tex) {
    StoryModel m={.model=sb_first(file,"MDL0")};
    StoryData mat=sb_tail(m.model,sb32(m.model,8));
    float cs=cosf(loc.yaw), sn=sinf(loc.yaw);
    for (int i=0;i<sb8(m.model,25);i++) {
        size_t mark=b->used;
        sb_matrices(&m,i,0,0,0);
        const char *name=sb_material_name(mat,m.mat,0);
        if (!name) continue;
        const char *pal=sb_material_name(mat,m.mat,1);
        StoryData a=sb_tail(mat,sb32(sb_dict(sb_tail(mat,4),m.mat),0));
        int mirror=(sb32(a,20)>>18)&3;
        StoryMap map=sb_texture(tex,name,pal,mirror);
        StoryShape shape=sb_shape(sb_commands(m.model,i),map.w,map.h);
        unsigned flags=sb16(a,30);
        float u=1,vscale=1;
        if ((flags&3)==1) {
            u=sb_fx(a,44);
            vscale=sb_fx(a,48);
        }
        float *points=sb_alloc(b,shape.n*12);
        sb_positions(&m,shape,points);
        for (int j=0;j<shape.n;j++) {
            float dx=points[j*3]-loc.x,dz=points[j*3+2]-loc.z;
            StoryVertex *v=shape.v+j;
            v->uv[0]*=u;
            v->uv[1]=v->uv[1]*vscale+(mirror&2 ? .5f:0);
            v->xyz[0]=cs*dx-sn*dz;v->xyz[1]=points[j*3+1]-loc.y;v->xyz[2]=sn*dx+cs*dz;
        }
        StoryShape clipped=sb_clip_room(b,shape,id);
        if (clipped.n) {
            float *xyz=sb_alloc(b,clipped.n*12);
            for (int j=0;j<clipped.n;j++) memcpy(xyz+3*j,clipped.v[j].xyz,12);
            int layer=id==19 && !strncmp(name,"s00_2_wave",10)?74:id;
            sb_mesh(b,layer,map,clipped,xyz,1,0,NULL,NULL);
        }
        b->used=mark;
    }
}
static void sb_stage(StoryBake *b,int id,StoryLocation loc) {
    size_t mark=b->used;
    char path[96];
    snprintf(path,sizeof path,"scene/%.2s/%c/%.8s.narc",loc.name+1,loc.name[3],loc.name);
    StoryData geometry=sb_entry(sb_file(b,path),1);
    snprintf(path,sizeof path,"scene/%.2s/%c/%.8s.nsbtx",loc.name+1,loc.name[3],loc.name);
    sb_room(b,id,loc,geometry,sb_block(sb_file(b,path),"TEX0"));
    if (loc.bg==19) {
        StoryData horizon=sb_entry(sb_file(b,"object/special/special_02z_mdl.narc"),12);
        StoryData ocean=sb_entry(sb_file(b,"object/special/special_02z_tex.narc"),4);
        sb_room(b,id,loc,horizon,sb_block(ocean,"TEX0"));
    }
    b->used=mark;
}

static void sb_creature(StoryBake *b,int id,StoryData model,StoryData texture,StoryData anim,
                        float scale,int loop) {
    StoryModel m={.model=sb_first(model,"MDL0"),.anim=anim};
    StoryData mat=sb_tail(m.model,sb32(m.model,8));
    StoryData tex=sb_block(texture,"TEX0");
    for (int i=0;i<sb8(m.model,25);i++) {
        size_t mark=b->used;
        sb_matrices(&m,i,0,0,0);
        StoryMap map=sb_texture(tex,sb_material_name(mat,m.mat,0),sb_material_name(mat,m.mat,1),0);
        StoryShape shape=sb_shape(sb_commands(m.model,i),map.w,map.h);
        float *xyz=sb_alloc(b,32*12*shape.n);
        for (int j=0;j<32;j++) {
            sb_matrices(&m,i,j/(loop?32.f:31.f),0,0);
            sb_positions(&m,shape,xyz+j*3*shape.n);
        }
        for (int k=0;k<32*3*shape.n;k++) xyz[k]*=scale;
        sb_mesh(b,id,map,shape,xyz,32,0,NULL,NULL);
        b->used=mark;
    }
}
static void sb_threats(StoryBake *b,int first) {
    size_t mark=b->used;
    StoryData dragon=sb_file(b,"enemy/boss_dragon.narc");
    sb_creature(b,first,sb_entry(dragon,40),sb_entry(dragon,42),sb_clip(dragon,60),.55f,0);
    b->used=mark;
    StoryData gorilla=sb_file(b,"enemy/gorilla.narc"),model=sb_entry(gorilla,1);
    for (int j=0;j<3;j++) {
        static const int clips[]={10,11,9};
        sb_creature(b,first+2+j,model,model,sb_clip(gorilla,clips[j]),.76f,j<2);
    }
    b->used=mark;
}
