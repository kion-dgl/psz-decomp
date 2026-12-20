/* Column-major 4x3 joint transforms. Nitro format references and notices
 * are in port/office/rom/README.md. */
typedef struct { float v[12]; } StoryTransform;
static const StoryTransform sb_unit={{1,0,0,0,1,0,0,0,1,0,0,0}};
static void sb_apply(float *dest,const StoryTransform *m,const float *v,int point) {
    for (int j=0;j<3;j++)
        dest[j]=v[0]*m->v[j]+v[1]*m->v[3+j]+v[2]*m->v[6+j]+(point?m->v[9+j]:0);
}
static StoryTransform sb_product(StoryTransform a,StoryTransform b) {
    StoryTransform out;
    for (int k=0;k<12;k+=3) sb_apply(out.v+k,&a,b.v+k,k==9);
    return out;
}
static void sb_pivot(StoryTransform *m,unsigned flags,float a,float b) {
    unsigned p=flags&15;
    float v[4]={a,b,(flags&32)?-b:b,(flags&64)?-a:a};
    int k=0;
    if (p>=9) return;
    for (int j=0;j<9;j++) {
        if ((unsigned)j==p) m->v[j]=flags&16?-1:1;
        else if (j/3==p/3 || j%3==p%3) m->v[j]=0;
        else m->v[j]=v[k++];
    }
}
static void sb_rotation(StoryTransform *m,StoryData clip,unsigned index) {
    int pivot=index>>15;
    StoryData rot=sb_tail(clip,sb32(clip,pivot?12:16)+(uint64_t)(index&32767)*(pivot?6:10));
    if (pivot) {
        sb_pivot(m,sb16(rot,0),sb_half(rot,2),sb_half(rot,4));
        return;
    }
    float *v=m->v;
    unsigned tail=0;
    for (int j=0;j<5;j++) {
        unsigned word=sb16(rot,((j+4)%5)*2);
        v[(j+4)%5]=(int16_t)word/32768.f;
        tail=(tail<<3)|(word&7);
    }
    v[5]=((int)(tail&4095)-(int)(tail&4096))/4096.f;
    for (int j=0;j<3;j++) {
        int a=(j+1)%3,b=(j+2)%3;
        v[6+j]=v[a]*v[b+3]-v[b]*v[a+3];
    }
}
static StoryTransform sb_bind(StoryData node) {
    StoryTransform m=sb_unit;
    int flags=sb16(node,0), k=4;
    if (!(flags&1)) for (int j=0;j<3;j++,k+=4) m.v[9+j]=sb_fx(node,k);
    if (flags&8) {
        sb_pivot(&m,flags>>4,sb_half(node,k),sb_half(node,k+2));
        k+=4;
    } else if (!(flags&2)) {
        m.v[0]=sb_half(node,2);
        for (int j=1;j<9;j++,k+=2) m.v[j]=sb_half(node,k);
    }
    if (!(flags&4)) for (int j=0;j<9;j++) m.v[j]*=sb_fx(node,k+(j/3)*4);
    return m;
}
/* Translate, rotate and scale tracks may each use an independent sample rate. */
static void sb_channel(StoryData clip,StoryData *track,float frame,float *out,
                       int constant,int rotation,int scale) {
    StoryData data=*track;
    int width=4, first=0, last=0;
    float alpha=0;
    if (constant) {
        *track=sb_tail(data,scale?8:4);
    } else {
        uint32_t desc=sb32(data,0);
        int begin=desc&65535, end=(desc>>16)&4095, step=1<<(desc>>30);
        width=rotation || (desc&0x30000000)?2:4;
        SB_CHECK(clip.b,end>begin);
        int count=(end-begin+step-1)/step;
        float sample=SDL_clamp((frame-begin)/step,0.f,(float)(count-1));
        first=(int)sample;
        last=SDL_min(first+1,count-1);
        alpha=sample-first;
        *track=sb_tail(data,8);
        data=sb_tail(clip,sb32(data,4));
    }
    StoryTransform m[2]={sb_unit,sb_unit};
    for (int i=0;i<2;i++) {
        int off=(i?last:first)*width*(scale?2:1);
        if (rotation) sb_rotation(&m[i],clip,sb16(data,off));
        else m[i].v[0]=width==4?sb_fx(data,off):sb_half(data,off);
    }
    for (int j=0;j<(rotation?9:1);j++)
        out[j]=m[0].v[j]+(m[1].v[j]-m[0].v[j])*alpha;
}
static StoryTransform sb_joint(StoryData nodes,unsigned id,StoryData clip,float phase) {
    StoryTransform m=sb_bind(sb_tail(nodes,sb32(sb_dict(nodes,id),0)));
    if (!clip.n || id>=sb16(clip,6)) return m;
    float frame=phase*(sb16(clip,4)-1);
    StoryData t=sb_tail(clip,sb16(clip,20+id*2));
    unsigned f=sb16(t,0);
    if (f&1) return sb_unit;
    t=sb_tail(t,4);
    if (!(f&6)) for (int j=0;j<3;j++) sb_channel(clip,&t,frame,m.v+9+j,f&(8<<j),0,0);
    else if (f&2) memset(m.v+9,0,3*sizeof(float));
    if (!(f&192)) sb_channel(clip,&t,frame,m.v,f&256,1,0);
    else if (f&64) memcpy(m.v,sb_unit.v,9*sizeof(float));
    if (!(f&1536)) for (int j=0;j<3;j++) {
        float v;
        sb_channel(clip,&t,frame,&v,f&(2048<<j),0,1);
        for (int k=0;k<3;k++) m.v[3*j+k]*=v;
    }
    return m;
}

typedef enum {
    SB_NORMAL,SB_SCOOP,SB_CALL,SB_SUPPORT,SB_RIDE,SB_WAVE,SB_FLOWERS,SB_SIGNAL,
    SB_CARRY,SB_LIFT,SB_BALANCE,SB_KICK,SB_MOURN,SB_KNEEL,SB_REACH,SB_BOW,SB_WALK
} StoryBend;
static void sb_gesture(StoryTransform *m,int joint,StoryBend pose,float u) {
    /* Indices match player_model.zarc. Rotate about each joint in stage
     * space so a gesture works on all class and head combinations. */
    static const float pitch[][14]={
        [SB_SCOOP]={[1]=1.48f,[3]=-2.32f,[6]=-2.02f,[7]=.32f,[9]=-.84f,-2.90f,2.05f,-2.90f,2.05f},
        [SB_CALL]={[2]=.25f,-1.19f,-1.91f,[6]=-1.19f,-1.91f,[9]=-.47f},
        [SB_SUPPORT]={[2]=.34f,[4]=.25f,[7]=.25f,[9]=.32f,-.33f,.66f,-.44f,.95f},
        [SB_RIDE]={[2]=.25f,-1.4f,[6]=-1.4f,[10]=-1.38f,1.54f,-1.38f,1.54f},
        [SB_WAVE]={[4]=-.49f,[7]=-.49f},
        [SB_FLOWERS]={[6]=-.44f,-.93f,[9]=.22f},
        [SB_SIGNAL]={[2]=.14f,.31f,[6]=-1.66f,-.13f},
        [SB_CARRY]={[3]=-1.17f,-.46f,[6]=-1.17f,-.46f},
        [SB_LIFT]={[1]=1.05f,[3]=-.94f,[6]=-.89f,[9]=-.50f,-2.32f,1.98f,-2.32f,1.98f},
        [SB_BALANCE]={[2]=-.45f,[4]=-.60f,[9]=.58f,[12]=-1.04f,.38f},
        [SB_KICK]={[2]=-.56f,-.87f,-.60f,[6]=.90f,[9]=.22f,-.47f,1.55f},
        [SB_MOURN]={[2]=.66f,-1.45f,[6]=-1.54f,[9]=.03f,[11]=1.52f,-1.55f,1.60f},
        [SB_KNEEL]={[2]=.55f,-1.27f,[6]=-.94f,[9]=.16f,[11]=1.52f,-1.52f,1.53f},
        [SB_REACH]={[6]=-1.93f,-.28f,[9]=-.28f},
        [SB_BOW]={[1]=.65f,[9]=.25f},
        [SB_WALK]={[3]=.35f,[6]=-.35f,[10]=-.55f,[12]=.55f}
    };
    if (pose==SB_NORMAL || joint>=14) return;
    float x=pitch[pose][joint],z=0;
    if (pose==SB_SUPPORT || pose==SB_WAVE) {
        float a=pose==SB_SUPPORT?1.29f:2.38f;
        if (joint==3 || joint==6) z=joint==3?a:-a;
    }
    if (pose==SB_RIDE) z=joint==10?.38f:joint==12?-.38f:0;
    if (pose==SB_BALANCE && (joint==3 || joint==6)) z=(joint==3?1.38f:-1.25f)+.48f*sinf(u*12.56637f);
    if (pose==SB_MOURN) {
        float q=SDL_clamp((u-.57f)*4,0.f,1.f);
        if (joint==2) x+=.18f*q;
        if (joint==9) x+=.56f*SDL_max(0.f,(u-.80f)*5);
        if (joint==6 || joint==3) x+=(joint==6?1.19f:1.25f)*q;
        u=SDL_min(1.f,u*2.5f);
    }
    if (pose==SB_WALK) {
        u=sinf(u*6.283185f);
        if (joint==11 || joint==13) { x=.56f; u=SDL_max(0.f,joint==11?-u:u); }
    }
    if (!x && !z) return;
    int a=z?0:1,b=a+1;
    float sn=sinf((x+z)*u),cs=cosf((x+z)*u);
    for (int j=0;j<9;j+=3) {
        float X=m->v[j+a],Y=m->v[j+b];
        m->v[j+a]=X*cs-Y*sn; m->v[j+b]=X*sn+Y*cs;
    }
}
