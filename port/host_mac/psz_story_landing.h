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

typedef struct {
    float dx[2],dy[2],dz[2]; /* boot offsets relative to the moving hips */
    float blend;
    float cast_cos,cast_sin;
} LandingSteps;

/* The ROM city idle turns 45 degrees to one side. Authored packs use a
 * forward idle. Measure the line across the cuffs in the reference pose
 * so the walk faces down the path with either set of samples. */
static float landing_stance(const OfficeScene *s) {
    for (int k=0;k<s->count;k++) {
        const OfficeMesh *m=&s->meshes[k];
        if (m->id!=17) continue;
        float xx_zz=0,xz=0;
        for (uint32_t i=0;i<m->n;i++) {
            const float *v=m->xyz+3*i;
            if (v[1]<.60f || v[1]>1.03f || v[0]*v[0]+v[2]*v[2]<.24f*.24f) continue;
            xx_zz+=v[0]*v[0]-v[2]*v[2];
            xz+=v[0]*v[2];
        }
        if (xz || xx_zz) return .5f*atan2f(2*xz,xx_zz);
    }
    return 0;
}

/* During each stride one boot holds its world position. The other passes
 * it, with half strides at either end so both feet start and finish level.
 * For a sidestep the trailing boot closes before the lead boot moves again. */
static float landing_walk(LandingSteps *feet,float u,int sideways,float dx,float dz,float angle) {
    int count=sideways?4:5;
    float time=SDL_clamp(u,0.f,1.f)*count;
    int step=SDL_min((int)time,count-1), swing=step%2;
    float t=time-step, arc=4*t*(1-t), plant, from, to, root;
    if (sideways) {
        from=(step/2)*.5f;
        to=from+.5f;
        plant=swing?to:from;
        root=(step+t)/count;
    } else {
        plant=step*.25f;
        from=SDL_max(0.f,plant-.25f);
        to=SDL_min(1.f,plant+.25f);
        root=step==0?.125f*t*t:step==4?1-.125f*(1-t)*(1-t):(step+t-.5f)*.25f;
    }
    float forward=dx*sinf(angle)+dz*cosf(angle), side=dx*cosf(angle)-dz*sinf(angle);
    for (int i=0;i<2;i++) {
        float pos=i==swing?from+(to-from)*landing_ease(t):plant;
        feet->dx[i]=side*(pos-root);
        feet->dz[i]=forward*(pos-root);
        feet->dy[i]=i==swing?arc*(sideways?.08f:.12f):0;
    }
    return root;
}

/* Sarisa's idle stance is turned slightly across the model axes. Split
 * her legs in that stance, then blend through the knees to the moving
 * torso. The baked bow tips the entire body, including the soles. */
static void landing_pose(const void *context,const float *idle,float *x,float *y,float *z) {
    const LandingSteps *feet=context;
    int leg=idle[0]+idle[2]>0;
    float upper=landing_ease((idle[1]-.40f)/.24f)*feet->blend;
    float boot=1-landing_ease((idle[1]-.18f)/.52f);
    float knee=1-fabsf(2*boot-1);
    /* The technique already faces forward. Keep its aim independent of
     * the idle correction while the boots stay in the same stance. */
    float px=feet->cast_cos*(*x)-feet->cast_sin*(*z);
    float pz=feet->cast_cos*(*z)+feet->cast_sin*(*x);
    *x=idle[0]+(px-idle[0])*upper+boot*feet->dx[leg];
    *y=idle[1]+(*y-idle[1])*upper+boot*feet->dy[leg];
    *z=idle[2]+(pz-idle[2])*upper+boot*feet->dz[leg]+knee*feet->dy[leg];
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

    float stance=landing_stance(s);
    float x=-.58f,z=-.91f,angle=1.06f+stance,y=0,phase=clock*.51f;
    LandingSteps feet={.blend=1,.cast_cos=1};
    int motion=MOTION_IDLE;
    if (beat<=LAND_NOTICE) {
        x=-2.25f; z=-2.30f;
        if (beat==LAND_IMPACT) {
            motion=MOTION_LEAN;
            phase=1-landing_ease((t-.28f)/.76f);
            angle=stance-.23f;
        } else if (beat==LAND_LOOK) {
            angle=stance-.23f-.91f*landing_ease(t/1.65f)+1.35f*landing_ease((t-2)/2.4f);
        } else angle=stance+.21f+.85f*landing_ease(t/.39f);
    } else if (beat==LAND_APPROACH) {
        float walk=t/1.5f;
        if (walk<1) {
            float progress=landing_walk(&feet,walk,0,1.67f,1.39f,angle);
            x-=1.67f*(1-progress); z-=1.39f*(1-progress);
            motion=MOTION_ACTION; phase=walk*2.5f;
            feet.blend=.38f*landing_ease(walk*8)*landing_ease((1-walk)*8);
        } else {
            motion=MOTION_LEAN;
            float glance=landing_ease((t-3.3f)/.8f)-landing_ease((t-4.7f)/1.4f);
            phase=landing_ease((t-1.5f)/1.12f)-.89f*glance;
            angle-=1.45f*glance;
        }
    } else if (beat==LAND_CHECK || beat==LAND_PANIC || beat==LAND_PREPARE) {
        motion=MOTION_LEAN;
        if (beat==LAND_CHECK) phase=.94f+.06f*cosf(t*2.8f);
        if (beat==LAND_PANIC) phase=1-.92f*landing_ease(t/.35f)+.76f*landing_ease((t-.52f)/.51f);
        if (beat==LAND_PREPARE) phase=.84f*(1-landing_ease(t/.4f));
    } else if (beat==LAND_RESTA) {
        if (t<1.03f) {
            motion=MOTION_CAST; phase=landing_ease(t/1.03f);
            feet.blend=landing_ease(t/.13f)*landing_ease((1.03f-t)/.16f);
            feet.cast_cos=cosf(stance);
            feet.cast_sin=sinf(stance);
        }
    } else if (beat<=LAND_WAIT) {
        motion=MOTION_LEAN;
        phase=beat==LAND_RELIEF?.6f*landing_ease(t/.86f):.6f;
    } else if (beat==LAND_WAKE) {
        float step=landing_walk(&feet,(t-.23f)/1.02f,1,-.53f,.36f,angle);
        x-=step*.53f; z+=step*.36f;
        motion=MOTION_LEAN; phase=.6f*(1-step);
    } else {
        x=-1.11f; z=-.55f;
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
            float turn=landing_ease(t/.32f);
            angle+=(4.27f-angle)*turn;
            if (d>0) {
                motion=MOTION_RUN;
                phase=(t-.32f)*3.2f;
            } else {
                motion=MOTION_LEAN;
                phase=.28f*turn;
            }
        }
    }
    office_shadow(s,x,0,z);
    office_draw_posed(s,17,x,y,z,angle,motion,phase,NULL,motion==MOTION_RUN?NULL:landing_pose,&feet);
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
