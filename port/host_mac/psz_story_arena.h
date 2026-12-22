/* Short threats inside the conversation. Never start the battle controller
 * here. ov004 still owns the full boss entrance after the last page. */
#ifndef PSZ_STORY_ARENA_H
#define PSZ_STORY_ARENA_H

static void act_dragon_pass(PszOffice *o,FieldPoses *f,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    float clock=now*.001f, t=(now-a->entered)*.001f;
    StoryPose *sar=&f->role[1];
    float lane=-1.27f;
    switch (a->scene) {
    case ACT_DRAGON:
        /* Continue the illustrated chase as the player makes the choice.
         * Sarisa clears the strike zone whether the hunter helps or waits. */
        if (t<1.43f && !a->cue) {
            *sar=act_move(-1.68f,-3.28f,-1.1f,.88f,2.91f,t,1.43f,clock,1);
            float hop=SDL_clamp((t-.72f)/.46f,0.f,1.f);
            sar->y=1.09f*hop*(1-hop);
        }
        break;
    case ACT_DRAGON_RETURN:
        /* The first visit to b13 is the standoff with Reve. Wait for the
         * second one and Kai's warning after the illustration. */
        if (strstr(line,"Here comes trouble!")) action_cue(a,2,now);
        if (a->cue<2) return;
        t=(now-a->start)*.001f;
        lane=1.4f;
        *sar=act_idle(-1.1f,.88f,2.24f+.56f*landing_ease(t/.53f),clock);
        if (t>.6f && t<1.45f) act_pose(sar,MOTION_RECOIL,(t-.6f)/.85f);
        break;
    case ACT_BAIT:
        if (a->cue!=2) return;
        t=(now-a->start)*.001f;
        lane=-.84f;
        break;
    case ACT_CARRY:
        if (!a->answer) return;
        t=(now-a->accepted)*.001f;
        lane=.07f;
        break;
    default: return;
    }
    if (t>=2.6f) return;
    /* Dive, then peel away to the left. */
    float dive=SDL_min(t/1.21f,1.f), exit=landing_ease((t-1.04f)/1.56f);
    float x=lane+1.35f*(dive-1)-6.5f*exit;
    float y=.19f+5.75f*(1-dive)*(1-dive)+11.f*exit;
    float z=-17.f+11.7f*dive+2.6f*exit;
    f->threat=(StoryPose){.set=1,.mesh=o->scene.dragon,.x=x,.y=y,.z=z,
                          .yaw=.08f-.93f*exit,.phase=SDL_min(1.f,t/2.36f)};
    if (t>.89f && t<2.15f) {
        f->dust=t-.89f;
        f->dust_x=lane;
        f->dust_z=-1.72f;
    }
}

enum { OCTO_RIPPLE=1, OCTO_STARTLE, OCTO_SNARE, OCTO_RELEASE, OCTO_CLEAR };

static void act_wetlands(PszOffice *o,FieldPoses *f,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    StoryPose *sar=&f->role[1], *hero=&f->role[0];
    float clock=now*.001f, reach=0, x=0, z=0;
    float age=(now-a->entered)*.001f;
    if (a->scene==ACT_SCOUT || a->scene==ACT_RESCUE) {
        /* In the Newman opening the hunter is alone when the octopus
         * appears. In the CAST rescue a different traveller calls out. */
        if (a->scene==ACT_SCOUT && a->cue!=3) return;
        reach=.73f*(landing_ease(age/.58f)-landing_ease((age-.7f)/.61f));
        x=.53f;
        z=-1.07f;
    } else if (a->scene==ACT_COURAGE) {
        if (strstr(line,"Quit pointing")) action_cue(a,1,now);
        if (!a->cue) return;
        float t=(now-a->start)*.001f;
        reach=.74f*(landing_ease(t/.6f)-landing_ease((t-1.35f)/.73f));
        sar->z-=.16f*reach;
        if (t>.29f && t<1.14f) act_pose(sar,MOTION_RECOIL,(t-.29f)/.85f);
    } else if (a->scene==ACT_OCTO || a->scene==ACT_AMBUSH) {
        int side=a->scene==ACT_AMBUSH;
        int dodge=side && a->answer==1;
        int kai=!side && a->answer==1;
        if (strstr(line,"thing floating") || strstr(line,"lurking underwater"))
            action_cue(a,OCTO_RIPPLE,now);
        if (strstr(line,"Watch where you put") || strstr(line,"Yikes!"))
            action_cue(a,OCTO_STARTLE,now);
        if (strstr(line,"T-Tentacles?!") || strstr(line,"Tentacles on my leg"))
            action_cue(a,OCTO_SNARE,now);
        /* The first Human response only tilts the hunter's head. The
         * second calls for immediate help or waits for Kai to intervene. */
        if ((!side && a->answer==2) || (kai && strstr(line,"Quit messing around")) ||
            (side && !dodge && strstr(line,"help me!")) ||
            strstr(line,"Th-Thank you") || strstr(line,"That was horrid"))
            action_cue(a,OCTO_RELEASE,now);
        if (strstr(line,"let's put it down") || strstr(line,"Now let's get to work") ||
            strstr(line,"if you didn't warn me"))
            action_cue(a,OCTO_CLEAR,now);
        if (!a->cue || a->cue==OCTO_CLEAR) return;
        float t=(now-a->start)*.001f;
        *sar=act_idle(-1.1f,.88f,2.24f,clock);
        if (a->cue==OCTO_RIPPLE) {
            reach=.33f*landing_ease(t/.85f);
            sar->yaw+=.76f*landing_ease(t/.62f)+.25f*sinf(3*t)*landing_ease(t);
            if (dodge && now-a->accepted<820) {
                *hero=act_idle(0,0,-.91f,clock);
                act_pose(hero,MOTION_CALL,sinf((now-a->accepted)*.00383f));
            }
        } else if (dodge) {
            /* The warning branch is a clean miss. */
            float u=landing_ease(t/.59f)-landing_ease((t-1.35f)/.64f);
            reach=(.33f+.67f*landing_ease(t/.75f))*(1-landing_ease((t-.78f)/.53f));
            sar->x+=.51f*u;
            sar->z-=.71f*u;
            sar->y=.39f*sinf(SDL_min(1.f,t/.58f)*3.14159f);
            if (t<.92f) act_pose(sar,MOTION_RECOIL,t/.92f);
            sar->yaw+=1.56f*u;
        } else {
            int release=a->cue==OCTO_RELEASE;
            /* In the story the hunter gets blamed before either character
             * identifies the attacker. Save the full reach for the reveal. */
            float hit=1;
            if (a->cue==OCTO_STARTLE) hit=(side?1.f:.22f)*landing_ease(t/.57f);
            if (a->cue==OCTO_SNARE && !side) hit=.22f+.78f*landing_ease(t/.53f);
            float free_arm=release?landing_ease((t-.49f)/.52f):0;
            reach=(.33f+.67f*hit)*(1-free_arm);
            sar->yaw+=.75f*(1-hit);
            if (a->cue==OCTO_STARTLE && t>.24f && t<1.04f)
                act_pose(sar,MOTION_RECOIL,(t-.24f)/.8f);
            else if (a->cue>=OCTO_SNARE) {
                float balance=(release?1:landing_ease(t/.34f))*(1-free_arm);
                act_pose(sar,MOTION_BALANCE,balance*(.72f+.14f*sinf(7*clock)));
                sar->yaw+=.29f*balance*sinf(6*clock);
            }
            if (release) {
                float step=landing_ease(t/.49f)-landing_ease((t-1.19f)/.87f);
                if (kai) {
                    /* Move Ogi with Kai. He is still carrying the head. */
                    float sidestep=landing_ease(t/.31f)-landing_ease((t-1.52f)/.65f);
                    for (int i=2;i<=3;i++) {
                        f->role[i].x-=1.37f*step;
                        f->role[i].z+=.61f*step;
                    }
                    *hero=act_idle(.83f*sidestep,.89f*sidestep,-.9f,clock);
                    if (sidestep>0 && sidestep<1) act_pose(hero,MOTION_ACTION,sidestep);
                } else {
                    *hero=act_idle(-.53f*step,.22f*step,-.9f,clock);
                    if (t<1.18f) act_pose(hero,MOTION_AID,.9f*sinf(t*3.14159f/1.18f));
                }
                float hop=landing_ease((t-.50f)/.58f);
                sar->y=1.1f*hop*(1-hop);
                if (t>1.02f) act_pose(sar,MOTION_LEAN,.67f*sinf(3.14159f*landing_ease((t-1.02f)/1.25f)));
            }
        }
    }
    if (reach<=0) return;
    f->threat=(StoryPose){.set=1,.mesh=o->scene.tentacle,.x=x+.052f*sinf(5*clock),
                          .z=z,.yaw=.027f*sinf(6*clock),.phase=reach};
    f->splash=1-fabsf(2*reach-1);
}

static void draw_encounter(OfficeScene *s,const FieldPoses *f,uint32_t now) {
    const StoryPose *m=&f->threat;
    /* The renderer loops idle tracks. Map the full extension to sample
     * 31, so holding a page never wraps back to the submerged pose. */
    office_draw_mesh(s,m->mesh,m->x,m->y,m->z,m->yaw,MOTION_IDLE,m->phase*(31.f/32.f));
    if (m->mesh==s->tentacle && f->splash>0) {
        for (int i=0;i<15;i++) {
            float u=fmodf(now*.00175f+i*.37f,1.f), r=.18f+.43f*u;
            landing_particle(s,m->x-2.61f+r*cosf(i*2.4f),.04f+u*(1-u)*(1.31f+.45f*(i%4)),
                m->z-1.47f+r*sinf(i*2.4f),.044f+.038f*(1-u),0x86deef,f->splash*(1-u),PARTICLE_SNOW);
        }
    }
}
#endif
