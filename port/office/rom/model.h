/* Nitro display lists are expanded once per shape. Subsequent samples only
 * replay the skeleton, retaining the matrix slot attached to each vertex. */
typedef struct {
    float xyz[3],uv[2];
    uint32_t rgb,slot;
} StoryVertex;
typedef struct {
    StoryVertex *v;
    uint32_t *indices;
    int n,count;
} StoryShape;
typedef struct {
    StoryData model,anim;
    StoryTransform stack[32], joint[128], current;
    int mat;
} StoryModel;

static int sb_signed10(unsigned word) { return (int)(word&511)-(int)(word&512); }
static StoryShape sb_shape(StoryData list,int w,int h) {
    StoryBake *b=list.b;
    SB_CHECK(b,list.n && list.n<=512*1024 && !(list.n%4));
    size_t cap=list.n/4;
    StoryShape mesh={sb_alloc(b,cap*sizeof(StoryVertex)),sb_alloc(b,cap*6*4)};
    unsigned mask=1;
    while (mask<cap*2) mask*=2;
    int *table=sb_alloc(b,mask*sizeof(int));
    memset(table,0,mask*sizeof(int));
    mask--;
    int mode=-1,n=0;
    uint32_t ring[4]={0};
    StoryVertex v={.rgb=0xffffff,.slot=32};
    for (size_t pos=0;pos<list.n;) {
        unsigned commands=sb32(list,pos);
        pos+=4;
        for (int j=0;j<4;j++,commands>>=8) {
            unsigned op=commands&255;
            if (!op || op==0x41) continue;
            uint32_t word=sb32(list,pos);
            pos+=4;
            float a=(int16_t)word/4096.f, c=(int16_t)(word>>16)/4096.f;
            switch (op) {
            case 0x14: v.slot=word&31; continue;
            case 0x20: v.rgb=((word&31)*255/31<<16)|((word>>5&31)*255/31<<8)|(word>>10&31)*255/31; continue;
            case 0x21: continue; /* actor lighting is in the texture */
            case 0x22: v.uv[0]=(int16_t)word/(16.f*w); v.uv[1]=(int16_t)(word>>16)/(16.f*h); continue;
            case 0x23: v.xyz[0]=a;v.xyz[1]=c;v.xyz[2]=sb_half(list,pos);pos+=4;break;
            case 0x24: for (int k=0;k<3;k++) v.xyz[k]=sb_signed10(word>>(10*k))/64.f;break;
            case 0x25: v.xyz[0]=a;v.xyz[1]=c;break;
            case 0x26: v.xyz[0]=a;v.xyz[2]=c;break;
            case 0x27: v.xyz[1]=a;v.xyz[2]=c;break;
            case 0x28: for (int k=0;k<3;k++) v.xyz[k]+=sb_signed10(word>>(10*k))/4096.f;break;
            case 0x40: mode=word&3;n=0;continue;
            default: fprintf(stderr,"[story] GX opcode %x\n",op); SB_CHECK(b,0);
            }
            SB_CHECK(b,mode>=0 && (unsigned)mesh.n<cap && pos<=list.n);
            unsigned hash=2166136261u;
            for (size_t k=0;k<sizeof v;k++) hash=(hash^((uint8_t *)&v)[k])*16777619;
            unsigned bucket=hash&mask;
            while (table[bucket] && memcmp(&v,mesh.v+table[bucket]-1,sizeof v)) bucket=(bucket+1)&mask;
            if (!table[bucket]) { mesh.v[mesh.n++]=v; table[bucket]=mesh.n; }
            ring[n++%4]=table[bucket]-1;
            int quad=mode&1;
            if (n<3+quad || (quad && n%2)) continue;
            uint32_t *p=mesh.indices+mesh.count;
            if (!quad) {
                for (int k=0;k<3;k++) p[k]=ring[(n-3+k)%4];
                mesh.count+=3;
            } else {
                p[0]=ring[n%4];p[1]=ring[(n+1)%4];p[2]=ring[(n+2)%4];
                p[3]=p[mode==1?0:1];p[4]=p[2];p[5]=ring[(n+3)%4];
                mesh.count+=6;
            }
            if (mode<2) n=0;
        }
    }
    SB_CHECK(b,mesh.n && mesh.count);
    return mesh;
}
static const char *sb_material_name(StoryData mat,unsigned index,int palette) {
    StoryData assoc=sb_tail(mat,sb16(mat,2*palette));
    for (int i=0;i<sb8(assoc,1);i++) {
        StoryData a=sb_dict(assoc,i);
        for (int j=0;j<sb8(a,2);j++)
            if (sb8(mat,sb16(a,0)+j)==index) return sb_name(assoc,i);
    }
    return NULL;
}
static StoryData sb_commands(StoryData model,int piece) {
    StoryData shapes=sb_tail(model,sb32(model,12));
    StoryData shape=sb_tail(shapes,sb32(sb_dict(shapes,piece),0));
    return sb_part(shape,sb32(shape,8),sb32(shape,12));
}

static void sb_matrices(StoryModel *m,int target,float phase,StoryBend pose,float amount) {
    StoryData model=m->model,nodes=sb_tail(model,64);
    StoryData code=sb_tail(model,sb32(model,4));
    StoryBake *b=model.b;
    m->current=sb_unit;
    for (int j=0;j<32;j++) m->stack[j]=sb_unit;
    for (int j=0;j<14;j++) m->joint[j]=sb_unit;
    m->mat=0;
    size_t pc=0;
    while (pc<code.n) {
        unsigned op=sb8(code,pc++);
        if (!op || op==0x40 || op==0x80) continue;
        if (op==1) break;
        if (op==11 || op==43) {
            float s=sb_fx(model,op==11?28:32);
            for (int j=0;j<9;j++) m->current.v[j]*=s;
            continue;
        }
        int arg=sb8(code,pc++);
        switch (op&31) {
        case 2:case 12:case 13:pc++;break;
        case 3:m->current=m->stack[arg&31];break;
        case 4:m->mat=arg;break;
        case 5:if (arg==target) return;break;
        case 6:{
            pc+=2;
            int store=op&32?sb8(code,pc++):32;
            if (op&64) m->current=m->stack[sb8(code,pc++)&31];
            SB_CHECK(b,arg<128 && store<=32);
            m->current=sb_product(m->current,sb_joint(nodes,arg,m->anim,phase));
            sb_gesture(&m->current,arg,pose,amount);
            m->joint[arg]=m->current;
            if (store<32) m->stack[store]=m->current;
            break;
        }
        case 7: case 8: pc+=(op&32?1:0)+(op&64?1:0); break;
        case 9:{
            int count=sb8(code,pc++);
            StoryTransform sum={{0}};
            for (int j=0;j<count;j++) {
                int slot=sb8(code,pc++),idx=sb8(code,pc++);
                float weight=sb8(code,pc++)/256.f;
                StoryData inv=sb_tail(model,sb32(model,16)+84ull*idx);
                StoryTransform mat;
                for (int k=0;k<12;k++) mat.v[k]=sb_fx(inv,4*k);
                mat=sb_product(m->stack[slot&31],mat);
                for (int k=0;k<12;k++) sum.v[k]+=weight*mat.v[k];
            }
            m->stack[arg&31]=m->current=sum;
            break;
        }
        default: SB_CHECK(b,0 && "unknown scene command");
        }
    }
    SB_CHECK(b,0 && "shape not drawn");
}
static void sb_positions(StoryModel *m,StoryShape shape,float *positions) {
    for (int i=0;i<shape.n;i++) {
        StoryVertex *v=shape.v+i;
        sb_apply(positions+3*i,v->slot<32?&m->stack[v->slot]:&m->current,v->xyz,1);
    }
}
static void sb_mesh(StoryBake *b,int id,StoryMap map,StoryShape shape,const float *xyz,
                    int idle,int action,const float *neck,const float *grip) {
    uint32_t hdr[10]={id,shape.n,shape.count,idle,action,map.w,map.h};
    SB_CHECK(b,shape.n>0 && shape.count>0 && b->count<1280);
    if (neck) memcpy(hdr+7,neck,12);
    sb_write(b,hdr,sizeof hdr);
    sb_write(b,map.pixels,map.w*map.h*4);
    sb_write(b,shape.indices,4*shape.count);
    for (int i=0;i<shape.n;i++) sb_write(b,shape.v[i].uv,8);
    for (int i=0;i<shape.n;i++) sb_write(b,&shape.v[i].rgb,4);
    sb_write(b,xyz,(size_t)shape.n*12*(idle+action));
    if (grip) sb_write(b,grip,16*12);
    b->count++;
}
