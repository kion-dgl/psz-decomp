/* City occupants in spawn coordinates, taken from the field, not portraits.
 * Keep the five starter Mag colors in separate meshes. */
static void sb_resident(StoryBake *b,int id,StoryData model,StoryData tex,StoryData clip,
                        float x,float y,float z,float turn,float height) {
    StoryModel m={.model=sb_first(model,"MDL0"),.anim=clip};
    StoryMap map=sb_texture(sb_block(tex,"TEX0"),NULL,NULL,0);
    float cs=cosf(turn),sn=sinf(turn);
    int centered=id>=75;
    for (int part=0;part<sb8(m.model,25);part++) {
        StoryShape shape=sb_shape(sb_commands(m.model,part),map.w,map.h);
        float *xyz=sb_alloc(b,16*shape.n*12);
        float bottom=1e5f,top=-1e5f,neck[3]={0};
        for (int i=0;i<16;i++) {
            sb_matrices(&m,part,i/16.f,SB_NORMAL,0);
            float *p=xyz+3*i*shape.n;
            sb_positions(&m,shape,p);
            if (!i) {
                for (int j=1;j<shape.n*3;j+=3) {
                    if (p[j]<bottom) bottom=p[j];
                    if (p[j]>top) top=p[j];
                }
                SB_CHECK(b,top>bottom);
                float *head=m.joint[9].v+9;
                neck[0]=(head[0]*cs+head[2]*sn)*height/(top-bottom);
                neck[1]=(head[1]-bottom)*height/(top-bottom);
                neck[2]=(head[2]*cs-head[0]*sn)*height/(top-bottom);
            }
            float scale=height/(top-bottom);
            for (int j=0;j<shape.n;j++,p+=3) {
                float dx=p[0],dz=p[2];
                p[0]=x+scale*(cs*dx+sn*dz);
                p[1]=y+scale*(p[1]-bottom)-(centered?height*.5f:0);
                p[2]=z+scale*(cs*dz-sn*dx);
                if (id==73 && shape.v[j].slot==9) shape.v[j].rgb|=0xff000000;
            }
        }
        sb_mesh(b,id,map,shape,xyz,16,0,id==73?neck:NULL,NULL);
    }
}
/* The shopkeepers and wheels are separate objects, absent from the terrain.
 * Place them in the same camera-relative space as the market visitors. */
static void sb_stalls(StoryBake *b,StoryData objects,StoryData skins) {
    static const float places[][4]={
        {11.73f,0,-35.97f,0},{3.43f,0,-27.86f,0},{22.61f,0,-28.29f,0},
        {-13.85f,10.68f,-40.4f,-.637f},{-20.43f,7.53f,-20.11f,-.722f}
    };
    for (int i=0;i<5;i++) {
        size_t mark=b->used;
        int wheel=i>=3;
        StoryModel m={.model=sb_first(sb_entry(objects,wheel?28:2+3*i),"MDL0")};
        StoryData page=sb_block(sb_entry(skins,wheel?17:1+2*i),"TEX0");
        StoryMap map=sb_texture(page,NULL,NULL,wheel?3:0);
        sb_matrices(&m,0,0,0,0);
        StoryShape shape=sb_shape(sb_commands(m.model,0),map.w,map.h);
        float *xyz=sb_alloc(b,shape.n*12);
        sb_positions(&m,shape,xyz);
        const float *p=places[i];
        float c=cosf(p[3]),s=sinf(p[3]);
        for (int j=0;j<shape.n;j++) {
            float *v=xyz+j*3;
            float x=v[0],z=v[2];
            v[0]=p[0]+c*x+s*z;
            v[1]+=p[1];
            v[2]=p[2]+c*z-s*x;
            if (wheel) {
                shape.v[j].uv[0]*=2;
                shape.v[j].uv[1]=shape.v[j].uv[1]*2+.5f;
            }
        }
        sb_mesh(b,19,map,shape,xyz,1,0,NULL,NULL);
        b->used=mark;
    }
}
static void sb_market(StoryBake *b) {
    size_t mark=b->used;
    StoryData np=sb_file(b,"object/special/special_c1_mdl.narc");
    StoryData skins=sb_file(b,"object/special/special_c1_tex.narc");
    sb_stalls(b,np,skins);
    const float positions[][5]={
        {7.58f,0,-11.12f,.7f,1.81f},{-4.37f,0,-5.62f,.08f,1.47f},
        {-1.54f,0,-5.88f,-1.42f,1.45f},{2.55f,1.13f,-8.6f,1,.34f}
    };
    for (int i=0;i<4;i++) {
        const float *p=positions[i];
        int slot=9+i*3;
        sb_resident(b,72,sb_entry(np,slot+1),sb_entry(skins,6+i*2),sb_clip(np,slot),
                    p[0],p[1],p[2],p[3],p[4]);
    }
    b->used=mark;
    StoryData player=sb_entry(sb_file(b,"player/player_model.zarc"),0);
    StoryData skin=sb_entry(sb_costume(b,0),0);
    sb_resident(b,73,player,skin,sb_clip(sb_file(b,"player/99_city_m.narc"),0),0,0,0,2.03444f,1.81f);
    b->used=mark;
    StoryData items=sb_file(b,"item/weapon.zarc");
    StoryData mag=sb_entry(items,214),idle=sb_clip(items,221);
    for (int i=0;i<5;i++)
        sb_resident(b,75+i,mag,sb_entry(items,215+i),idle,-.44f,1.76f,-.056f,2.03444f,.24f);
    b->used=mark;
}
