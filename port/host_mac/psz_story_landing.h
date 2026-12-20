/* Human Valley checkpoint, st01h_ev06. The script owns the text, pauses,
 * and skip controls. Actions run once at their cue, however long a player
 * holds a page open. The long e12 pause gives Sarisa time to approach. */
#ifndef PSZ_STORY_LANDING_H
#define PSZ_STORY_LANDING_H

enum {
    LAND_IMPACT=1, LAND_LOOK, LAND_NOTICE, LAND_APPROACH, LAND_CHECK,
    LAND_PANIC, LAND_PREPARE, LAND_RESTA, LAND_RELIEF, LAND_WORRY,
    LAND_WAIT, LAND_WAKE, LAND_JUMP, LAND_SORRY, LAND_FLEE
};

static void landing_cue(PszOffice *o,const char *line,uint32_t now) {
    if (!o->beat) o->landing_start=now;
    int beat=o->beat?o->beat:LAND_IMPACT;
    if (!line) {
        if (beat==LAND_NOTICE) beat=LAND_APPROACH;
        if (beat==LAND_WAIT) beat=LAND_WAKE;
        if (beat==LAND_SORRY) beat=LAND_FLEE;
    } else {
        /* Several pages share a single script message. Match the US
         * cues, including the silent page immediately after the cast. */
        static const struct { const char *text; int beat; } cues[]={
            {"So, this is the surface",LAND_LOOK}, {"Somebody's lying",LAND_NOTICE},
            {"A human?",LAND_CHECK}, {"This is bad!",LAND_PANIC},
            {"A-ha! Techniques!",LAND_PREPARE}, {"Resta!",LAND_RESTA},
            {"I think it worked",LAND_RELIEF}, {"But wake up",LAND_WORRY},
            {"When you get up",LAND_WAIT}, {"Eeeeek!",LAND_JUMP},
            {"I'm sorryyy!",LAND_SORRY}
        };
        for (size_t i=0;i<SDL_arraysize(cues);i++)
            if (strstr(line,cues[i].text)) { beat=cues[i].beat; break; }
    }
    if (beat>o->beat) {
        o->beat=beat;
        o->beat_start=now;
    }
}

static float landing_ease(float t) {
    t=SDL_clamp(t,0.f,1.f);
    return t*t*(3-2*t);
}

/* Screen-facing particles in the field depth buffer. A bright core and
 * narrow outline keep the shapes readable at the game's pixel scale. */
enum { PARTICLE_DUST, PARTICLE_SPARK, PARTICLE_SNOW, PARTICLE_SMOKE };
static void landing_particle(OfficeScene *s,float x,float y,float z,float radius,
                             uint32_t rgb,float opacity,int kind) {
    OfficeVertex p=office_project(s,x,y,z);
    float r=radius*p.z*s->h*s->cam.zoom;
    if (r<.5f || opacity<=0) return;
    for (int j=SDL_max(0,(int)(p.y-r));j<=SDL_min(s->h-1,(int)(p.y+r));j++) {
        for (int i=SDL_max(0,(int)(p.x-r));i<=SDL_min(s->w-1,(int)(p.x+r));i++) {
            int k=j*s->w+i;
            if (s->depth[k]>p.z+.002f) continue;
            float dx=fabsf(i-p.x)/r, dy=(j-p.y)/r;
            float d=kind==PARTICLE_SPARK?sqrtf(dx)+sqrtf(fabsf(dy)):dx*dx+dy*dy;
            if (d>1) continue;
            uint32_t color=kind==PARTICLE_SMOKE?rgb:kind==PARTICLE_SPARK?(d<.71f?0xfffef1:rgb):
                           kind==PARTICLE_SNOW?(dy>.35f?0xa0caef:dy<-.40f?0xffffff:rgb):
                           (dy>.35f?0xc78148:dy<-.55f?0xffebba:rgb);
            uint32_t a=(uint32_t)(255*opacity*SDL_min(1.f,(1-d)*5)), b=255-a;
            uint32_t dst=s->pixels[k];
            s->pixels[k]=0xff000000u |
                ((((color&0xff00ff)*a+(dst&0xff00ff)*b)>>8)&0xff00ff) |
                ((((color&0xff00)*a+(dst&0xff00)*b)>>8)&0xff00);
        }
    }
}

static void landing_dust(OfficeScene *s,float x,float z,float age,float size) {
    if (age<0 || age>=1) return;
    float r=size*(.32f+.68f*sqrtf(age)), y=.055f+age*size*2.3f;
    float opacity=.88f*(1-age*age);
    landing_particle(s,x,y,z,r,0xf2bf7b,opacity,0);
    landing_particle(s,x+.82f*r,y+.17f*r,z+.05f,r*.74f,0xffd99b,opacity,0);
    landing_particle(s,x-.51f*r,y+.58f*r,z+.1f,r*.56f,0xf9ce8f,opacity,0);
    landing_particle(s,x+1.55f*r,y+1.25f*r,z,r*.22f,0xffda93,opacity,0);
    landing_particle(s,x+.37f*r,y+1.75f*r,z,r*.16f,0xffda93,opacity,0);
}

/* The same expanding mint ring and rising motes as the Godot support
 * technique. The story cast never spends PP or changes battle HP. */
static void landing_resta(OfficeScene *s,float t) {
    if (t<0 || t>1.5f) return;
    float u=SDL_min(1.f,t/.95f), radius=.36f+.88f*landing_ease(u);
    for (int i=0;i<128;i++) {
        float a=i*.04908739f;
        landing_particle(s,radius*cosf(a),.06f,radius*sinf(a),.065f,0x65ffac,1-u,1);
    }
    for (int i=0;i<32;i++) {
        float k=t-.014f*i;
        if (k<0 || k>1) continue;
        float a=i*2.39996f+k, r=.28f+(i%4)*.14f;
        float pulse=sinf(k*3.14159f);
        landing_particle(s,cosf(a)*r,.13f+k*(1.1f+.11f*(i%5)),sinf(a)*r,
                         pulse*(i%3?.093f:.165f),0x51ff99,pulse,1);
    }
}

static float landing_dash(float t) {
    /* Two short steps, then a dash diagonally up the path. */
    t=SDL_clamp(t-.32f,0.f,1.55f);
    return 6.6f*t*t/(t+.47f);
}

static void story_landing(PszOffice *o,SDL_Renderer *r,SDL_Rect vp,
                          const PszFrontendUiState *fe,const char *line) {
    OfficeScene *s=&o->scene;
    uint32_t now=SDL_GetTicks();
    landing_cue(o,line,now);
    int beat=o->beat;
    float t=(now-o->beat_start)*.001f, clock=now*.001f;
    /* Finishing the short first line early must not cut the fall short. */
    float impact=(now-o->landing_start)*.001f;
    float fall=landing_ease((impact-.1f)/.8f);
    float rise=beat<LAND_WAKE?0:beat==LAND_WAKE?landing_ease((t-.25f)/1.13f):1;
    float down=fall*(1-rise);
    float px=-.47f*(1-fall), yaw=-1.55f+.22f*rise;
    if (s->has_residents && (unsigned)fe->cc_mag_col<5)
        office_draw_mesh(s,MARKET_MAG+fe->cc_mag_col,px+.4f*down,-.89f*down,0,field_turn,0,clock*.65f);
    office_shadow(s,px,0,0);
    if (down>.4f) {
        office_shadow(s,px+.47f*down,0,0);
        office_shadow(s,px-.48f*down,0,0);
    }
    story_player(s,fe,px,0,0,yaw,rise>=1?HUNTER_IDLE:rise>0?MOTION_RISE:MOTION_FALL,
                 rise>=1?clock*.5f:rise>0?rise:fall);

    float x=-.58f,z=-.91f,angle=.93f,y=0,phase=clock*.51f;
    int motion=MOTION_IDLE;
    if (beat<=LAND_NOTICE) {
        x=-2.25f; z=-2.30f;
        if (beat==LAND_IMPACT) {
            motion=MOTION_LEAN;
            phase=1-landing_ease((t-.28f)/.76f);
            angle=-.23f;
        } else if (beat==LAND_LOOK) {
            angle=-.23f-.91f*landing_ease(t/1.65f)+1.35f*landing_ease((t-2)/2.4f);
        } else angle=.21f+.68f*landing_ease(t/.39f);
    } else if (beat==LAND_APPROACH) {
        float run=SDL_clamp(t/1.15f,0.f,1.f);
        x-=1.67f*(1-run); z-=1.39f*(1-run);
        if (run<1) { motion=MOTION_RUN; phase=run*2; }
        else {
            motion=MOTION_LEAN;
            float glance=landing_ease((t-3.3f)/.8f)-landing_ease((t-4.7f)/1.4f);
            phase=landing_ease((t-1.15f)/1.12f)-.89f*glance;
            angle-=1.45f*glance;
        }
    } else if (beat==LAND_CHECK || beat==LAND_PANIC || beat==LAND_PREPARE) {
        motion=MOTION_LEAN;
        if (beat==LAND_CHECK) phase=.94f+.06f*cosf(t*2.8f);
        if (beat==LAND_PANIC) phase=1-.92f*landing_ease(t/.35f)+.76f*landing_ease((t-.52f)/.51f);
        if (beat==LAND_PREPARE) phase=.84f*(1-landing_ease(t/.4f));
    } else if (beat==LAND_RESTA) {
        if (t<1.03f) { motion=MOTION_CAST; phase=landing_ease(t/1.03f); }
    } else if (beat<=LAND_WAIT) {
        motion=MOTION_LEAN;
        phase=beat==LAND_RELIEF?.6f*landing_ease(t/.86f):.6f;
    } else if (beat==LAND_WAKE) {
        float step=landing_ease((t-.32f)/.7f);
        x-=step*.53f; z+=step*.36f;
        motion=MOTION_LEAN; phase=.6f*(1-step);
    } else {
        x=-1.11f; z=-.55f; angle=1.1f;
        if (beat==LAND_JUMP) {
            float u=SDL_min(t/.44f,1.f);
            y=1.39f*u*(1-u);
            x-=.55f*u;
        } else if (beat==LAND_SORRY) {
            x-=.55f;
            motion=MOTION_LEAN; phase=sinf(SDL_min(1.f,t/.55f)*3.14159f);
        } else {
            float d=landing_dash(t);
            x-=.55f+d; z-=.48f*d;
            angle+=3.15f*landing_ease(t/.21f);
            motion=MOTION_RUN; phase=t*3.2f;
        }
    }
    office_shadow(s,x,0,z);
    office_draw_mesh(s,17,x,y,z,angle,motion,phase);
    if (impact<1.2f) {
        for (int i=0;i<13;i++) {
            float a=i*.48332f, radius=.34f+1.9f*impact;
            landing_dust(s,-2.25f+cosf(a)*radius,-2.3f+sinf(a)*radius,impact/1.2f,.14f+.04f*(i%3));
        }
    }
    if (beat==LAND_RESTA) landing_resta(s,t-.34f);
    if (beat==LAND_FLEE) {
        /* Derive each puff from the footfall time, independent of FPS.
         * It stays where the foot pushed off and drifts back as it fades. */
        for (int i=0;i<10;i++) {
            float step=.17f+i*.15625f, age=(t-step)/.88f;
            float d=landing_dash(step);
            landing_dust(s,-1.66f-d+.68f*age,-.55f-.48f*d+.12f*(i%2),age,.28f+.06f*(i%3));
        }
    }
    if (office_present(s,r,vp) && line) {
        float lean=motion==MOTION_LEAN?phase:0;
        SDL_Point head=story_head(s,vp,x+.31f*lean,y+1.58f-.19f*lean,z+.19f*lean);
        story_balloon(s,r,vp,line,fe->story_visible,head);
    }
}
#endif
