/* Rioh opening scenes. Keep the usual party camera and let ov017 own
 * the choices, pauses and transitions. The local pack supplies the
 * throwing hand on each hunter and Sarisa's casting hand. */
#ifndef PSZ_STORY_SNOW_H
#define PSZ_STORY_SNOW_H

static void snow_hand(OfficeScene *s,int mesh,float frame,float yaw,float *x,float *y,float *z) {
    for (int i=0;i<s->count;i++) {
        const OfficeMesh *m=&s->meshes[i];
        if (m->id!=(uint32_t)mesh || !m->grip) continue;
        int j=SDL_clamp((int)frame,0,14);
        float f=SDL_clamp(frame-j,0.f,1.f);
        const float *a=m->grip+3*j;
        float dx=a[0]+f*(a[3]-a[0]), dz=a[2]+f*(a[5]-a[2]);
        *x+=cosf(yaw)*dx+sinf(yaw)*dz;
        *y+=a[1]+f*(a[4]-a[1]);
        *z+=cosf(yaw)*dz-sinf(yaw)*dx;
        return;
    }
}

static void snow_burst(OfficeScene *s,float x,float y,float z,float t) {
    if (t<0 || t>.73f) return;
    for (int i=0;i<24;i++) {
        float age=t/(i<7?.37f:.73f);
        if (age>=1) continue;
        float a=i*2.399963f, d=(i<7?.90f:1.f+.29f*(i%5))*t;
        float r=(i<7?.175f:.022f+.012f*(i%3))*(1-age*age);
        landing_particle(s,x+d*cosf(a),y+t*(.96f-3.5f*t)+d*sinf(a),z+.13f+t*.37f,
                         r,0xe3f6ff,1-age*age,PARTICLE_SNOW);
    }
}

/* Scoop and wait for the script's snowball effect. Release on frame 11,
 * then fly independently of the arm through the end of the swing. */
static SDL_Point snow_throw(PszOffice *o,SDL_Rect vp,const PszFrontendUiState *fe,
                            const char *line,uint32_t now) {
    OfficeScene *s=&o->scene;
    const float sx=-1.60f, sz=.76f, yaw=-1.12f;
    float t=(now-o->beat_start)*.001f, clock=now*.001f;
    if (o->beat<SNOW_HIT && ((line && !strncmp(line,"Waugh!",6)) ||
        (o->beat==SNOW_SWING && t>=.86f))) {
        o->beat=SNOW_HIT;
        o->beat_start=now;
        t=0;
    }
    float frame=-1;
    if (o->beat==SNOW_SCOOP) frame=3*landing_ease((t-.17f)/.55f)+4*landing_ease((t-.86f)/.83f);
    if (o->beat==SNOW_SWING) frame=7+4*landing_ease(t/.45f)+4*landing_ease((t-.45f)/.47f);
    office_shadow(s,0,0,0);
    int mesh=story_player(s,fe,0,0,0,yaw,frame<0?MOTION_IDLE:MOTION_THROW,frame<0?clock*.5f:frame/15);
    int hit=o->beat==SNOW_HIT;
    float hop=hit?SDL_min(1.f,t/.45f):0;
    float recoil=hit?landing_ease(t/.19f)-landing_ease((t-.52f)/.47f):0;
    float glance=hit?landing_ease((t-.58f)/.38f)-landing_ease((t-1.37f)/.54f):0;
    float x=sx-.23f*recoil, y=.98f*hop*(1-hop), angle=2.02f+.45f*recoil-.81f*glance;
    office_shadow(s,x,0,sz);
    office_draw_mesh(s,17,x,y,sz,angle,hit && t<.82f?MOTION_RECOIL:MOTION_IDLE,
                     hit && t<.82f?t/.82f:clock*.47f);
    float target=sx+.13f;
    if (frame>=2.7f && frame<15) {
        float bx=0,by=0,bz=0;
        snow_hand(s,mesh,SDL_min(frame,11.f),yaw,&bx,&by,&bz);
        float flight=o->beat==SNOW_SWING?SDL_clamp((t-.45f)/.41f,0.f,1.f):0;
        by-=.07f*(1-landing_ease((frame-3)/1.5f));
        bx+=(target-bx)*flight;
        by+=(1.34f-by)*flight+1.30f*flight*(1-flight);
        bz+=(sz-bz)*flight;
        float r=.115f*landing_ease((frame-2.7f)/.3f);
        landing_particle(s,bx,by,bz,r,0xe1f4ff,1,PARTICLE_SNOW);
    }
    if (hit) snow_burst(s,target,1.34f,sz,t);
    return story_head(s,vp,x,y+1.58f-.13f*recoil,sz);
}

static void snow_charge(OfficeScene *s,float x,float y,float z,float time,float power) {
    /* Small branching bolts stay on the palm. The threat wakes the
     * hunter before Sarisa actually lets the technique go. */
    for (int i=0;i<4;i++) {
        float a=i*1.5708f+floorf(time*9)*.71f;
        float cs=cosf(a),sn=sinf(a);
        for (int k=0;k<24;k++) {
            float d=power*(k+1)*.011f;
            float side=(k<8?k:k<15?16-k:k-14)*.010f*power;
            landing_particle(s,x+d*cs-side*sn,y+d*sn+side*cs,z,
                             .033f,0xffb111,power,PARTICLE_SPARK);
        }
    }
    landing_particle(s,x,y,z,(.17f+.034f*sinf(time*24))*power,0xffdb3b,power,PARTICLE_SPARK);
}

static SDL_Point snow_wake(PszOffice *o,SDL_Rect vp,const PszFrontendUiState *fe,
                           const char *line,uint32_t now) {
    OfficeScene *s=&o->scene;
    if (line) {
        int next=o->beat;
        if (strstr(line,"quick hit of Zonde")) next=CAST_CHARGE;
        else if (strstr(line,"Was that movement")) next=CAST_STIR;
        else if (!strcmp(line,"Ah!") || strstr(line,"wake up quite so fast")) next=CAST_WAKE;
        if (next>o->beat) { o->beat=next; o->beat_start=now; }
    }
    float t=(now-o->beat_start)*.001f, clock=now*.001f;
    int waking=o->beat==CAST_WAKE;
    float rise=waking?landing_ease(t/.93f):0;
    if (o->beat==CAST_STIR) rise=.055f*landing_ease(t/.16f)*(1-landing_ease((t-.21f)/.24f));
    if (s->has_residents && (unsigned)fe->cc_mag_col<5)
        office_draw_mesh(s,MARKET_MAG+fe->cc_mag_col,.38f*(1-rise),-.93f*(1-rise),0,field_turn,0,clock*.65f);
    office_shadow(s,0,0,0);
    if (rise<.28f) {
        office_shadow(s,.40f,0,-.27f);
        office_shadow(s,-.40f,0,.27f);
    }
    story_player(s,fe,0,0,0,-.98f,rise>=1?MOTION_IDLE:MOTION_RISE,rise>=1?clock*.5f:rise);
    float step=waking?landing_ease((t-.17f)/.45f):0;
    float x=-.94f-.24f*step,z=-.28f+1.07f*step,angle=1.16f+1.02f*step;
    float y=1.14f*step*(1-step);
    float charge=o->beat==CAST_CHARGE?landing_ease((t-.25f)/.6f):
                 o->beat==CAST_STIR?1-landing_ease(t/.29f):0;
    float lean=.81f*(1-step);
    if (o->beat==CAST_CHARGE) lean*=1-landing_ease(t/.25f);
    if (o->beat==CAST_STIR) lean*=landing_ease((t-.29f)/.3f);
    int motion=charge>0?MOTION_CAST:lean>0?MOTION_LEAN:MOTION_IDLE;
    float phase=charge>0?.26f*charge:lean>0?lean:clock*.47f;
    office_shadow(s,x,0,z);
    office_draw_mesh(s,17,x,y,z,angle,motion,phase);
    if (charge>0) {
        float bx=x,by=y,bz=z;
        snow_hand(s,17,phase*15,angle,&bx,&by,&bz);
        snow_charge(s,bx,by,bz+.05f,t,charge);
    }
    return story_head(s,vp,x+.34f*lean,y+1.58f-.23f*lean,z+.13f*lean);
}

static SDL_Point story_snow(PszOffice *o,SDL_Rect vp,const PszFrontendUiState *fe,const char *line) {
    uint32_t now=SDL_GetTicks();
    if (o->snow==SNOW_AWAKENING) return snow_wake(o,vp,fe,line,now);
    if (o->scene.has_residents && (unsigned)fe->cc_mag_col<5)
        office_draw_mesh(&o->scene,MARKET_MAG+fe->cc_mag_col,0,0,0,field_turn,0,now*.00065f);
    return snow_throw(o,vp,fe,line,now);
}
#endif
