/* Chapter seven. The visitor to the base and the companion who stops
 * in the Shrine depend on the route. All movement stays in the room. */
#ifndef PSZ_STORY_FINALE_H
#define PSZ_STORY_FINALE_H
static void act_base(PszOffice *o,FieldPoses *f,int speaker,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    int guest=o->script[4]=='h'?6:2;
    if (speaker==26 && *line) action_cue(a,1,now);
    if (strstr(line,"That voice!") || strstr(line,"Reve?!") || story_actor(speaker)==guest)
        action_cue(a,2,now);
    if (!a->cue) return;
    float t=(now-a->start)*.001f,clock=now*.001f;
    float turn=a->cue==1?landing_ease(t/.42f):1;
    f->role[0]=act_idle(0,0,act_angle(-.9f,2.14f,turn),clock);
    f->role[3]=act_idle(1.02f,-.62f,act_angle(-1.15f,1.93f,turn),clock);
    f->role[10]=act_idle(-2.6f,-1.05f,1.22f+.45f*turn,clock);
    if (a->cue==2) {
        f->role[guest]=act_move(5.4f,-1.41f,2.54f,-.65f,-1.12f,t,.97f,clock,0);
        f->role[1]=act_move(-1.1f,.88f,guest==2?-.44f:-1.01f,1.06f,2.1f,t-.64f,.49f,clock,0);
    }
}

/* The Human route first sees Kai again on the Arca link. Keep
 * the two ends of the call on opposite sides of the frame. */
static void act_link(StoryAction *a,FieldPoses *f,int speaker,const char *line,uint32_t now) {
    if (speaker==2 && *line) action_cue(a,3,now);
    float clock=now*.001f,t=(now-a->start)*.001f;
    float turn=a->cue==3?landing_ease(t/.47f):0;
    f->role[0]=act_idle(-.36f,.69f,2.08f,clock);
    f->role[1]=act_idle(-1.09f-.15f*turn,-.21f,1.58f-.42f*turn,clock);
    f->role[3]=act_idle(-2.93f,-1.12f,1.46f,clock);
    f->role[6]=act_idle(-1.93f,-.67f,1.44f,clock);
    f->role[7]=act_idle(1.28f,-1.52f,-1.09f,clock);
    f->role[10]=act_idle(2.38f,-1.11f,-1.03f,clock);
    if (a->cue==3) {
        f->role[2]=act_move(4.55f,.68f,.91f,.64f,-1.97f,t,.85f,clock,0);
        float hop=landing_ease((t-.24f)/.46f);
        f->role[1].y=.66f*hop*(1-hop);
    }
}

static void act_eraser(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    if (strstr(line,"Aaaugh!")) action_cue(a,1,now);
    if (!a->cue) return;
    float clock=now*.001f,t=(now-a->start)*.001f;
    float rise=a->answer?landing_ease((now-a->accepted)/(a->answer==1?675.f:1120.f)):0;
    float hit=landing_ease(t/.76f);
    StoryPose *hunter=&f->role[0],*sar=&f->role[1];
    *hunter=act_idle(0,0,-1.17f,clock);
    if (rise<1) act_pose(hunter,rise>0?MOTION_RISE:MOTION_FALL,rise>0?rise:hit);
    else if (a->answer==1) act_pose(hunter,MOTION_READY,.41f);
    *sar=act_idle(-1.1f,.88f,2.24f,clock);
    act_kneel(sar,hit*(1-rise));
    f->mag_y=-.81f*hit*(1-rise);
}

static void act_finale(StoryAction *a,FieldPoses *f,const char *line,uint32_t now) {
    int kai=a->scene==ACT_COLLAPSE;
    if (strstr(line,kai?"end of the line":"Leave me here")) action_cue(a,1,now);
    if (strstr(line,kai?"carry Kai":"help me convince")) action_cue(a,2,now);
    if (kai && strstr(line,"let's go!")) action_cue(a,3,now);
    float clock=now*.001f,t=(now-a->start)*.001f,age=(now-a->accepted)*.001f;
    StoryPose *guest=&f->role[kai?2:6],*hunter=&f->role[0];
    *guest=act_idle(1.46f,-.62f,-1.21f,clock);
    f->role[3]=act_idle(2.76f,-1.47f,-1.31f,clock);
    *hunter=act_idle(0,0,1.98f,clock);
    if (!a->cue) return;
    int answer=a->answer;
    float assist=a->cue==3?1:a->cue==2?landing_ease((t-.45f)/1.04f):0;
    if (kai) {
        float down=a->cue==1?landing_ease(t/1.07f):1;
        float up=answer==2?landing_ease(age/1.12f):assist;
        if (up<1) act_pose(guest,up>0?MOTION_RISE:MOTION_FALL,up>0?up:down);
        guest->head=-1.4f*down*(1-up);
        if (answer==1 && age<1.05f) {
            float flinch=landing_ease((age-.39f)/.2f)-landing_ease((age-.65f)/.4f);
            guest->x+=.19f*flinch;
            guest->yaw+=.21f*flinch;
        }
        if (a->cue>=2) {
            float join=a->cue==2?t:2;
            f->role[3]=act_move(2.76f,-1.47f,2.05f,-.63f,.05f,join,1.08f,clock,0);
            f->role[1]=act_move(-1.1f,.88f,.91f,-.52f,.06f,join,1.14f,clock,1);
            guest->yaw=act_angle(-1.21f,.1f,assist);
            if (up==1) {
                act_pose(guest,MOTION_SUPPORT,assist);
                guest->head=-.28f*assist;
            }
            if (a->cue==3) {
                float u=landing_ease(t/2.35f);
                for (int i=1;i<=3;i++) {
                    StoryPose *p=&f->role[i];
                    p->x-=.55f*u;
                    p->z+=1.14f*u;
                    p->yaw=-.45f;
                    if (i!=2 && u<1) act_pose(p,MOTION_ACTION,1.3f*u);
                }
                guest->y=.035f*fabsf(sinf(8.17f*u));
            }
        }
    } else {
        guest->yaw=act_angle(-1.21f,3.03f,a->cue==1?landing_ease(t/.5f):1);
        if (answer==2) {
            float down=landing_ease((age-.47f)/.64f);
            float up=landing_ease((age-1.49f)/1.16f);
            guest->yaw=-1.24f;
            if (up<1) act_pose(guest,up>0?MOTION_RISE:MOTION_FALL,up>0?up:down);
            guest->head=-1.37f*down*(1-up);
        } else if (answer) {
            guest->yaw=act_angle(3.03f,-1.2f,landing_ease(age/.37f));
            if (answer==1) {
                float recoil=landing_ease((age-.45f)/.24f)-landing_ease((age-.69f)/.54f);
                guest->x+=.42f*recoil;
                guest->yaw+=.83f*recoil;
            }
        }
    }
    if (answer==1 || answer==2) {
        float approach=landing_ease(age/.43f)-landing_ease((age-1.38f)/.74f);
        *hunter=act_idle(.73f*approach,-.38f*approach,1.94f,clock);
        if (answer==1 && age<1.01f) {
            act_pose(hunter,MOTION_PUNCH,SDL_clamp((age-.16f)/.85f,0.f,1.f));
            if (kai) hunter->y=-.19f*sinf(age*3.1f);
        }
        if (answer==2 && age<1.17f)
            act_pose(hunter,MOTION_AID,(kai?.90f:.54f)*sinf(age*3.14159f/1.17f));
    }
    if (answer==3 && age<1.12f) act_pose(hunter,MOTION_CALL,landing_ease(age/.32f)-landing_ease((age-.71f)/.41f));
}
#endif
