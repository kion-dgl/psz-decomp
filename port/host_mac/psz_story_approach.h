/* Field staging for pack 13. These poses have no combat state. The
 * script still owns the camera cut, the replies and the encounter. */
#ifndef PSZ_STORY_APPROACH_H
#define PSZ_STORY_APPROACH_H

static void rioh_pack(PszOffice *o,FieldPoses *f,float age,int count) {
    for (int i=0;i<count;i++) {
        float t=age-.39f*i;
        if (t<0) continue;
        float lane=count==1?2.74f:i==0?-.54f:i==1?-5.05f:4.32f;
        float u=landing_ease(t/2.9f);
        float z=-7.73f-(i==1?2.8f:i==2?1.43f:0);
        StoryPose *beast=&f->pack[i];
        *beast=act_idle(lane*(1.49f-.49f*u),z-9.5f*(1-u),-.079f*lane,t);
        beast->mesh=o->scene.hildegao+(t<2.9f);
        beast->phase=t<2.9f?3.7f*u:t*.91f+i*.3f;
    }
}

static void act_rioh(PszOffice *o,FieldPoses *f,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    float clock=now*.001f, age=(now-a->entered)*.001f, reply=(now-a->accepted)*.001f;
    StoryPose *sar=&f->role[1], *kai=&f->role[2], *ogi=&f->role[3], *hero=&f->role[0];
    if (a->scene==ACT_DECOY) {
        /* Match the position used by the memorial after this fight. */
        StoryPose *down=&f->role[11], *beast=&f->pack[0];
        *down=act_idle(-1.94f,-1.49f,-.42f,clock);
        down->mesh=2;
        act_pose(down,MOTION_FALL,1);
        *beast=act_idle(-3.68f,-5.16f,.52f,clock);
        beast->mesh=o->scene.hildegao;
        if (strstr(line,"Grraaaa")) action_cue(a,1,now);
        float roar=(now-a->start)*.001f;
        float flinch=a->cue?landing_ease(roar/.25f)-landing_ease((roar-.50f)/.60f):0;
        if (a->cue && roar<1.67f) {
            beast->mesh+=2;
            beast->phase=roar/1.67f*(31.f/32.f);
        }
        int bait=a->answer==2;
        float u=a->answer?landing_ease(reply/.56f)-landing_ease((reply-1.52f)/.85f):0;
        *hero=act_idle(-.41f*u*!bait,-.97f*u*!bait,-2.71f,clock);
        *sar=act_idle(-.69f-.30f*u*bait,.48f-.95f*u*bait+.16f*flinch,2.98f,clock);
        if (a->answer && reply<2.4f) {
            StoryPose *lead=bait?sar:hero;
            act_pose(lead,MOTION_ACTION,u*.76f);
            sar->yaw=act_angle(2.98f,1.78f,landing_ease((reply-.45f)/.45f)-landing_ease((reply-2.1f)/.5f));
        }
        if (flinch>0) act_pose(sar,MOTION_RECOIL,SDL_min(1.f,roar));
        if (a->cue || (a->answer && reply>=2.4f)) act_pose(hero,MOTION_READY,.39f);
    } else if (a->scene==ACT_CHASE) {
        StoryPose *girl=&f->role[21];
        rioh_pack(o,f,age-.48f,1);
        *girl=act_move(-4.4f,-4.7f,-1.34f,.97f,2.07f,age-.10f,1.88f,clock,1);
        float look=landing_ease((age-1.9f)/.37f)-landing_ease((age-2.99f)/.48f);
        girl->yaw+=1.02f*look;
        if (age>3.55f && !a->answer) act_pose(girl,MOTION_CALL,.74f+.08f*sinf(6*clock));
        if (a->answer==1) {
            *hero=act_move(0,0,-.67f,-1.13f,3.02f,reply,.53f,clock,1);
            if (reply>.53f) act_pose(hero,MOTION_READY,.46f);
        } else if (a->answer==2) {
            *girl=act_move(-1.34f,.97f,-.73f,.39f,2.05f,reply,.57f,clock,1);
            if (reply>.57f) {
                float bounce=SDL_min(1.f,(reply-.57f)/.50f);
                girl->y=.69f*bounce*(1-bounce);
                act_pose(girl,MOTION_CALL,.86f+.09f*sinf(8*clock));
            }
            *hero=act_idle(0,0,-1.01f,clock);
        }
    } else if (a->scene==ACT_MACHINE) {
        if (strstr(line,"Is that it?")) action_cue(a,1,now);
        if (strstr(line,"Blast it.")) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        float turn=a->cue==2?landing_ease(t/.47f):0;
        *ogi=act_idle(-1.1f,.88f,2.22f+.84f*turn,clock);
        if (a->cue==1) act_pose(ogi,MOTION_SIGNAL,landing_ease(t/.51f));
        if (a->cue==2) {
            rioh_pack(o,f,t,3);
            *hero=act_idle(0,0,act_angle(-.9f,-2.96f,turn),clock);
            act_pose(hero,MOTION_READY,.43f*turn);
        }
    } else if (a->scene==ACT_CARRY) {
        rioh_pack(o,f,age,3);
        /* Rotate the carried head about Kai, not the stage origin. */
        float turn=landing_ease((age-1.4f)/.74f);
        float angle=-1.49f*turn, dx=ogi->x-kai->x, dz=ogi->z-kai->z;
        kai->yaw+=angle;
        ogi->x=kai->x+dx*cosf(angle)+dz*sinf(angle);
        ogi->z=kai->z+dz*cosf(angle)-dx*sinf(angle);
        ogi->yaw+=angle;
    }
}

static void act_approach(PszOffice *o,FieldPoses *f,const char *line,uint32_t now) {
    StoryAction *a=&o->action;
    StoryPose *hero=&f->role[0], *sar=&f->role[1], *kai=&f->role[2], *ogi=&f->role[3];
    float clock=now*.001f,age=(now-a->entered)*.001f;
    if (o->boss_room==25) {
        act_rioh(o,f,line,now);
        return;
    }
    switch (a->scene) {
    case ACT_HIDE: {
        if (strstr(line,"Don't go off running")) action_cue(a,1,now);
        if (strstr(line,"Tripped a trap")) action_cue(a,2,now);
        if (!a->cue) break;
        float t=(now-a->start)*.001f;
        float u=a->cue==1?landing_ease(t/1.58f):1;
        f->raider=act_move(-7.2f,-4.84f,1.39f,-3.49f,2.10f,a->cue==1?t:2,1.58f,clock,1);
        f->raider.mesh=7;
        kai->yaw=act_angle(3.69f,2.45f,u);
        *hero=act_idle(0,0,act_angle(-2.25f,2.76f,u),clock);
        if (a->cue==2) {
            f->trap_x=1.39f; f->trap_z=-3.49f;
            f->alarm=1;
            act_pose(&f->raider,MOTION_FALL,landing_ease(t/.73f));
            if (a->answer==1) *hero=act_move(0,0,.28f,-2.18f,2.49f,(now-a->accepted)*.001f,.73f,clock,1);
        }
        break;
    }
    case ACT_GUARD: {
        if (!a->cue) break;
        float t=(now-a->start)*.001f;
        f->trap_x=-1; f->trap_z=-1.06f;
        f->alarm=a->cue==1?landing_ease((t-1.17f)/.37f):1;
        if (a->cue==2 && !a->answer && t<.78f) {
            float u=landing_ease(t/.14f)-landing_ease((t-.39f)/.39f);
            f->role[6].z+=.28f*u;
            act_pose(&f->role[6],MOTION_FALL,.17f*u);
        }
        break;
    }
    case ACT_BOUQUET:
        if (strstr(line,"What?! Hostiles!") || strstr(line,"old man's flowers")) action_cue(a,1,now);
        f->flowers=1;
        f->drop=a->cue?SDL_min(1.f,(now-a->start)/762.f):0;
        *ogi=act_idle(-1.10f,.88f,2.24f+.78f*landing_ease(f->drop),clock);
        act_pose(ogi,MOTION_FLOWERS,1-landing_ease(f->drop));
        if (a->cue) *hero=act_idle(0,0,act_angle(-.9f,-2.91f,landing_ease(f->drop)),clock);
        break;
    case ACT_RUINS: {
        if (strstr(line,"Wait!") || strstr(line,"Hey, Nicolas!")) action_cue(a,1,now);
        if (strstr(line,"stop in my tracks")) action_cue(a,2,now);
        if (strstr(line,"No sooner said")) action_cue(a,3,now);
        if (!a->cue) break;
        float t=(now-a->start)*.001f;
        StoryPose *n=&f->role[9];
        *n=act_move(1.02f,-.62f,3.28f,-3.11f,2.55f,a->cue==1?t:2,1.16f,clock,1);
        if (a->cue==2) n->yaw=act_angle(2.55f,-.91f,landing_ease(t/.36f));
        if (a->cue==3) {
            *n=act_move(3.28f,-3.11f,9,-6,1.97f,t,1.58f,clock,1);
            n->hidden=t>=1.58f;
        }
        float turn=a->cue==3?landing_ease((t-.38f)/.48f):0;
        *ogi=act_idle(-1.1f,.88f,2.28f+.81f*turn,clock);
        if (a->cue==1) act_pose(ogi,MOTION_SIGNAL,landing_ease(t/.35f)-landing_ease((t-1.28f)/.52f));
        break;
    }
    case ACT_MAG_ALERT: {
        if (strstr(line,"Mag is shivering")) action_cue(a,1,now);
        if (strstr(line,"circling us")) action_cue(a,2,now);
        if (strstr(line,"please step back")) action_cue(a,3,now);
        float t=(now-a->start)*.001f;
        float jitter=a->cue?.058f:0;
        f->companion_mag=act_idle(-1.69f+jitter*sinf(clock*41),.41f,1.47f,clock);
        f->companion_mag.y=1.45f+.047f*sinf(clock*3)+jitter*cosf(clock*33);
        if (a->cue) {
            float scan=a->cue==1?0:a->cue==2?landing_ease(t/.58f):1;
            *sar=act_idle(-1.1f,.88f,act_angle(-2.16f,2.96f,scan),clock);
            *hero=act_idle(0,0,-.9f-1.89f*scan,clock);
        }
        if (a->cue==3) f->role[8]=act_move(1.02f,-.62f,1.69f,1.03f,-2.96f,t-.22f,.96f,clock,0);
        break;
    }
    case ACT_TREMOR: {
        if (strstr(line,"Allow me some time")) action_cue(a,1,now);
        if (strstr(line,"For Mother Trinity, the priority")) action_cue(a,2,now);
        if (strstr(line,"Wh-What is that?") || strstr(line,"whole place is shaking")) action_cue(a,3,now);
        f->terminal=1;
        float t=(now-a->start)*.001f;
        if (a->cue==1) {
            *ogi=act_move(-2.60f,-1.05f,.05f,-1.75f,2.73f,t,1.31f,clock,0);
            if (t>1.31f) act_pose(ogi,MOTION_SIGNAL,.66f*landing_ease((t-1.31f)/.51f)+.05f*sinf(t*4));
        }
        if (a->cue>=2) *ogi=act_move(.05f,-1.75f,-2.60f,-1.05f,1.22f,a->cue==2?t:2,1.24f,clock,0);
        if (a->cue==3) {
            f->pulse=landing_ease(t/.55f);
            float u=f->pulse;
            *sar=act_idle(-1.1f,.88f,2.24f+.55f*u,clock);
            *kai=act_idle(1.02f,-.62f,-1.15f-1.62f*u,clock);
            *hero=act_idle(0,0,-.9f-1.98f*u,clock);
            act_pose(hero,MOTION_READY,.51f*u);
            act_pose(kai,MOTION_READY,.44f*u);
            act_pose(sar,MOTION_KNEEL,(.32f+.06f*sinf(t*14))*u);
        }
        break;
    }
    case ACT_COMMAND: {
        if (strstr(line,"Eradicate them immediately")) action_cue(a,1,now);
        if (strstr(line,"Leave them to me")) action_cue(a,2,now);
        if (strstr(line,"time for words has passed")) action_cue(a,3,now);
        if (!a->cue) break;
        float t=(now-a->start)*.001f;
        StoryPose *reve=&f->role[6];
        *reve=act_idle(-2.60f,-1.05f,1.22f,clock);
        if (a->cue==1) {
            act_pose(reve,MOTION_AID,.18f*landing_ease(t/.77f));
        } else {
            float u=a->cue==2?landing_ease(t/.68f):1;
            reve->yaw+=1.47f*u;
            if (a->cue==3) {
                act_pose(reve,MOTION_SIGNAL,landing_ease(t/.46f));
                f->pulse=landing_ease(t/.39f)*(1-landing_ease((t-1.3f)/1.24f));
            }
        }
        break;
    }
    case ACT_SHADOW: {
        if (strstr(line,"Accept me") || strstr(line,"My next host")) action_cue(a,1,now);
        if (strstr(line,"Over my dead body")) action_cue(a,2,now);
        float t=(now-a->start)*.001f;
        f->shade=landing_ease(age/1.65f);
        if (a->cue) {
            *hero=act_idle(0,0,-2.91f,clock);
            act_pose(hero,MOTION_READY,.42f*landing_ease(t/.37f));
        }
        if (a->cue==2) *sar=act_move(-1.1f,.88f,-.72f,-1.16f,3.06f,t,.69f,clock,1);
        break;
    }
    default: break;
    }
}

/* Projected annuli share the field depth buffer. The market light path
 * blends them without writing depth or tinting the actors drawn next. */
static void approach_ring(OfficeScene *s,float x,float z,float inner,float outer,
                          float angle,float ripple,uint32_t color,float opacity) {
    uint32_t pixel[2];
    pixel[0]=pixel[1]=0xffffffu|((uint32_t)(255*SDL_clamp(opacity,0.f,1.f))<<24);
    OfficeMesh m={.id=MARKET_LIGHT,.tex=pixel,.w=2,.h=1};
    OfficeVertex prev[2];
    for (int i=0;i<=48;i++) {
        float a=i*6.2831853f/48, u=cosf(a),v=sinf(a);
        float d=ripple*(.4f*sinf(6*a+angle)+.23f*cosf(9*a-angle)+.17f*sinf(14*a+angle));
        OfficeVertex edge[2];
        for (int j=0;j<2;j++) {
            float r=j?outer+d:inner;
            edge[j]=desk_point(s,x+u*r,.045f,z+v*r,color);
        }
        if (i) {
            office_triangle(s,&m,prev[0],edge[0],prev[1]);
            office_triangle(s,&m,prev[1],edge[0],edge[1]);
        }
        prev[0]=edge[0]; prev[1]=edge[1];
    }
}

/* Hand-space stems fan out into three tiers of star-shaped flowers.
 * On release, gravity pulls the bunch down while it tips onto its side. */
static void draw_bouquet(OfficeScene *s,float u) {
    float x=-1.1f,y=0,z=.88f;
    snow_hand(s,22,15,2.24f,&x,&y,&z);
    float tilt=.30f+1.27f*landing_ease(u);
    x-=.31f*u;
    y+=(.105f-y)*u*u+.33f*u*(1-u);
    z+=(.37f-z)*u;
    OfficeMesh m={.w=1,.h=1};
    for (int j=0;j<7;j++) {
        float a=j*2.4f,r=.068f*sqrtf(j),dx=r*cosf(a),dz=r*sinf(a);
        float length=.55f-.065f*(j%3);
        float tx=x+dx*cosf(tilt)+length*sinf(tilt);
        float ty=SDL_max(.086f,y-dx*.55f*sinf(tilt)+length*cosf(tilt));
        float tz=z+dz;
        OfficeVertex top=desk_point(s,tx,ty,tz,0x79a438);
        office_triangle(s,&m,desk_point(s,x-.032f,y-.029f,z,0x225f31),
                         desk_point(s,x+.032f,y+.029f,z,0x459047),top);
        OfficeVertex center=desk_point(s,tx,ty,tz+.039f,0xffbb26);
        uint32_t petal=j%3==0?0xff77ad:0xfffbea;
        for (int i=0;i<6;i++) {
            OfficeVertex edge[3];
            for (int k=0;k<3;k++) {
                float b=a+(2*i+k)*.523599f;
                float size=k==1?.118f:.052f;
                float dy=size*sinf(b);
                edge[k]=desk_point(s,tx+size*cosf(b),ty+dy*(1-.7f*u),
                                    tz-dy*.77f*u,k==1?petal:0xf4debd);
            }
            office_triangle(s,&m,center,edge[0],edge[1]);
            office_triangle(s,&m,center,edge[1],edge[2]);
        }
    }
}

static void draw_approach(PszOffice *o,const FieldPoses *f,uint32_t now) {
    OfficeScene *s=&o->scene;
    float clock=now*.001f;
    if (f->shade>0) {
        float r=f->shade*(3.32f+.26f*sinf(clock*1.83f));
        for (int i=0;i<6;i++) {
            float a=i*1.0472f+.17f*sinf(clock+i);
            float reach=r*(.92f+.19f*sinf(1.34f*clock+i*2));
            approach_ring(s,reach*sinf(a),-3.63f+reach*cosf(a),0,.31f*r,clock+i,.39f*f->shade,0x261233,.62f);
        }
        for (int i=0;i<3;i++)
            approach_ring(s,0,-3.63f,0,r*(1-.115f*i),clock*1.75f,.79f*f->shade,
                          i==0?0x551c72:0x100d24,i==0?.47f:.72f);
    }
    if (f->pulse>0) {
        float t=(now-o->action.start)*.001f;
        for (int i=0;i<3;i++) {
            float u=fmodf(t*.51f+i/3.f,1.f), r=.32f+u*8;
            approach_ring(s,0,-3.06f,r,r+.23f,0,0,o->field_bg==43?0xff6327:0x9c53fa,
                          f->pulse*sinf(u*3.14159f)*.84f);
        }
    }
    if (f->alarm>0) {
        float x=f->trap_x,z=f->trap_z;
        float pulse=.78f+.21f*sinf(8*clock);
        approach_ring(s,x,z,0,.93f,0,0,0xc01b0d,.46f*f->alarm);
        approach_ring(s,x,z,.78f,.93f,0,0,0xff8b19,pulse*f->alarm);
        approach_ring(s,x,z,.53f,.58f,0,0,0xffed79,f->alarm);
        for (int i=0;i<8;i++) {
            float a=i*.7853982f+.37f*clock;
            float u=fmodf(clock*1.48f+i*.31f,1.f);
            landing_particle(s,x+.84f*cosf(a),.09f+u*.65f,z+.84f*sinf(a),
                             .073f,0xffda51,f->alarm*(1-u),PARTICLE_SPARK);
        }
    }
    for (unsigned i=0;i<SDL_arraysize(f->pack);i++) {
        const StoryPose *p=f->pack+i;
        if (!p->set) continue;
        approach_ring(s,p->x,p->z,0,1.23f,0,0,0x2b2132,.39f);
        office_draw_mesh(s,p->mesh,p->x,p->y,p->z,p->yaw,0,p->phase);
    }
    if (f->raider.set) {
        const StoryPose *p=&f->raider;
        office_shadow(s,p->x,0,p->z);
        office_draw_mesh(s,p->mesh,p->x,p->y,p->z,p->yaw,p->motion,p->phase);
    }
    if (f->flowers) draw_bouquet(s,f->drop);
    if (f->companion_mag.set) {
        const StoryPose *p=&f->companion_mag;
        if (s->has_residents)
            office_draw_mesh(s,MARKET_MAG+2,p->x-.47f,p->y-1.45f,p->z,field_turn,0,p->phase);
        else landing_particle(s,p->x,p->y,p->z,.19f,0x82f4ce,1,PARTICLE_SPARK);
    }
}
#endif
