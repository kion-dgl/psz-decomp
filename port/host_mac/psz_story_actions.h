/* Local offsets in the normal field camera. An unset role continues to
 * use story_guest (including its late entrance and normal idle). */
#ifndef PSZ_STORY_ACTIONS_H
#define PSZ_STORY_ACTIONS_H
typedef struct {
    int set, hidden, motion, detached, mesh;
    float x,y,z,yaw,phase,head;
} StoryPose;
typedef struct {
    StoryPose role[32]; /* 0 is the player, 1..31 are story_actor IDs */
    StoryPose shell, spare;
    float smoke, warp;
    float mag_x,mag_y,mag_z;
    float dust, dust_x,dust_z;
    StoryPose threat;
    StoryPose pack[3], raider, companion_mag;
    float trap_x, trap_z, alarm, pulse, shade, drop;
    int flowers, terminal;
    float splash;
} FieldPoses;

static StoryPose act_idle(float x,float z,float yaw,float clock) {
    return (StoryPose){.set=1,.x=x,.z=z,.yaw=yaw,.phase=clock*.48f};
}
static void act_pose(StoryPose *p,int motion,float phase) {
    p->motion=motion;
    p->phase=phase;
}
static float act_angle(float a,float b,float t) {
    return a+atan2f(sinf(b-a),cosf(b-a))*t;
}
/* Face the direction of motion during travel, then turn to the listener.
 * Settle on the destination even if a frame is dropped or the page held. */
static StoryPose act_move(float x,float z,float tx,float tz,float yaw,float t,
                          float duration,float clock,int run) {
    if (t<0) return act_idle(x,z,yaw,clock);
    float u=SDL_clamp(t/duration,0.f,1.f);
    float f=landing_ease(u),d=hypotf(tx-x,tz-z);
    float heading=act_angle(atan2f(tx-x,tz-z),yaw,landing_ease((u-.72f)/.28f));
    StoryPose p=act_idle(x+(tx-x)*f,z+(tz-z)*f,heading,clock);
    if (t>=0 && u<1) act_pose(&p,run?MOTION_RUN:MOTION_ACTION,f*d*(run?.47f:.78f));
    return p;
}
static void act_kneel(StoryPose *p,float amount) {
    if (amount>0) {
        act_pose(p,MOTION_KNEEL,amount);
        p->head=-.43f*amount;
    }
}
static void act_stumble(StoryPose *p,float t) {
    float step=landing_ease(t/.46f), hop=landing_ease((t-.99f)/.40f);
    float wobble=landing_ease((t-.36f)/.6f)*(1-landing_ease((t-.99f)/.38f));
    p->x-=.37f*(step-hop);
    p->z-=.25f*(step-hop);
    p->yaw-=.41f*step*(1-hop)+.26f*wobble*sinf(t*23);
    p->y=1.15f*hop*(1-hop)-.08f*wobble;
    if (t<.36f) act_pose(p,MOTION_ACTION,step*.42f);
    if (wobble>0) act_pose(p,MOTION_BALANCE,wobble);
    if (t>1.39f && t<2.3f) {
        float bend=.66f*sinf((t-1.39f)*3.14159f/.91f);
        act_pose(p,MOTION_LEAN,bend);
        p->head=-.21f*bend;
    }
}
static void act_arena(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    StoryPose *hunter=&f->role[0], *sar=&f->role[1], *kai=&f->role[2];
    float clock=now*.001f, entry=(now-a->entered)*.001f;
    float t=(now-a->accepted)*.001f;
    int answer=a->answer;
    if (a->scene==ACT_DRAGON) {
        /* The hunter first appears in the arena after the dragon plate. */
        if (strstr(line,"one from before") || strstr(line,"help me fight")) action_cue(a,1,now);
        *sar=act_idle(-1.07f,.04f,2.91f,clock);
        if (!a->cue) {
            act_pose(sar,MOTION_LEAN,.43f+.12f*sinf(8*clock));
            sar->head=-.11f;
        } else sar->yaw-=1.47f*landing_ease((now-a->start)/320.f);
        if (answer==1) *hunter=act_move(2.85f,.82f,.10f,-.54f,-2.88f,entry-.17f,.87f,clock,1);
        else *hunter=act_move(1.63f,.66f,.17f,.19f,-1.87f,a->cue==2?2:a->cue?(now-a->start)*.001f:-1,.92f,clock,0);
        if (!a->cue && answer!=1) hunter->yaw=-1.83f;
        if (strstr(line,"We can talk when")) action_cue(a,2,now);
        if (a->cue==2) {
            float u=landing_ease((now-a->start)/370.f);
            sar->yaw=act_angle(1.44f,2.94f,u);
            hunter->yaw=act_angle(hunter->yaw,-2.92f,u);
        }
    } else if (a->scene==ACT_SCOUT) {
        if (strstr(line,"I'll go see what I can see")) action_cue(a,1,now);
        if (!*line && a->cue==1) action_cue(a,2,now);
        if (strstr(line,"I came running") || strstr(line,"Sorry to keep you waiting") ||
                     strstr(line,"You've got courage")) action_cue(a,3,now);
        float u=(now-a->start)*.001f;
        if (a->cue==2) {
            *sar=act_move(-1.10f,.88f,-6,-3,-2.2f,u,1.18f,clock,1);
            sar->hidden=u>=1.18f;
        }
        if (a->cue>=3) {
            *sar=act_move(-4.8f,-.5f,-1.1f,.62f,2.26f,u,.99f,clock,1);
            *kai=act_move(5,-1.75f,1.15f,-.66f,-1.77f,u-(answer==1?0:.29f),1.03f,clock,1);
            *hunter=act_idle(0,0,answer==1?3.09f:-1.25f,clock);
            if (answer==1) act_pose(hunter,MOTION_READY,.42f);
            if (answer==2) *hunter=act_move(0,0,-.46f,-.36f,-.78f,u,.62f,clock,0);
        }
    } else if (a->scene==ACT_RESCUE && answer) {
        /* In both arenas the reply remains selected after the cutaway. */
        float u=landing_ease(entry/.48f);
        *hunter=act_idle(0,0,-.9f,clock);
        *kai=act_idle(1.02f,-.62f,-1.15f,clock);
        *sar=act_idle(-1.10f,.88f,2.24f,clock);
        if (answer==1) {
            *hunter=act_move(0,0,-.32f,-1.15f,-2.91f,entry,.55f,clock,0);
            hunter->y=1.26f*u*(1-u);
            if (u==1) act_pose(hunter,MOTION_READY,.38f);
        } else if (answer==2) {
            *kai=act_move(1.02f,-.62f,.45f,-1.63f,-2.85f,entry,.65f,clock,1);
            hunter->yaw=act_angle(-.9f,2.57f,u);
        } else {
            *hunter=act_move(0,0,-.78f,1.01f,-2.95f,entry,.57f,clock,0);
            *sar=act_move(-1.1f,.88f,-1.41f,-.17f,2.9f,entry,.5f,clock,0);
            kai->yaw+=.54f*u;
        }
    } else if (a->scene==ACT_STRIKE && a->bolts) {
        float hit=(now-a->strike)*.001f;
        float jump=SDL_min(1.f,hit/.46f);
        float brace=landing_ease(hit/.15f)*(1-landing_ease((hit-.44f)/.58f));
        *sar=act_idle(-1.1f-.31f*brace,.88f,2.62f,clock);
        *kai=act_idle(1.02f+.36f*brace,-.62f,-2.36f,clock);
        *hunter=act_idle(0,.43f*brace,-2.81f,clock);
        sar->y=.81f*jump*(1-jump);
        if (hit<.8f) act_pose(sar,MOTION_RECOIL,hit/.8f);
        if (brace>0) {
            act_pose(hunter,MOTION_READY,.37f);
            act_pose(kai,MOTION_READY,.31f);
        }
        if (answer==1) act_pose(hunter,MOTION_READY,landing_ease(t/.45f)*.52f);
        if (answer==2) *hunter=act_move(0,0,-.76f,-.61f,1.81f,t,.57f,clock,0);
        if (answer==3) hunter->yaw=act_angle(-2.81f,2.98f,landing_ease(t/.45f));
    } else if (a->scene==ACT_WARNING) {
        if (strstr(line,"Grrrr")) action_cue(a,1,now);
        if (strstr(line,"Behind you!")) action_cue(a,2,now);
        if (strstr(line,"C-Captain Reve")) action_cue(a,3,now);
        float u=landing_ease((now-a->start)/320.f);
        if (a->cue) *kai=act_idle(1.02f,-.62f,-1.15f-.97f*(a->cue==1?u:1),clock);
        if (a->cue>=2) {
            *sar=act_idle(-1.1f,.88f,2.24f+1.45f*(a->cue==2?u:1),clock);
            if (a->cue==2) sar->y=u*(1-u);
        }
        if (answer==1) {
            *hunter=act_idle(0,0,-1.77f,clock);
            if (t<.84f) act_pose(hunter,MOTION_CALL,sinf(t*3.14159f/.84f));
        }
        if (answer==2) *hunter=act_move(0,0,-.63f,-.27f,-2.19f,t,.42f,clock,0);
        if (answer==3) *hunter=act_idle(0,0,act_angle(-.9f,2.14f,landing_ease(t/.4f)),clock);
        if (a->cue==3) f->role[6]=act_move(-4.6f,-1.1f,-2.60f,-.94f,.88f,(now-a->start)*.001f,.73f,clock,0);
    }
}

/* Branches of a short electrical discharge, with the same fixed origin
 * as the damaged machinery. Each native thunder request fires one bolt. */
static void act_thunder(OfficeScene *s,const StoryAction *a,uint32_t now) {
    float t=(now-a->strike)*.001f;
    if (!a->bolts || t>1.25f) return;
    float x=a->bolts==1?-.64f:.43f, z=-2.26f;
    if (t<.37f) {
        for (int i=0;i<154;i++) {
            float u=i/153.f,j=floorf(t*14)*1.27f;
            float dx=.115f*sinf(39*u+j)+.061f*sinf(91*u-j);
            landing_particle(s,x+dx+u*.65f,.24f+u*4,z,.11f,0x689eff,.86f,PARTICLE_SPARK);
        }
    }
    for (int i=0;i<27;i++) {
        float angle=i*2.4f, speed=1.1f+.29f*(i%5);
        float y=.25f+t*(2.4f+(i%7)*.48f-5*t);
        if (y>0) landing_particle(s,x+cosf(angle)*t*speed,y,z+sinf(angle)*t*speed,
                                  .092f,0xffd35c,1-t/1.25f,PARTICLE_SPARK);
    }
}

static void act_impostors(StoryAction *a,FieldPoses *f,int speaker,const char *line,uint32_t now) {
    float clock=now*.001f;
    StoryPose *sar=&f->role[1], *kai=&f->role[2], *ogi=&f->role[3];
    if (a->scene==ACT_COPY_OGI) {
        StoryPose *copy=&f->role[30];
        if (strstr(line,"I will do that.")) action_cue(a,1,now);
        if (speaker==30) action_cue(a,2,now);
        if (strstr(line,"Buh-bye!")) action_cue(a,3,now);
        if (speaker==3 && strstr(line,"You called?")) action_cue(a,4,now);
        float t=(now-a->start)*.001f;
        *ogi=act_idle(-2.2f,-1.05f,1.22f,clock);
        if (a->cue==1) *ogi=act_move(-2.2f,-1.05f,-5.5f,-3,-2.3f,t-.35f,1.13f,clock,0);
        if (a->cue==2) *copy=act_move(-4.6f,-2,-2.2f,-1.05f,1.22f,t,.74f,clock,0);
        if (a->cue==3) *copy=act_move(-2.2f,-1.05f,-5.6f,-2.15f,-1.96f,t-.44f,.72f,clock,0);
        if (a->cue==4) {
            *ogi=act_move(4.65f,-1.74f,2.18f,-1.44f,-1.24f,t,.69f,clock,0);
            *sar=act_idle(-1.1f,.88f,3.66f-1.48f*landing_ease(t/.26f),clock);
            sar->yaw+=1.43f*(landing_ease((t-.86f)/.24f)-landing_ease((t-1.35f)/.29f));
        }
        ogi->hidden=(a->cue==1 && t>1.5f) || a->cue==2 || a->cue==3;
        copy->hidden=a->cue<2 || a->cue>3 || (a->cue==3 && t>1.16f);
        return;
    }

    /* The double flees along the path the real Kai uses to return.
     * Keep the hunter and Ogi behind the chase so the kick reads in profile. */
    StoryPose *copy=&f->role[29];
    if (strstr(line,"Okay, sorry.")) action_cue(a,1,now);
    if (speaker==29) action_cue(a,2,now);
    if (speaker==29 && strstr(line,"Ha ha")) action_cue(a,3,now);
    if (strstr(line,"Stop right there")) action_cue(a,4,now);
    if (speaker==2 && strstr(line,"Hey Sarisa,")) action_cue(a,5,now);
    if (strstr(line,"Justice is served")) action_cue(a,6,now);
    if (strstr(line,"I'll chase him")) action_cue(a,7,now);
    float t=(now-a->start)*.001f;
    f->role[0]=act_idle(-.36f,-1.51f,-.44f,clock);
    *ogi=act_idle(-2.14f,-1.48f,1.06f,clock);
    *sar=act_idle(-1.16f,.71f,1.59f,clock);
    *kai=act_idle(1.26f,.18f,-1.46f,clock);
    if (a->cue==1) *kai=act_move(1.26f,.18f,4.8f,-1.37f,2.07f,t-.13f,.86f,clock,1);
    if (a->cue==2) *copy=act_move(4.5f,-.91f,.92f,.28f,-1.46f,t,.87f,clock,1);
    if (a->cue==3) *copy=act_move(.92f,.28f,4.8f,-1.37f,2.07f,t-.46f,.89f,clock,1);
    copy->hidden=a->cue<2 || a->cue>3 || (a->cue==3 && t>=1.35f);
    kai->hidden=(a->cue==1 && t>=.99f) || (a->cue>=2 && a->cue<=4);
    if (a->cue>=4) {
        *sar=act_move(-1.16f,.71f,.04f,.66f,1.62f,a->cue==4?t-.12f:2,.51f,clock,1);
        f->role[0].yaw=.56f;
    }
    if (a->cue==5) *kai=act_move(4.8f,-1.37f,1.39f,.54f,-1.46f,t,.84f,clock,1);
    if (a->cue>=6) {
        float hit=a->cue==6?t:2;
        float u=SDL_clamp((hit-.13f)/.63f,0.f,1.f);
        float extension=landing_ease(u/.47f)-landing_ease((u-.61f)/.39f);
        sar->x+=.63f*landing_ease(u)-.32f*landing_ease((hit-.77f)/.27f);
        sar->y=2.36f*u*(1-u);
        if (u>0 && u<1) act_pose(sar,MOTION_KICK,extension);
        float down=landing_ease((hit-.45f)/.54f);
        *kai=act_idle(1.39f+.42f*down,.54f,-1.48f,clock);
        if (hit>=.45f) {
            act_pose(kai,MOTION_FALL,down);
            kai->head=-1.39f*down;
        }
        if (hit>1.05f) sar->yaw+=.46f*landing_ease((hit-1.05f)/.42f);
    }
    if (a->cue==7 && t>.85f) {
        float run=t-.85f;
        float d=landing_dash(run);
        *sar=act_idle(.35f+d,.66f-.67f*d,2.16f,clock);
        act_pose(sar,MOTION_RUN,run*3.2f);
        sar->hidden=d>5;
        f->dust=run;
        f->dust_x=.35f;
        f->dust_z=.66f;
    }
}

static void act_side(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    float clock=now*.001f,entry=(now-a->entered)*.001f, choice=(now-a->accepted)*.001f;
    StoryPose *hunter=&f->role[0],*sar=&f->role[1],*reve=&f->role[6];
    switch (a->scene) {
    case ACT_MAG:
        if (a->answer==2) {
            float u=landing_ease(choice/.66f)-landing_ease((choice-2.08f)/.7f);
            float pat=sinf(14*choice)*u;
            *sar=act_idle(-1.1f,.88f,2.24f,clock);
            act_pose(sar,MOTION_REACH,(.91f+.08f*pat)*u);
            f->mag_x=-1.20f*u;
            f->mag_z=.69f*u;
            f->mag_y=(-.48f+.062f*pat)*u;
        }
        break;
    case ACT_BAIT: {
        if (strstr(line,"Over here!")) action_cue(a,1,now);
        if (strstr(line,"really coming this way")) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        StoryPose *n=&f->role[18];
        *n=act_idle(-1.10f,.88f,2.24f,clock);
        if (a->cue==1) {
            *n=act_move(-1.1f,.88f,-.88f,-1.03f,3,t,.63f,clock,0);
            if (t>.63f) {
                float hop=fmodf(t-.63f,.4f)/.4f;
                n->y=t<1.83f?.59f*hop*(1-hop):0;
                act_pose(n,MOTION_WAVE,.81f+.18f*sinf(t*10));
            }
        }
        if (a->cue==2) *n=act_move(-.88f,-1.03f,-1.1f,.56f,2.68f,t,.58f,clock,0);
        if (a->answer==1) *hunter=act_move(0,0,-.37f,-1.08f,-2.79f,choice,.52f,clock,0);
        if (a->answer==2) *n=act_move(-1.1f,.56f,-1.62f,1.f,2.45f,choice,.55f,clock,0);
        break;
    }
    case ACT_CHILDREN: {
        if (strstr(line,"gather 'round")) action_cue(a,1,now);
        float t=(now-a->start)*.001f;
        f->role[16]=a->cue?act_move(2.27f,-1.76f,1.23f,-.45f,-1.25f,t,.89f,clock,0):
                           act_move(1.02f,-.62f,2.27f,-1.76f,-1.1f,entry-.64f,.71f,clock,0);
        f->role[17]=a->cue?act_move(-3.43f,-1.62f,-2.44f,-.78f,1.18f,t-.18f,.72f,clock,0):
                           act_move(-2.44f,-.78f,-3.43f,-1.62f,.7f,entry-.80f,.74f,clock,0);
        f->role[2]=act_idle(-1.1f,.88f,2.24f+1.26f*(landing_ease((entry-1.7f)/.31f)-landing_ease((entry-2.56f)/.38f)),clock);
        break;
    }
    case ACT_GUARD: {
        if (strstr(line,"Enough of this foolishness")) action_cue(a,1,now);
        if (strstr(line,"Wh-What?!")) action_cue(a,2,now);
        float u=(now-a->start)*.001f;
        if (a->cue==1) *reve=act_move(-1.1f,.88f,-1,-1.06f,3.06f,u-.37f,.95f,clock,0);
        if (a->cue==2) *reve=act_idle(-1,-1.06f,3.06f,clock);
        if (a->answer==1) *hunter=act_move(0,0,-.53f,-1.86f,-2.93f,choice,.56f,clock,0);
        if (a->answer==2) {
            *reve=act_move(-1,-1.06f,-1.35f,.46f,2.87f,choice,.57f,clock,0);
            *hunter=act_idle(0,0,-1.98f,clock);
            if (choice<.81f) act_pose(hunter,MOTION_CALL,sinf(choice*3.14159f/.81f));
        }
        break;
    }
    case ACT_FEAR: case ACT_COURAGE: case ACT_RELIEF: case ACT_RECOVER: {
        float u=a->answer?landing_ease(choice/.8f):0;
        *sar=act_idle(-1.1f,.88f,2.24f,clock);
        if (a->scene==ACT_FEAR || a->scene==ACT_COURAGE) {
            float tremble=1-u;
            sar->x+=.025f*sinf(28*clock)*tremble;
            sar->z+=.25f*tremble;
            sar->yaw+=.75f*u;
            if (tremble>0) act_pose(sar,MOTION_LEAN,tremble*(.45f+.055f*cosf(clock*27)));
            if (a->scene==ACT_COURAGE && u==1) sar->yaw=2.99f;
        } else if (a->scene==ACT_RELIEF) {
            if (strstr(line,"jelly") || strstr(line,"collecting the slime")) action_cue(a,1,now);
            if (a->cue) act_kneel(sar,landing_ease((now-a->start)/680.f));
        } else act_kneel(sar,1-landing_ease((entry-.52f)/.83f));
        break;
    }
    case ACT_EXHAUSTED: case ACT_VOICE: {
        int voice=a->scene==ACT_VOICE;
        if (strstr(line,voice?"Ah?!":"Hold it, Reve")) action_cue(a,1,now);
        float t=(now-a->start)*.001f;
        *reve=act_move(1.02f,-.62f,1.27f,-1.85f,2.92f,entry-.42f,.81f,clock,0);
        if (a->cue) {
            reve->yaw=act_angle(2.92f,voice?1.13f:-.53f,landing_ease(t/.27f));
            *sar=act_move(-1.10f,.88f,voice?-1.07f:-.92f,voice?-.68f:-2.05f,
                          voice?2.35f:1.34f,t,.91f,clock,1);
        }
        break;
    }
    }
}

/* The same speaker owns the head on the ground, the carried prop,
 * and the body after insertion. Local coordinates match the neck pivot. */
static void act_ogi(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    StoryPose *ogi=&f->role[3], *kai=&f->role[2], *sar=&f->role[1];
    float clock=now*.001f;
    if (a->scene==ACT_TRANSFER) {
        /* Arca's replacement and Ogi's original chassis remain distinct. */
        if (strstr(line,"Remove my head")) action_cue(a,1,now);
        if (strstr(line,"Stand back a moment")) action_cue(a,2,now);
        if (strstr(line,"Nraaauugh")) action_cue(a,3,now);
        float t=(now-a->start)*.001f;
        *ogi=act_idle(1.02f,-.62f,-1.15f,clock);
        if (a->cue) f->shell=act_idle(1.02f,-.62f,-1.15f,0);
        if (a->cue<=1) f->spare=act_idle(2.32f,-1.32f,-1.15f,0);
        if (a->cue>=2) *ogi=act_idle(2.32f,-1.32f,-1.15f,clock);
        if (a->cue==1) {
            float u=landing_ease((t-.45f)/1.26f);
            f->role[0]=act_move(0,0,.54f,-.76f,1.32f,t,.47f,clock,0);
            if (t>.47f) act_pose(&f->role[0],MOTION_READY,.44f);
            *ogi=f->shell;
            ogi->y=1.59f+.43f*sinf(3.14159f*u);
            ogi->x+=1.30f*u;
            ogi->z-=.70f*u;
            ogi->detached=1;
        } else if (a->cue==2) {
            f->role[0]=act_move(.54f,-.76f,0,0,1.49f,t,.53f,clock,0);
        } else if (a->cue==3) {
            ogi->yaw+=.26f*sinf(26*t)*(1-landing_ease(t/1.35f));
        }
        return;
    }
    *kai=act_idle(1.02f,-.62f,-1.15f,clock);
    *ogi=act_idle(.64f,-.42f,-.93f,0);
    ogi->y=1.04f+.012f*sinf(4*clock);
    ogi->detached=1;
    if (a->scene==ACT_FIND) {
        if (strstr(line,"Down here!")) action_cue(a,1,now);
        if (strstr(line,"WhaAAUGH")) action_cue(a,2,now);
        if (strstr(line,"I'll lug you around")) action_cue(a,3,now);
        float t=(now-a->start)*.001f;
        float lift=a->cue==3?landing_ease((t-.48f)/.58f):0;
        ogi->y*=lift;
        ogi->x-=.12f*(1-lift);
        if (a->cue==2 && t<.85f) {
            float hop=SDL_min(1.f,t/.49f);
            *sar=act_idle(-1.1f,.88f,2.24f,clock);
            sar->y=.93f*hop*(1-hop);
            act_pose(sar,MOTION_RECOIL,t/.85f);
        }
        if (lift==1) act_pose(kai,MOTION_CARRY,1);
        if (a->cue==3 && t<1.06f) {
            act_pose(kai,MOTION_LIFT,landing_ease(t/.48f)-lift);
            kai->head=-.71f*kai->phase;
        }
    } else if (a->scene==ACT_CARRY || a->scene==ACT_OCTO) {
        act_pose(kai,MOTION_CARRY,1);
    } else if (a->scene==ACT_SOCKET) {
        if (a->cue<5) act_pose(kai,MOTION_CARRY,1);
        if (strstr(line,"Hey, is this--")) action_cue(a,1,now);
        if (strstr(line,"A-ha! A CAST body")) action_cue(a,2,now);
        if (strstr(line,"button on his back")) action_cue(a,3,now);
        if (strstr(line,"slide me into the neck")) action_cue(a,4,now);
        if (strstr(line,"GrraaAAAUGH")) action_cue(a,5,now);
        if (strstr(line,"Thanks kindly, pardner")) action_cue(a,6,now);
        float t=(now-a->start)*.001f;
        if (a->cue==1) {
            ogi->y+=.24f*fabsf(sinf(t*12))*(1-landing_ease(t/2));
            kai->yaw+=.34f*sinf(t*12)*(1-landing_ease(t/2));
        }
        if (a->cue>=2) {
            f->shell=act_idle(2.02f,-1.32f,-1.02f,0);
            float turn=a->cue==2?landing_ease(t/.58f):1;
            kai->yaw=act_angle(-1.15f,2.12f,turn);
            ogi->x=kai->x+.42f*sinf(kai->yaw);
            ogi->z=kai->z+.42f*cosf(kai->yaw);
        }
        if (a->cue==3 && t<1.2f) act_pose(kai,MOTION_LIFT,.41f*sinf(t*3.14159f/1.2f));
        if (a->cue==4) {
            float u=landing_ease(t/.83f);
            ogi->x+=(f->shell.x-ogi->x)*u;
            ogi->z+=(f->shell.z-ogi->z)*u;
            ogi->y+=(1.59f-ogi->y)*u+.41f*sinf(u*3.14159f);
            ogi->yaw=f->shell.yaw;
        }
        if (a->cue>=5) {
            act_pose(kai,MOTION_IDLE,clock*.48f);
            *ogi=f->shell;
            f->shell.set=0;
            float jump=landing_ease(t/.53f);
            if (a->cue==5) ogi->yaw+=.26f*sinf(28*t)*(1-landing_ease(t/1.45f));
            else {
                ogi->phase=clock*.52f;
                ogi->yaw+=.61f*jump;
                kai->x-=.33f*jump;
                kai->y=.68f*jump*(1-jump);
            }
        }
    }
}

/* Three matched pairs need separate sides, including before the first
 * line of each double. Keep the aisle clear for the rescue choice. */
static void act_panel(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    if (strstr(line,"Let's boogaloo")) action_cue(a,1,now);
    if (strstr(line,"out of your  hair")) action_cue(a,2,now);
    if (strstr(line,"What's that sound")) action_cue(a,3,now);
    if (strstr(line,"can't let them get")) action_cue(a,4,now);
    float clock=now*.001f,t=(now-a->start)*.001f;
    for (int i=0;i<3;i++) {
        float x=.85f+i*.83f,z=-.18f-i*.47f;
        f->role[1+i]=act_idle(-x,z,1.55f,clock);
        StoryPose *copy=&f->role[28+i];
        *copy=act_idle(x,z,-1.55f,clock);
        if (a->cue) {
            *copy=act_move(x,z,x+.13f*i,z-1.75f,-2.21f,a->cue==1?t-.16f*i:2,.94f,clock,i<2);
            if (a->cue==3 && t<.7f) {
                float hop=landing_ease(t/.48f);
                copy->y=.82f*hop*(1-hop);
                copy->yaw+=.74f*hop;
                if (!i) act_pose(copy,MOTION_RECOIL,t/.7f);
            }
        }
    }
    if (a->cue==2) act_pose(&f->role[28],MOTION_REACH,landing_ease(t/.63f));
    float rescue=a->answer==1?(now-a->accepted)*.001f:a->cue==4?t:-1;
    f->role[0]=act_idle(0,.24f,2.8f,clock);
    if (rescue>=0) {
        f->role[0]=act_move(0,.24f,.12f,-2.16f,3.f,rescue,.63f,clock,1);
        if (rescue>.63f) act_pose(&f->role[0],MOTION_READY,.4f);
    }
}

static void act_wounded(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    if (strstr(line,"expedition party!")) action_cue(a,1,now);
    if (strstr(line,"Nngh... Wh-Who")) action_cue(a,2,now);
    if (strstr(line,"we got here in time")) action_cue(a,3,now);
    if (strstr(line,"Lightning techniques?")) action_cue(a,4,now);
    if (strstr(line,"We'll be fine.")) action_cue(a,5,now);
    float t=(now-a->start)*.001f,clock=now*.001f;
    float up=a->cue==5?landing_ease(t/1.5f):0;
    StoryPose *survivor=&f->role[11],*kai=&f->role[2];
    *survivor=act_idle(2.17f,-1.67f,-1.06f,clock);
    survivor->mesh=2; /* the standing bystander lacks a recovery clip */
    if (up<1) {
        float stir=a->cue==2?landing_ease(t/.85f):a->cue>2;
        act_pose(survivor,MOTION_RISE,.23f*stir+.77f*up);
        survivor->head=-1.37f*(1-survivor->phase);
    }
    if (a->cue) {
        float approach=a->cue==1?t:2;
        *kai=act_move(1.02f,-.62f,1.32f,-1.26f,2.01f,approach,.51f,clock,0);
        float bend=.78f*landing_ease((approach-.52f)/.52f)*(1-up);
        if (bend>0) {
            act_pose(kai,MOTION_LIFT,bend);
            kai->head=-.78f*bend;
        }
        if (a->cue>=3) {
            f->role[1]=act_move(-1.1f,.88f,-.9f,-.45f,1.94f,a->cue==3?t:2,.74f,clock,0);
            if (a->cue==4) kai->yaw=act_angle(kai->yaw,-1.36f,landing_ease(t/.53f));
        }
    }
}

static void act_switch(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    float clock=now*.001f,entry=(now-a->entered)*.001f;
    StoryPose *kai=&f->role[2];
    if (!a->cue) {
        *kai=act_move(1.02f,-.62f,3.13f,-2.89f,2.85f,entry-.43f,1.26f,clock,1);
        return;
    }
    if (a->answer && *line && !strstr(line,"you understand me")) action_cue(a,2,now);
    float t=(now-a->start)*.001f;
    *kai=act_move(3.13f,-2.89f,2.16f,-1.72f,-1.06f,a->cue==1?t:2,.69f,clock,1);
    if (a->answer==1)
        f->role[0]=act_move(0,0,.71f,-.48f,2.23f,(now-a->accepted)*.001f,.47f,clock,1);
    if (a->cue==2) f->warp=SDL_clamp((t-.46f)/1.15f,0.f,1.f);
}

static void act_escape(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    if (strstr(line,"Men! Take aim!")) action_cue(a,1,now);
    if (strstr(line,"Then here we go.")) action_cue(a,2,now);
    if (strstr(line,"Now, hurry!")) action_cue(a,4,now);
    if (!a->cue) return;
    float t=(now-a->start)*.001f,clock=now*.001f;
    StoryPose *reve=&f->role[6];
    *reve=act_idle(-2.60f,-1.05f,1.22f,clock);
    f->role[0]=act_idle(0,0,-1.52f,clock);
    act_pose(&f->role[0],MOTION_READY,.38f);
    f->role[1]=act_idle(-1.10f,.88f,3.84f,clock);
    f->role[3]=act_idle(1.02f,-.62f,-1.15f,clock);
    if (a->cue<3) return;
    f->smoke=1+(now-a->entered)*.001f;
    float scatter=a->cue==3?landing_ease(t/.57f):1;
    f->role[1].x-=.41f*scatter;
    f->role[3].z-=1.09f*scatter;
    if (a->cue==4) {
        *reve=act_idle(-2.6f,-1.05f,1.22f+.37f*sinf(t*4),clock);
        f->role[0]=act_move(0,0,6,-1.42f,1.81f,t,1.36f,clock,1);
        f->role[1]=act_move(-1.51f,.88f,6,.52f,1.64f,t-.25f,1.35f,clock,1);
        f->role[3]=act_move(1.02f,-1.71f,7,-2.78f,1.8f,t,1.28f,clock,0);
        f->role[1].hidden=t>1.6f;
        f->role[3].hidden=t>1.28f;
    }
}

#include "psz_story_finale.h"

static void act_ride(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    if (strstr(line,"my knees feel like jelly")) action_cue(a,1,now);
    if (strstr(line,"How humiliating")) action_cue(a,2,now);
    if (strstr(line,"you'll piggyback me")) action_cue(a,3,now);
    float clock=now*.001f,t=(now-a->start)*.001f;
    StoryPose *girl=&f->role[21], *hunter=&f->role[0];
    *girl=act_idle(-1.10f,.88f,2.24f,clock);
    float stand=a->cue==1?landing_ease(t/.79f)-landing_ease((t-.87f)/.56f):0;
    act_pose(girl,MOTION_RIDE,1-stand);
    girl->head=-.49f*(1-stand);
    if (a->cue>=2) {
        *hunter=act_move(0,0,-.73f,.82f,1.56f,a->cue==2?t:2,.82f,clock,0);
        if (a->cue==2 && t>.82f) act_pose(hunter,MOTION_AID,.74f*landing_ease((t-.82f)/.57f));
        else {
            float up=landing_ease(t/.83f);
            if (up<1) act_pose(hunter,MOTION_AID,.74f*(1-up));
            girl->yaw=1.56f;
            girl->y=.78f*up;
        }
    }
}

/* The trap comes after a separate exchange of nods. The children
 * follow the existing leave/return paths, then Kai checks both sides. */
static void act_followup(PszOffice *o,FieldPoses *f,int speaker,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    float clock=now*.001f;
    StoryPose *kai=&f->role[2];
    if (a->scene==ACT_APOLOGY) {
        if (strstr(line,"one flying kick")) action_cue(a,1,now);
        if (strstr(line,"I'm sorry about that")) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        if (a->cue==1) {
            *kai=act_idle(1.02f,-.62f,-1.15f,clock);
            float wince=landing_ease(t/.44f)-landing_ease((t-1.12f)/.7f);
            act_pose(kai,MOTION_LIFT,.30f*wince);
            kai->head=-.21f*wince;
        }
        if (a->cue==2) {
            float bow=landing_ease(t/.47f)-landing_ease((t-1.22f)/.54f);
            f->role[1]=act_idle(-1.1f,.88f,2.24f,clock);
            act_pose(&f->role[1],MOTION_LEAN,.86f*bow);
            f->role[1].head=-.3f*bow;
        }
        return;
    }
    *kai=act_idle(-1.10f,.88f,2.24f,clock);
    if (a->scene==ACT_HIDE) {
        if (o->gesture==REPLY_NOD) {
            float age=(now-o->gesture_start)*.001f;
            if (age>.14f && age<.71f)
                act_pose(kai,MOTION_LIFT,.13f*sinf((age-.14f)*3.14159f/.57f));
        }
        if (a->answer) {
            float t=(now-a->accepted)*.001f;
            kai->yaw+=.81f*landing_ease(t/.39f);
            if (a->answer==1) f->role[0]=act_move(0,0,.28f,-2.18f,3.02f,t,.73f,clock,1);
        }
    } else {
        if (strstr(line,"where'd they go")) action_cue(a,1,now);
        if (speaker==16 && *line) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        if (a->cue==1) kai->yaw+=1.44f*(landing_ease(t/.36f)-landing_ease((t-1.1f)/.52f));
        if (a->cue==2) {
            kai->yaw-=.76f*landing_ease(t/.43f);
            f->role[16]=act_move(5.5f,-.97f,1.35f,-.51f,-1.28f,t,.96f,clock,1);
            f->role[17]=act_move(-5.2f,-1.52f,-2.55f,-.77f,1.17f,t-.32f,.92f,clock,0);
        }
    }
}

#include "psz_story_arena.h"
#include "psz_story_approach.h"

static void act_field(PszOffice *o,FieldPoses *f,
                      int speaker,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    if (!a->scene) return;
    if (!line) line="";
    float entry=(now-a->entered)*.001f,clock=now*.001f;
    StoryPose *sar=&f->role[1];
    switch (a->scene) {
    case ACT_BOARD:
        if (a->answer==3 && strstr(line,"GAH!")) action_cue(a,1,now);
        if (a->cue) {
            float t=(now-a->start)*.001f;
            *sar=act_idle(-1.10f,.88f,2.24f,clock);
            act_stumble(sar,t);
        }
        break;
    case ACT_DRAGON: case ACT_SCOUT: case ACT_RESCUE: case ACT_STRIKE: case ACT_WARNING:
        act_arena(a,f,line,now);
        break;
    case ACT_CRASH: {
        float u=landing_ease((entry-.67f)/1.52f);
        StoryPose *h=&f->role[0];
        *h=act_idle(0,0,-1.13f+.19f*sinf((entry-2.2f)*4)*(1-landing_ease((entry-2.2f)/2))*u,clock);
        if (u<1) act_pose(h,MOTION_RISE,u);
        f->mag_y=-.86f*(1-u);
        break;
    }
    case ACT_MEMORIAL:
        if (strstr(line,"person it was attacking")) action_cue(a,1,now);
        if (strstr(line,"Hello? Hello?!")) action_cue(a,2,now);
        if (a->cue>=2) {
            if (!strcmp(line,"...")) action_cue(a,3,now);
            if (!strcmp(line,"......")) action_cue(a,4,now);
            if (!strcmp(line,".........")) action_cue(a,5,now);
        }
        if (a->cue<2 || now-a->start<=now-a->entered) {
            StoryPose *fallen=&f->role[11];
            *fallen=act_idle(-1.94f,-1.49f,-.42f,clock);
            fallen->mesh=2;
            act_pose(fallen,MOTION_FALL,1);
        } else f->role[11].hidden=1;
        if (a->cue && now-a->start<=now-a->entered) {
            float t=(now-a->start)*.001f;
            *sar=act_move(-1.10f,.88f,-1.11f,-.87f,-2.48f,a->cue==1?t-.41f:2,.79f,clock,1);
            if (a->cue>=2) {
                float u=landing_ease(t/.52f);
                float amount=a->cue==2?.40f*u:.40f+.20f*(a->cue-3+u);
                act_pose(sar,MOTION_MOURN,amount);
                sar->head=-.46f*SDL_min(1.f,amount*2.5f)-.18f*amount;
            }
        }
        break;
    case ACT_HIDE: case ACT_REGROUP: case ACT_APOLOGY:
        act_followup(o,f,speaker,line,now);
        break;
    case ACT_BASE: act_base(o,f,speaker,line,now); break;
    case ACT_ERASER:
        if (o->field_bg==49) act_eraser(a,f,line,now);
        if (o->field_bg==43 && o->script[4]=='h') act_link(a,f,speaker,line,now);
        break;
    case ACT_STAY: case ACT_COLLAPSE:
        if (o->field_bg==50) act_finale(a,f,line,now);
        break;
    case ACT_RIDE: act_ride(a,f,line,now); break;
    case ACT_WOUNDED: act_wounded(a,f,line,now); break;
    case ACT_SWITCH: act_switch(a,f,line,now); break;
    case ACT_ESCAPE:
        if (o->field_bg==51) act_escape(a,f,line,now);
        break;
    case ACT_FIND: case ACT_CARRY: case ACT_OCTO: case ACT_SOCKET: case ACT_TRANSFER:
        act_ogi(a,f,line,now);
        if (a->scene==ACT_CARRY && a->answer) {
            float t=(now-a->accepted)*.001f;
            f->role[0]=act_idle(0,0,act_angle(-.9f,-3.1f,landing_ease(t/.39f)),clock);
            if (a->answer==2) f->role[0].z=.53f*landing_ease(t/.46f);
            else act_pose(&f->role[0],MOTION_READY,.46f);
        }
        break;
    case ACT_PANEL:
        act_panel(a,f,line,now);
        break;
    case ACT_COPY_OGI: case ACT_COPY_KAI:
        act_impostors(a,f,speaker,line,now);
        break;
    case ACT_DECOY: case ACT_CHASE: case ACT_MACHINE: case ACT_BOUQUET: case ACT_RUINS:
    case ACT_MAG_ALERT: case ACT_TREMOR: case ACT_COMMAND: case ACT_SHADOW:
    case ACT_AMBUSH: case ACT_DRAGON_RETURN:
        break;
    default:
        act_side(a,f,line,now);
        break;
    }
    if (o->boss_room && o->field_bg==o->boss_room) {
        if (o->scene.hildegao) act_approach(o,f,line,now);
        if (o->boss_room==13 && o->scene.dragon) act_dragon_pass(o,f,line,now);
        if (o->boss_room==19 && o->scene.tentacle) act_wetlands(o,f,line,now);
    }
}

static SDL_Point act_guest(OfficeScene *s,SDL_Rect vp,int id,const StoryPose *p) {
    CityActor a=city_actor(id);
    if (p->mesh) a.mesh=p->mesh;
    if (p->detached) {
        office_draw_mesh(s,OGI_HEAD,p->x,p->y,p->z,p->yaw,0,0);
        return story_head(s,vp,p->x,p->y+.36f,p->z);
    }
    office_shadow(s,p->x,0,p->z);
    office_draw_mesh(s,a.mesh,p->x,p->y,p->z,p->yaw,p->motion,p->phase);
    SDL_Point tip=story_head(s,vp,p->x,p->y+a.height+p->head,p->z);
    tip.x=SDL_clamp(tip.x,vp.x+4,vp.x+vp.w-4);
    return tip;
}

/* A sloping switch plate sits just beyond the double's outstretched hand.
 * Draw it into the field depth buffer so the rescuers pass in front of it. */
static void act_console(OfficeScene *s,int cue,float t) {
    OfficeMesh m={.w=1,.h=1};
    int alarm=cue>=3 || (cue==2 && t>.57f);
    const uint32_t light=alarm?0xff502c:0x68eed8;
    for (int row=0;row<5;row++) {
        static const float y[]={0,.13f,1.03f,1.13f,1.4f,1.47f};
        static const float w[]={.33f,.23f,.19f,.36f,.36f,.31f};
        static const float z[]={-2.52f,-2.62f,-2.62f,-2.43f,-2.56f,-2.66f};
        const uint32_t tint[]={0x79849b,0x364560,0x626d87,0x1a2844,0x95a4b4};
        OfficeVertex p[4];
        for (int k=0;k<4;k++) {
            int r=row+(k>>1);
            p[k]=desk_point(s,.42f+(k&1?w[r]:-w[r]),y[r],z[r],tint[row]);
        }
        office_triangle(s,&m,p[0],p[1],p[2]);
        office_triangle(s,&m,p[2],p[1],p[3]);
    }
    for (int i=0;i<3;i++) {
        OfficeVertex p[4];
        for (int k=0;k<4;k++) {
            float h=(k>>1)*.125f;
            p[k]=desk_point(s,.14f+.2f*i+.15f*(k&1),1.20f+h,-2.45f-.48f*h,
                            i==1?light:0x478aaf);
        }
        office_triangle(s,&m,p[0],p[1],p[2]);
        office_triangle(s,&m,p[2],p[1],p[3]);
    }
    if (alarm) landing_particle(s,.42f,1.27f,-2.44f,.13f+.05f*sinf(18*t),light,.94f,PARTICLE_SPARK);
}

static void act_effects(PszOffice *o,const FieldPoses *f,uint32_t now) {
    if (f->terminal) act_console(&o->scene,0,0);
    if (o->action.scene==ACT_STRIKE) act_thunder(&o->scene,&o->action,now);
    if (o->action.scene==ACT_PANEL)
        act_console(&o->scene,o->action.cue,(now-o->action.start)*.001f);
    if (f->warp>0 && f->warp<1) {
        float u=f->warp;
        for (int i=0;i<96;i++) {
            float phi=i*2.4f+u*3;
            landing_particle(&o->scene,-.91f+1.99f*cosf(phi),u*(2.14f+.3f*(i%5)),
                1.46f*sinf(phi),.13f+.16f*u,0x75e9ff,sinf(3.14159f*u),PARTICLE_SPARK);
        }
    }
    if (f->smoke>0) {
        float t=f->smoke-1;
        for (int i=0;i<29;i++) {
            float x=-3.5f+(i%10)*.72f+.26f*sinf(t*1.46f+i);
            float rise=.52f+.32f*cosf(2.32f*t+i);
            landing_particle(&o->scene,x,rise,-1.42f+.94f*(i/10),.42f+.09f*(i%4),
                0xdce3f4,.63f-.42f*landing_ease(t/4),PARTICLE_SMOKE);
        }
    }
    if (f->dust>0 && f->dust<2.6f) {
        for (int i=0;i<9;i++) {
            float stamp=.21f+.15f*i,age=(f->dust-stamp)/.82f,d=landing_dash(stamp);
            landing_dust(&o->scene,f->dust_x+d-.38f*age,f->dust_z-.67f*d,age,.21f+.05f*(i%3));
        }
    }
}
#endif
