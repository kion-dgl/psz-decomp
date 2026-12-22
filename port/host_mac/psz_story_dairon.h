/* Dairon's restorative. The bowl and cloth are drawn in desk space and
 * use the same depth buffer as the people passing them across the desk. */
#ifndef PSZ_STORY_DAIRON_H
#define PSZ_STORY_DAIRON_H

static OfficeVertex desk_point(OfficeScene *s,float x,float y,float z,uint32_t color) {
    OfficeVertex v=office_project(s,x,y,z);
    v.r=(color>>16)/255.f;
    v.g=((color>>8)&255)/255.f;
    v.b=(color&255)/255.f;
    return v;
}

static void desk_bowl(OfficeScene *s,float x,float z) {
    OfficeMesh m={.w=1,.h=1};
    OfficeVertex center=desk_point(s,x,2.30f,z,0xc5fb55);
    for (int j=0;j<10;j++) {
        OfficeVertex top[2],base[2];
        for (int k=0;k<2;k++) {
            float a=.62831853f*(j+k),dx=cosf(a),dz=sinf(a);
            top[k]=desk_point(s,x+.19f*dx,2.30f,z+.19f*dz,0x71af26);
            base[k]=desk_point(s,x+.12f*dx,2.15f,z+.12f*dz,0x365847);
        }
        office_triangle(s,&m,center,top[0],top[1]);
        office_triangle(s,&m,base[0],top[0],top[1]);
        office_triangle(s,&m,base[0],base[1],top[1]);
    }
}

static void desk_towel(OfficeScene *s,float age) {
    OfficeMesh m={.w=1,.h=1};
    float pass=landing_ease(age/1.18f);
    float wipe=landing_ease((age-1.18f)/.46f)-landing_ease((age-2.62f)/.74f);
    float x=.93f-.77f*pass+.12f*wipe*sinf(age*15), z=-2.95f-1.26f*pass;
    float y=2.46f-.18f*pass+.47f*wipe;
    for (int j=0;j<8;j++) {
        OfficeVertex v[4];
        for (int k=0;k<4;k++) {
            float u=(j+(k&1))*.125f;
            uint32_t c=j==1 || j==6?0x80b8d3:0xfffaf2;
            v[k]=desk_point(s,x+.42f*(u-.5f),y-(k>>1)*.32f+.025f*sinf(11*u+age*3),
                            z+.04f*cosf(15*u)+(k>>1)*.1f,c);
        }
        office_triangle(s,&m,v[0],v[1],v[2]);
        office_triangle(s,&m,v[1],v[2],v[3]);
    }
}

static float desk_action(PszOffice *o,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    OfficeScene *s=&o->scene;
    if (!line) line="";
    if (a->scene==ACT_DYE) {
        if (strstr(line,"grind it")) action_cue(a,1,now);
        if (strstr(line,"It's, uh, nothing")) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        float tuck=a->cue==2?landing_ease(t/.65f):0;
        if (tuck<1) desk_bowl(s,.24f-.61f*tuck,-4.19f-.62f*tuck);
        if (a->cue==1 && t<4) return .12f*sinf(t*7);
    }
    if (a->scene==ACT_TOWEL || a->scene==ACT_GREEN) {
        if (strstr(line,"T-Towel!")) action_cue(a,1,now);
        if (strstr(line,"Here's a towel")) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        if (a->cue==2 && t<7.5f) desk_towel(s,t);
        if (a->cue!=2 || t<2.6f) s->dye_limit=office_project(s,0,2.55f,-4.90f).y;
        if (a->cue==1) return .28f*sinf(t*13);
    }
    return 0;
}
#endif
