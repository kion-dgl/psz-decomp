typedef struct { StoryData idle,run,hit,fall,rise,cast,ready,punch,toss; } StoryMoves;
static StoryData sb_clip(StoryData archive,int index) {
    return sb_first(sb_entry(archive,index),"JNT0");
}
static StoryMoves sb_moves(StoryBake *b,char sex) {
    char file[80];
    snprintf(file,sizeof file,"player/01_saver_%c_pa00.narc",sex);
    StoryData saber=sb_file(b,file);
    snprintf(file,sizeof file,"player/00_common_%c_pa00.narc",sex);
    StoryData common=sb_file(b,file);
    snprintf(file,sizeof file,"player/16_slicer_%c_pa00.narc",sex);
    StoryData slicer=sb_file(b,file);
    snprintf(file,sizeof file,"player/99_city_%c.narc",sex);
    return (StoryMoves){sb_clip(sb_file(b,file),0),sb_clip(saber,2),sb_clip(saber,7),
        sb_clip(saber,9),sb_clip(saber,11),sb_clip(saber,18),sb_clip(common,0),
        sb_clip(common,14),sb_clip(slicer,14)};
}

typedef struct { StoryData clip; StoryBend pose; int once; } StoryTake;
static int sb_takes(StoryTake *a,int id,StoryMoves m,int hunter) {
    int n=0;
    a[n++]=(StoryTake){m.idle};
    if (!m.run.n) return n;
    a[n++]=(StoryTake){m.idle,SB_WALK};
    if (id==17) {
        a[n++]=(StoryTake){m.run};
        a[n++]=(StoryTake){m.idle,SB_BOW,1};
        a[n++]=(StoryTake){m.cast,0,1};
        a[n++]=(StoryTake){m.hit,0,1};
        a[n++]=(StoryTake){m.idle,SB_BALANCE,1};
        a[n++]=(StoryTake){m.idle,SB_KICK,1};
        a[n++]=(StoryTake){m.idle,SB_KNEEL,1};
        a[n++]=(StoryTake){m.idle,SB_REACH,1};
        a[n++]=(StoryTake){m.idle,SB_MOURN,1};
    } else if (hunter || id==16) {
        a[n++]=(StoryTake){m.fall,0,1};
        a[n++]=(StoryTake){m.rise,0,1};
        a[n++]=hunter?(StoryTake){m.toss,0,1}:(StoryTake){m.run};
        a[n++]=(StoryTake){m.ready,0,1};
        if (hunter) {
            a[n++]=(StoryTake){m.run};
            a[n++]=(StoryTake){m.punch,0,1};
        }
        a[n++]=(StoryTake){m.idle,SB_LIFT,1};
        a[n++]=(StoryTake){m.idle,hunter?SB_CALL:SB_CARRY,1};
        if (!hunter) a[n++]=(StoryTake){m.idle,SB_SUPPORT,1};
        if (id==5 || id==11 || id==8)
            a[n++]=(StoryTake){m.idle,id==5?SB_WAVE:id==11?SB_RIDE:SB_SIGNAL,1};
    } else if (id==22) {
        a[n++]=(StoryTake){m.idle,SB_FLOWERS,1};
        a[n++]=(StoryTake){m.idle,SB_SIGNAL,1};
    } else if (id==23) a[n++]=(StoryTake){m.run};
    return n;
}

static void sb_actor(StoryBake *b,int id,StoryData file,StoryData texture,StoryMoves moves,float height) {
    int hunter=(id>=2 && id<=15) || (id>=30 && id<72);
    StoryModel m={.model=sb_first(file,"MDL0")};
    StoryShape parts[8],shape={0};
    int count=sb8(m.model,25);
    SB_CHECK(b,count && count<=8);
    StoryMap map=sb_texture(sb_block(texture,"TEX0"),NULL,NULL,0);
    for (int part=0;part<count;part++) {
        parts[part]=sb_shape(sb_commands(m.model,part),map.w,map.h);
        shape.n+=parts[part].n; shape.count+=parts[part].count;
    }
    shape.v=sb_alloc(b,shape.n*sizeof(*shape.v));
    shape.indices=sb_alloc(b,shape.count*4);
    for (int i=0,n=0,k=0;i<count;i++) {
        memcpy(shape.v+n,parts[i].v,parts[i].n*sizeof(*shape.v));
        for (int j=0;j<parts[i].count;j++) shape.indices[k++]=n+parts[i].indices[j];
        n+=parts[i].n;
    }
    for (int i=0;i<shape.n;i++) shape.v[i].rgb=shape.v[i].slot==9?0xffffffff:0xffffff;
    StoryTake takes[11];
    int frames=16*sb_takes(takes,id,moves,hunter);
    float *xyz=sb_alloc(b,frames*shape.n*12);
    float grip[48]={0},neck[3]={0};
    float bottom=1e6f,top=-1e6f;
    for (int frame=0;frame<frames;frame++) {
        int slot=frame/16,i=frame%16;
        StoryTake take=takes[slot];
        float u=i/(take.once?15.f:16.f),t=u;
        int toss=hunter && slot==4;
        if (toss) {
            static const float times[16]={0,0,0,0,0,0,0,.10f,.17f,.22f,.26f,.30f,.37f,.58f,.74f,1};
            t=times[i];
            if (i<6) { take.pose=SB_SCOOP; u=sinf(i*.52359878f); }
        }
        m.anim=take.clip;
        float *points=xyz+3*shape.n*frame;
        for (int part=0,n=0;part<count;part++) {
            sb_matrices(&m,part,t,take.pose,u);
            sb_positions(&m,parts[part],points+3*n);
            n+=parts[part].n;
        }
        if (!frame) memcpy(neck,m.joint[9].v+9,12);
        float floor=1e6f;
        for (int j=0;j<shape.n;j++) {
            float *v=points+3*j;
            if ((hunter || id==16) && slot==2) {
                v[0]-=u*m.joint[1].v[9];v[2]-=u*m.joint[1].v[11];
            }
            if (v[1]<floor) floor=v[1];
            if (!frame && v[1]>top) top=v[1];
        }
        if (!frame) bottom=floor;
        float lift=(take.pose || toss || (take.once && floor<bottom))?bottom-floor:0;
        for (int j=0;j<shape.n;j++) points[3*j+1]+=lift-bottom;
        if (toss || take.pose==SB_FLOWERS || (id==17 && slot==4)) {
            float hand[3]={.34f,0,0};
            sb_apply(grip+i*3,m.joint+(id==17?4:7),hand,1);
            grip[i*3+1]+=lift-bottom;
        }
    }
    SB_CHECK(b,top>bottom+.01f);
    float scale=height/(top-bottom);
    for (int j=0;j<frames*shape.n*3;j++) xyz[j]*=scale;
    for (int j=0;j<48;j++) grip[j]*=scale;
    neck[1]-=bottom;
    for (int j=0;j<3;j++) neck[j]*=scale;
    sb_mesh(b,id,map,shape,xyz,16,frames-16,neck,hunter || id==17 || id==22?grip:NULL);
}

static StoryData sb_costume(StoryBake *b,unsigned i) {
    char path[80];
    if (i<56) snprintf(path,sizeof path,"player/player_%02u%u_tex.zarc",i/4,i%4);
    else snprintf(path,sizeof path,"player/player_a%02u_tex.zarc",i-56);
    return sb_file(b,path);
}
static void sb_party(StoryBake *b) {
    size_t begin=b->used;
    StoryData models=sb_file(b,"player/player_model.zarc");
    StoryMoves male=sb_moves(b,'m'),female=sb_moves(b,'w');
    size_t mark=b->used;
    for (int i=0;i<56;i++) {
        int cls=i/4,head=i%4,id=head?30+cls*3+head-1:cls+2;
        sb_actor(b,id,sb_entry(models,i),sb_entry(sb_costume(b,i),0),cls%2?female:male,cls%2?1.63f:1.75f);
        b->used=mark;
    }
    /* Partner models and their original texture archives follow the classes.
     * Other party roles without a field model use a hunter of the same role. */
    static const struct { int id,index,woman; float height; } cast[]={
        {16,57,0,1.81f},{17,56,1,1.58f},{22,58,0,1.95f},{23,10,0,1.77f},
        {24,13,1,1.6f},{25,39,1,1.62f},{26,42,0,1.70f}
    };
    for (unsigned i=0;i<SDL_arraysize(cast);i++) {
        unsigned j=cast[i].index;
        sb_actor(b,cast[i].id,sb_entry(models,j),sb_entry(sb_costume(b,j),0),
                 cast[i].woman?female:male,cast[i].height);
        b->used=mark;
    }
    b->used=begin;
    for (int group=1;group<=2;group++) {
        char path[80];
        snprintf(path,sizeof path,"object/special/special_c%d_mdl.narc",group);
        StoryData people=sb_file(b,path);
        snprintf(path,sizeof path,"object/special/special_c%d_tex.narc",group);
        StoryData skins=sb_file(b,path);
        mark=b->used;
        for (int i=0;i<3;i++) {
            if (group==1 && i!=1) continue;
            int id=group==1?28:i==0?29:i==1?21:27;
            sb_actor(b,id,sb_entry(people,3*i+1),sb_entry(skins,2*i),
                     (StoryMoves){.idle=sb_clip(people,3*i)},id==27?2.1f:id==28?1.61f:id==29?1.60f:1.68f);
            b->used=mark;
        }
        b->used=begin;
    }
}
static void sb_looks(StoryBake *b) {
    uint16_t page[128*128];
    for (unsigned i=0;i<56;i++) {
        size_t start=b->used;
        StoryData costumes=sb_costume(b,i);
        for (int j=0;j<45;j++) {
            size_t mark=b->used;
            StoryMap map=sb_texture(sb_block(sb_entry(costumes,j),"TEX0"),NULL,NULL,0);
            SB_CHECK(b,map.w==128 && map.h==128);
            for (int k=0;k<128*128;k++) {
                uint32_t v=map.pixels[k];
                page[k]=(v>>3&31)|(v>>6&992)|(v>>9&31744)|(v>>16&32768);
            }
            sb_write(b,page,sizeof page);
            b->used=mark;
        }
        b->used=start;
    }
}
