/* Desktop story presentation. Story events are read-only views of ov017.
 * Manual visits use their own input context over a live Guild Counter. */
#ifndef PSZ_STORY_H
#define PSZ_STORY_H
#include "psz_office_scene.h"

enum { STORY_MARKET=1, STORY_OFFICE, STORY_GUILD, STORY_SYSTEM, STORY_FIELD };
enum { HANDOFF_NONE, HANDOFF_ARMED, HANDOFF_FADE_OUT, HANDOFF_FADE_IN, HANDOFF_BOSS_BLACK };
#include "psz_story_staging.h"
#include "psz_story_cues.h"
enum { HUNTER_IDLE=MOTION_IDLE, HUNTER_WALK=MOTION_ACTION, HUNTER_SPAWN=-1 };
/* Rotate the sampled market idle and its Mag together to face Kai in
 * the field. Their baked orientation already suits the city scenes. */
static const float field_turn=-3.29f;

enum { SNOW_NONE, SNOW_AWAKENING, SNOW_THROW };
enum { SNOW_WAIT, SNOW_SCOOP, SNOW_SWING, SNOW_HIT };
enum { CAST_ASLEEP, CAST_CHARGE, CAST_STIR, CAST_WAKE };
enum { REPLY_NONE, REPLY_NOD, REPLY_EAGER, REPLY_SHAKE, REPLY_TILT, REPLY_DROWSY };

typedef struct {
    OfficeScene scene;
    int active, releasing, previous;
    int backdrop;
    int intro;    /* Kai's market or Guild introduction */
    char script[40];
    int side_quest, field_bg, field_override, boss_room, boss_page_seen, plate_fade;
    uint32_t opening, remote, departing;
    int actors[6], staged, party_seen, kai_return;
    uint32_t walk_start[6];
    uint32_t office_cast, guild_party;
    StoryAction action;
    int landing, snow, beat;
    uint32_t landing_start, beat_start;
    int handoff;
    uint32_t last_story_tick, fade_start, reveal_start;
    int gesture, confirmed, acting;
    uint32_t gesture_start;
    int shot;     /* keep the last speaker while the message box closes */
    int page, pages, reveal, walking;
    char lines[12][128];
    float x,z,angle,stride;
} PszOffice;

/* A script can return to the office after showing a story illustration.
 * Remember the script type independently of the current background. */
static void story_location(PszOffice *o, const char *path) {
    if (!strncmp(path,"event/script/",13)) {
        const char *script=path+13;
        o->landing=o->snow=o->beat=0;
        /* The movie between the search and rescue reopens this script
         * three times. Keep its pending entrance until the arena loads. */
        int returning=o->kai_return && !strcmp(o->script,script);
        /* The warning reply reloads b25 before Reve appears. Hold
         * the positions from the choice over those same-script opens. */
        int warning=o->action.scene==ACT_WARNING && o->action.cue==2 &&
                    o->action.answer && !strcmp(o->script,script);
        StoryAction previous=o->action;
        int answer=returning?o->action.answer:0;
        o->action=(StoryAction){.scene=o->scene.has_field_motion?story_action_scene(script):0,
                                .answer=answer};
        if (warning) o->action=previous;
        if (previous.scene==ACT_TRANSFER && previous.cue==2 && !strcmp(o->script,script))
            o->action=previous;
        if (!returning) o->kai_return=0;
        SDL_strlcpy(o->script,script,sizeof(o->script));
        o->boss_room=story_boss_room(script);
        o->plate_fade=0;
        o->staged=0;
        o->intro=!strcmp(script,"st01h_ev00.zbb") ? STORY_MARKET :
                 !strcmp(script,"st01h_ev01.zbb") ? STORY_GUILD : 0;
        o->side_quest=0;
        if (!strncmp(script,"sq",2) && script[2]>='0' && script[2]<='9' &&
            script[3]>='0' && script[3]<='9' && script[4]=='_')
            o->side_quest=10*(script[2]-'0')+script[3]-'0';
        /* The shared Sarisa review requests Valley art even when the
         * preceding welcome was in Ozette or Rioh. Carry its room through
         * the three opens of the same script during event setup. */
        int review=!strcmp(script,"tutorial_sarisa.zbb");
        if (!review) o->field_bg=0;
        /* Quest 5 resumes at the second entrance, and quest 9 ends
         * in the second Shrine arena. Their illustrations show the
         * adjacent room instead of the destination of the warp. */
        o->field_override=review ? (o->field_bg==20?20:14) :
                          !strcmp(script,"sq05_ev03.zbb") ? 11 :
                          !strcmp(script,"sq09_ev07.zbb") ? 50 : 0;
        /* The Tower completion script has no numbered background. */
        if (!strcmp(script,"sq11_ev01.zbb")) {
            o->field_bg=55;
            o->backdrop=STORY_FIELD;
        } else o->backdrop=0;
    } else if (o->action.scene==ACT_STRIKE && o->field_bg==37 &&
               !strcmp(path,"event/effect/thunder.dscse")) {
        if (o->action.bolts<2) {
            o->action.strike=SDL_GetTicks();
            o->action.bolts++;
        }
        return;
    } else if (o->snow==SNOW_THROW && !strcmp(path,"event/effect/snowball.dscse")) {
        /* Only the throw branch opens this effect. Sync release to the
         * script even if the confirmation frame was skipped. */
        if (o->beat<SNOW_SWING) {
            o->beat=SNOW_SWING;
            o->beat_start=SDL_GetTicks();
        }
        return;
    } else if (!strncmp(path,"event/event/",12)) {
        /* The illustrated close-up is the middle of Sarisa's first
         * meeting. Keep the same camera and actors through the heal. */
        if (o->landing && (!strcmp(path+12,"event.dscse") || !strcmp(path+12,"e12.ntft"))) return;
        /* In the Newman opening, Sarisa goes looking for Kai. They
         * return together after the octopus illustration. */
        if (!strcmp(o->script,"st01n_ev06.zbb") && !strcmp(path+12,"e17.ntft"))
            o->kai_return=1;
        if (o->action.scene==ACT_DRAGON_RETURN && !strcmp(path+12,"e43.ntft"))
            action_cue(&o->action,1,SDL_GetTicks());
        if (o->field_bg==37 && !strcmp(o->script,"st04s_ev04.zbb") && !strcmp(path+12,"e27.ntft"))
            o->plate_fade=1;
        o->backdrop=0; /* leave dedicated illustrations and titles to ov017 */
    } else if (!strncmp(path,"event/background/b",18) &&
               path[18]>='0' && path[18]<='9' && path[19]>='0' && path[19]<='9' &&
               !strcmp(path+20,".ntft")) {
        int bg=10*(path[18]-'0')+path[19]-'0';
        o->landing=bg==10 && o->scene.has_story_motion && !strcmp(o->script,"st01h_ev06.zbb");
        o->snow=SNOW_NONE;
        if (bg==20 && o->scene.has_snow_motion) {
            if (!strcmp(o->script,"st01c_ev00.zbb")) o->snow=SNOW_AWAKENING;
            if (!strcmp(o->script,"st02h_ev04.zbb") || !strcmp(o->script,"st03n_ev03.zbb"))
                o->snow=SNOW_THROW;
        }
        if (bg>=8 && bg<=52) {
            if (o->field_override) bg=o->field_override;
            o->field_bg=bg;
            o->action.entered=SDL_GetTicks();
            if (o->action.scene==ACT_SCOUT && o->kai_return)
                action_cue(&o->action,3,o->action.entered);
            o->backdrop=STORY_FIELD;
        } else {
            if (bg==53 && (!strcmp(o->script,"sq09_ev06.zbb") || !strcmp(o->script,"sq15_ev04.zbb")))
                o->plate_fade=1;
            /* b53 is the full-screen Mother Trinity illustration. */
            o->backdrop=bg==7 ? STORY_OFFICE :
                        (bg==4 || bg==5) ? STORY_GUILD :
                        bg==0 ? STORY_SYSTEM :
                        (bg==1 || bg==2 || bg==3 || bg==54) ? STORY_MARKET : 0;
        }
    } else return;
    o->shot=o->handoff=o->gesture=o->confirmed=o->acting=o->boss_page_seen=0;
    if (!o->backdrop) return;
    o->opening=story_opening_cast(o->script,o->side_quest,o->backdrop,o->field_bg);
    if (o->kai_return && o->backdrop==STORY_FIELD && o->field_bg==19) {
        o->opening|=KAI_PRESENT;
        o->kai_return=0;
    }
    if (o->backdrop==STORY_GUILD && o->action.scene==ACT_CARRY) o->opening|=KAI_PRESENT;
    if (o->action.scene==ACT_ALARM && o->backdrop==STORY_OFFICE)
        o->action.cue=0;
    if (o->action.scene==ACT_ALARM && o->backdrop==STORY_MARKET)
        o->opening|=DAIRON_PRESENT;
    /* The fallen traveller is already on the ground when Sarisa
     * spots him. The burial illustration ends his presence in Rioh. */
    if (o->scene.hildegao && o->action.scene==ACT_DECOY && o->field_bg==25)
        o->opening|=1u<<11;
    if (o->action.scene==ACT_WOUNDED ||
        (o->action.scene==ACT_MEMORIAL && o->field_bg==25 && o->action.cue<2))
        o->opening|=1u<<11;
    if (o->action.scene==ACT_ESCAPE && o->field_bg==51 && o->action.cue>=1) {
        o->opening|=REVE_PRESENT;
        if (o->action.cue==2) action_cue(&o->action,3,SDL_GetTicks());
    }
    o->office_cast=o->backdrop==STORY_OFFICE?o->opening:0;
    o->guild_party=o->backdrop==STORY_GUILD && (o->opening&GRAY_PRESENT)?o->opening:0;
    o->remote=0;
    if (o->backdrop==STORY_FIELD) {
        /* Ana calls over the radio. Trinity speaks through a projection. */
        if (!o->side_quest && (o->field_bg==40 || o->field_bg==46 || o->field_bg==48))
            o->remote=ANA_PRESENT;
        if (o->field_bg==43) o->remote|=1u<<23;
    }
    /* Restore arrivals across cutaways that return to this same room. */
    int room=o->backdrop==STORY_FIELD?o->field_bg:-o->backdrop;
    if (room==o->staged) return;
    o->staged=o->party_seen=0;
    o->departing=0;
    memset(o->actors,0,sizeof(o->actors));
    memset(o->walk_start,0,sizeof(o->walk_start));
}

static void office_init(PszOffice *o, const char *data) {
    char path[1200];
    snprintf(path,sizeof(path),"%s/office.bin",data);
    if (!office_load(&o->scene,path)) {
        char *base=SDL_GetBasePath();
        if (base) {
            snprintf(path,sizeof(path),"%soffice.bin",base);
            SDL_free(base);
            office_load(&o->scene,path);
        }
    }
    if (o->scene.pack) fprintf(stderr,"[office] Loaded %s\n",path);
}

/* Keep line breaks stable as text is revealed. */
static int story_break(const char *s, int width) {
    int i=0, space=0;
    while (s[i] && i<width) {
        if (s[i]==' ') space=i;
        i++;
    }
    return s[i] && s[i]!=' ' && space ? space : i;
}

static void office_pages(PszOffice *o, const PszShopUiState *sh) {
    o->pages=0;
    o->page=0;
    o->reveal=0;
    if (sh->office==1) {
        strcpy(o->lines[o->pages++],"Ah, a new recruit. Welcome to the Hunters Guild.");
        strcpy(o->lines[o->pages++],"Your job is simple - take missions, don't die.");
        strcpy(o->lines[o->pages++],"The Guild Counter is down the hall. Talk to them when you're ready.");
        return;
    }
    if (sh->office_title[0]) {
        const char *intro=sh->office==4 ? "So you've finished \"%s\"." :
                          sh->office==3 ? "Let's go over your orders for \"%s\"." :
                                          "You're interested in \"%s\"?";
        snprintf(o->lines[o->pages++],128,intro,sh->office_title);
    }
    if (sh->office==4) {
        strcpy(o->lines[o->pages++],"Good work, Hunter. Report to the Guild Counter to collect your reward.");
        return;
    }
    const char *s=sh->office_brief;
    while (*s && o->pages<11) {
        int n=story_break(s,104);
        memcpy(o->lines[o->pages],s,n);
        o->lines[o->pages++][n]=0;
        s+=n;
        while (*s==' ') s++;
    }
    strcpy(o->lines[o->pages++],sh->office==2 ?
        "If you're ready, accept the mission at the Guild Counter." :
        "Your orders are on file. Head to the teleporter when you're ready.");
}

static int office_walkable(float x, float z) {
    float a=fabsf(x);
    if (a>5.4f || z>6.3f || z< -2.85f) return 0;
    if (z<.78f && z> -2.25f && a>1.70f && a<2.46f) return 0;
    if (a>1.70f && z< -1.45f && z> -2.25f) return 0;
    if (z<= -2.25f && a>4.1f) return 0;
    return 1;
}

static int office_near_desk(const PszOffice *o) {
    return fabsf(o->x)<2.1f && o->z< -1.94f;
}

/* DS A/B, D-pad, and X (keyboard S). Consume the release after returning
 * so a held Back or direction cannot change the underlying counter. */
static int office_input(PszOffice *o, const PszShopUiState *sh, int enabled, int keys) {
    int press=keys & ~o->previous;
    o->previous=keys;
    if (!enabled || !sh->active || !sh->office || sh->dialog_active || !o->scene.pack) {
        o->active=o->releasing=0;
        return 0;
    }
    if (o->releasing) {
        if (!keys) o->releasing=0;
        return 1;
    }
    if (!o->active) {
        if (!(press&1024)) return 0;
        o->active=1;
        o->x=0; o->z=3.8f; o->angle=3.14159f; o->walking=0; o->stride=0;
        office_pages(o,sh);
        if (sh->office==1) o->page=o->pages;
        return 1;
    }
    if (o->page<o->pages) {
        int len=(int)strlen(o->lines[o->page]);
        if (press&2) o->page=o->pages;
        else if (press&1) {
            if (o->reveal<len*2) o->reveal=len*2;
            else { o->page++; o->reveal=0; }
        } else if (o->reveal<len*2) o->reveal++;
        return 1;
    }
    if ((press&1) && office_near_desk(o)) {
        o->angle=atan2f(-o->x,-4.90f-o->z);
        office_pages(o,sh);
        o->walking=0;
        return 1;
    }
    int dx=!!(keys&16)-!!(keys&32), dz=!!(keys&128)-!!(keys&64);
    float speed=dx && dz ? .048f:.068f;
    float x=o->x, z=o->z;
    if (dx && office_walkable(x+speed*dx,z)) o->x+=speed*dx;
    if (dz && office_walkable(o->x,z+speed*dz)) o->z+=speed*dz;
    float travel=hypotf(o->x-x,o->z-z);
    o->walking=travel>0;
    if (o->walking) {
        o->angle=atan2f(o->x-x,o->z-z);
        /* One full city run cycle covers two 1.32 m steps. Only count
         * movement accepted by the collision checks, including wall slides. */
        o->stride+=travel/2.64f;
        o->stride-=floorf(o->stride);
    }
    if ((press&2) || (o->z>5.88f && fabsf(o->x)<2)) {
        o->active=0;
        o->releasing=1;
    }
    return 1;
}

/* Place a proportional, slanted balloon above the projected head. The
 * unchanging line breaks keep the tail in place while the game types. */
static int story_glyph(char c) { return c>=32 && c<=126 ? c-32 : '?'-32; }

static void story_text(OfficeScene *s, SDL_Renderer *r, int x, int y, int size,
                       const char *str, int n, int light) {
    SDL_SetTextureColorMod(s->font,light?246:8,light?250:10,light?255:16);
    int advance=0;
    for(int j=0;j<n;j++) {
        int k=story_glyph(str[j]);
        SDL_Rect src={(k%16)*48,(k/16)*48,48,48};
        SDL_Rect dest={x+(advance*size+24)/48,y,size,size};
        SDL_RenderCopy(r,s->font,&src,&dest);
        advance+=s->advance[k];
    }
}

static void story_balloon(OfficeScene *s, SDL_Renderer *r, SDL_Rect vp, const char *text,
                          int visible, SDL_Point head) {
    int first[32], last[32], count, wide;
    int size=SDL_max(14,vp.h*60/1000);
    int max_h=vp.h*31/100;
    if (head.y>vp.y) max_h=SDL_min(max_h,head.y-vp.y-vp.h*16/100);
    for (;;) {
        int limit=(vp.w*66/100-size*2)*48/size;
        int i=0;
        wide=count=0;
        while (text[i] && count<32) {
            int start=i, space=-1, width=0, at_space=0;
            while (text[i]) {
                if (text[i]==' ') { space=i; at_space=width; }
                int next=width+s->advance[story_glyph(text[i])];
                if (next>limit && i>start) {
                    if (space>start) { i=space; width=at_space; }
                    break;
                }
                width=next;
                i++;
            }
            first[count]=start; last[count++]=i;
            wide=SDL_max(wide,width);
            while (text[i]==' ') i++;
        }
        if (size<=12 || ((count+1)*size<=max_h && !text[i])) break;
        size--;
    }
    int w=(wide*size+47)/48+size*2;
    int h=(count+1)*size;
    int side=head.x>=vp.x+vp.w/2?1:-1;
    int x=SDL_clamp(head.x-side*vp.w/8-w/2, vp.x+vp.w/25,vp.x+vp.w-vp.w/25-w);
    int y=vp.y+vp.h*14/100;
    y=SDL_max(vp.y+vp.h*8/100,SDL_min(y,head.y-vp.h/6-h));
    int radius=SDL_min(size/2,h/3), shadow=SDL_max(2,size/7);
    int base=SDL_clamp(head.x-side*vp.w/10,x+w/3,x+w*2/3);
    int length=SDL_max(0,head.y-y-h+1);
    SDL_BlendMode previous;
    SDL_GetRenderDrawBlendMode(r,&previous);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
    for (int pass=0;pass<2;pass++) {
        int off=pass?0:shadow;
        if (pass) SDL_SetRenderDrawColor(r,250,250,251,255);
        else SDL_SetRenderDrawColor(r,6,6,9,255);
        for(int j=0;j<h;j++) {
            int q=SDL_max(0,radius-SDL_min(j,h-1-j));
            int inset=radius-(int)sqrtf((float)(radius*radius-q*q));
            int edge=x+off+(h/2-j)*27/100;
            SDL_RenderDrawLine(r,edge+inset,y+j+off,edge+w-inset,y+j+off);
        }
        for(int j=0;j<length;j++) {
            int cx=base+(head.x-base)*j/length+off*(length-j)/length;
            int d=size*(length-j)*44/(length*100), cy=y+h-1+j+off;
            SDL_RenderDrawLine(r,cx-d,cy,cx+d,cy);
        }
    }
    SDL_SetRenderDrawBlendMode(r,previous);
    for(int i=0;i<count;i++) {
        story_text(s,r,x+size,y+size/2+i*size,size,text+first[i],
                   SDL_min(last[i],visible)-first[i],0);
    }
}

static SDL_Point story_head(OfficeScene *s, SDL_Rect vp, float x, float y, float z) {
    OfficeVertex p=office_project(s,x,y,z);
    return (SDL_Point){vp.x+(int)(p.x*vp.w/s->w),vp.y+(int)(p.y*vp.h/s->h)-vp.h/50};
}

static int office_present(OfficeScene *s, SDL_Renderer *r, SDL_Rect vp) {
    return SDL_UpdateTexture(s->texture,NULL,s->pixels,s->w*4)==0 && SDL_RenderCopy(r,s->texture,NULL,&vp)==0;
}

static int story_player(OfficeScene *s, const PszFrontendUiState *fe,
                         float x,float y,float z,float angle,int pose,float cycle) {
    int slot=fe->active_slot;
    int cls=slot>=0 && slot<3 ? SDL_clamp(fe->slots[slot].class_id,0,13):0;
    int head=SDL_clamp(fe->cc_head,0,3);
    int mesh=head?30+cls*3+head-1:2+cls;
    /* The default hunter also has an exact spawn idle. Apply the same
     * saved appearance texture to it as to the walking model. */
    if (pose==HUNTER_SPAWN && s->has_residents && !cls && !head) {
        mesh=MARKET_HUMAR;
        angle=s->room>=FIELD_FIRST?field_turn:0;
    }
    int look=(((cls*4+head)*3+SDL_clamp(fe->cc_hair_col,0,2))*3+
              SDL_clamp(fe->cc_skin,0,2))*5+SDL_clamp(fe->cc_costume,0,4);
    if (look!=s->look) {
        uint16_t pixels[128*128];
        Sint64 offset=s->looks_offset+(Sint64)look*sizeof(pixels);
        if (SDL_RWseek(s->looks,offset,RW_SEEK_SET)==offset &&
            SDL_RWread(s->looks,pixels,sizeof(pixels),1)==1) {
            for (size_t i=0;i<SDL_arraysize(pixels);i++) {
                uint32_t p=pixels[i], rgb=((p&31)<<3)|((p&992)<<6)|((p&31744)<<9);
                s->hunter[i]=rgb|((rgb>>5)&0x070707)|((p&32768)?0xff000000:0);
            }
            s->look=look;
        }
    }
    office_draw_skinned(s,mesh,x,y,z,angle,pose==HUNTER_SPAWN?MOTION_IDLE:pose,cycle,s->look==look?s->hunter:NULL);
    return mesh;
}

static void office_shadow(OfficeScene *s, float x, float y, float z) {
    OfficeVertex p=office_project(s,x,y,z);
    float rad=.4f*s->h*p.z*s->cam.zoom;
    if (rad<1) return;
    for(int j=SDL_max(0,(int)(p.y-rad)); j<SDL_min(s->h,p.y+rad);j++)
        for(int i=SDL_max(0,(int)(p.x-rad));i<SDL_min(s->w,p.x+rad);i++) {
            float u=(i-p.x)/rad, v=(j-p.y)*2.4f/rad;
            float shade=1-u*u-v*v;
            if (shade<=0) continue;
            uint32_t *px=s->pixels+j*s->w+i, f=(uint32_t)(255-98*shade);
            *px=0xff000000u|(((*px&0xff00ff)*f>>8)&0xff00ff)|(((*px&0xff00)*f>>8)&0xff00);
        }
}

/* The actor table has two slots for portraits. Keep the player present
 * regardless of which of the other actors has the floor. Where the source
 * pack has no dedicated model we use an NPC of the same role. */
typedef struct { int mesh; float height; } CityActor;
static CityActor city_actor(int id) {
    switch (id) {
    case 1: case 28: return (CityActor){17,1.58f}; /* Sarisa */
    case 2: case 25: case 29: return (CityActor){16,1.81f}; /* Kai */
    case 7: case 31: return (CityActor){18,1.85f}; /* Dairon */
    case 3: case 4: case 5: case 30: return (CityActor){22,1.95f};
    case 6: case 22: return (CityActor){8,1.75f};
    case 8: return (CityActor){24,1.6f};
    case 9: case 15: return (CityActor){23,1.77f};
    case 10: case 17: case 19: case 23: return (CityActor){25,1.62f};
    case 12: case 20: return (CityActor){9,1.63f};
    case GRAY_SPEAKER: return (CityActor){27,2.10f}; /* np_009_00_0 */
    case 16: case 21: return (CityActor){11,1.63f};
    case 18: return (CityActor){5,1.63f};
    default: return (CityActor){26,1.70f};
    }
}

/* The office and market share the same action state, but their
 * coordinates are local to each room. */
static float landing_ease(float t);
#include "psz_story_dairon.h"
static int office_render(PszOffice *o, SDL_Renderer *r, SDL_Rect vp,
                         const PszFrontendUiState *fe, int speaker, const char *line, int visible) {
    OfficeScene *s=&o->scene;
    float t=SDL_GetTicks()*.001f, floor=0;
    /* One view for the entire meeting. The portrait slots belong to
     * the message UI and can go empty between any two lines. */
    OfficeCamera camera={0,3.22f,2.22f,.11f,1.34f,.50f};
    int follow=o->active && (!speaker || office_near_desk(o));
    speaker=story_actor(speaker);
    if (follow) {
        float climb=fabsf(o->x)<2 || o->z<= -2.25f ? SDL_clamp((.4f-o->z)*.5f,0.f,1.2f) : 0;
        /* Follow the stair slope in motion instead of snapping the entire
         * body up 20 cm at each riser. Rest on the actual tread when idle. */
        floor=climb>0 ? ceilf(climb*5)*.2f : .03f;
        if (o->walking && fabsf(o->x)<2)
            floor=SDL_clamp((.60f-o->z)*.5f,.03f,1.20f);
        camera=(OfficeCamera){o->x*.82f,3.24f+climb,o->z+5.7f,.20f,1.05f,.50f};
    }
    if (!office_begin(s,r,vp,camera,1)) return 0;
    int speaking=speaker==7 && line && visible<(int)strlen(line);
    float swivel=o->active?0:desk_action(o,line,SDL_GetTicks());
    office_draw_mesh(s,1,0,1.20f,-4.90f,swivel,speaking,t*.41f);
    s->dye_limit=0;
    SDL_Point head=story_head(s,vp,0,2.80f,-4.90f);
    if (follow) {
        office_shadow(s,o->x,floor,o->z);
        /* The walk slot on ROM packs is a gesture over a turned idle.
         * Use the city's forward run. Slow the two planted footfalls and
         * recover the time during the airborne part of each step. */
        int pose=o->walking ? (s->has_reply_motion?MOTION_RUN:HUNTER_WALK) : HUNTER_IDLE;
        float cycle=o->walking ? o->stride : t*.5f;
        if (pose==MOTION_RUN) cycle-=.036f*sinf(12.56637f*cycle);
        /* The relaxed stance is open to one side. Keep the shoulders
         * aimed down the aisle when settling from the straight run. */
        float yaw=o->angle+(o->walking?0:.68f);
        story_player(s,fe,o->x,floor,o->z,yaw,pose,cycle);
    } else {
        StoryAction *a=&o->action;
        uint32_t now=SDL_GetTicks();
        int alarm=a->scene==ACT_ALARM;
        if (alarm && line && strstr(line,"Hm? What's that sound")) action_cue(a,1,now);
        if (alarm && line && strstr(line,"I hear it now")) action_cue(a,2,now);
        float age=(now-a->start)*.001f;
        float walk=alarm && a->answer==3?(now-a->accepted)*.001f:0;
        float out=landing_ease(walk/.72f),back=landing_ease((walk-1.67f)/.75f);
        float z=-2.48f+.63f*(out-back);
        float turn=landing_ease(walk/.19f)-landing_ease((walk-1.34f)/.31f);
        int moving=(out>0 && out<1) || (back>0 && back<1);
        office_shadow(s,-1.13f,1.20f,z);
        story_player(s,fe,-1.13f,1.20f,z,2.53f-2.53f*turn,moving?HUNTER_WALK:HUNTER_IDLE,
                     moving?(out+back)*.94f:t*.5f);
        if (!o->active) {
            o->office_cast|=story_portraits(fe->story_cast,speaker);
        }
        int guest_slot=0;
        for (int id=1;!o->active && id<32;id++) {
            if (id==7 || id==31 || !(o->office_cast&(1u<<id))) continue;
            if (id==3 && o->action.scene==ACT_CARRY) {
                /* Kai holds Ogi beside his chest throughout the meeting. */
                office_draw_mesh(s,OGI_HEAD,.72f,2.28f,-2.78f,-2.48f,0,0);
                if (speaker==id) head=story_head(s,vp,.72f,2.65f,-2.78f);
                continue;
            }
            CityActor actor=city_actor(id);
            /* Kai always has the inner right spot. Later party members
             * stand outside the pair without displacing either hunter. */
            int guest=id!=2 && (o->office_cast&(1u<<2));
            float x=guest?(guest_slot++==0?-2.04f:2.04f):1.13f, z=guest?-2.84f:-2.58f;
            office_shadow(s,x,1.20f,z);
            int carrying=id==2 && o->action.scene==ACT_CARRY;
            float yaw=x<0?2.32f:-2.32f;
            if (alarm && id==3 && a->cue) yaw+=1.88f*(a->cue==1?landing_ease(age/.46f):1);
            if (alarm && id==2 && a->cue==2) yaw+=1.71f*landing_ease(age/.39f);
            float stop=id==2?landing_ease((walk-.43f)/.31f)-landing_ease((walk-1.72f)/.58f):0;
            office_draw_mesh(s,actor.mesh,x,1.20f,z,yaw+1.08f*stop,
                             carrying || stop>0?MOTION_CARRY:MOTION_IDLE,
                             carrying?1:stop>0?stop:t*.5f+id*.2f);
            if (speaker==id) head=story_head(s,vp,x,1.20f+actor.height,z);
        }
    }
    if (!office_present(s,r,vp)) return 0;
    if (line) story_balloon(s,r,vp,line,visible,head);
    return 1;
}

static void office_guild(PszOffice *o, SDL_Renderer *r, SDL_Rect vp, SDL_Texture *prompts[4][8],
                         int plat,int south,const PszFrontendUiState *fe,const PszShopUiState *sh) {
    int talk=o->page<o->pages;
    if (!o->active || !office_render(o,r,vp,fe,talk?7:0,talk?o->lines[o->page]:NULL,o->reveal/2)) {
        o->active=0;
        psz_draw_desktop_shop_chrome(r,vp,prompts,plat,south,fe,sh);
        if (o->scene.pack && sh->office && !sh->dialog_active) {
            const PszHintItem hint={PSZ_PROMPT_NORTH,sh->office==2?"MISSION BRIEFING":"MAYOR'S OFFICE"};
            fe_draw_hint_bar(r,vp,prompts,plat,&hint,1);
        }
        return;
    }
    if (plat==PSZ_PROMPT_PLAT_KB) south=1;
    int ok=south?PSZ_PROMPT_SOUTH:PSZ_PROMPT_EAST;
    int back=south?PSZ_PROMPT_EAST:PSZ_PROMPT_SOUTH;
    if (talk) {
        PszHintItem items[]={{ok,"NEXT"},{back,"END TALK"}};
        fe_draw_hint_bar(r,vp,prompts,plat,items,2);
    } else {
        PszHintItem items[]={{ok,"TALK TO DAIRON"},{back,"RETURN TO GUILD"}};
        int at_desk=office_near_desk(o);
        fe_draw_hint_bar(r,vp,prompts,plat,items+!at_desk,1+at_desk);
    }
}

static void city_person(OfficeScene *s, int mesh, float x, float z, float angle, float t, int walk) {
    office_shadow(s,x,0,z);
    office_draw_mesh(s,mesh,x,0,z,angle,walk,t*(walk?1.12f:.50f));
}

/* Follow a shopping route, stop at each end and turn before starting back.
 * Use elapsed time so a response prompt never pauses the street. */
static void city_passer(OfficeScene *s, int mesh, float ax,float az,float bx,float bz,float t) {
    float dx=bx-ax, dz=bz-az, duration=hypotf(dx,dz)/1.42f;
    float half=duration+2, phase=fmodf(t,half*2);
    int back=phase>=half;
    if (back) phase-=half;
    float u=SDL_min(phase/duration,1.f);
    if (back) u=1-u;
    float yaw=atan2f(dx,dz)+3.141593f*(back+SDL_clamp((phase-duration-1.45f)/.55f,0.f,1.f));
    city_person(s,mesh,ax+dx*u,az+dz*u,yaw,phase,phase<duration);
}

/* npc22 at (-28212,17859) in Q12, transformed into the entrance view. */
static const float gray_x=-4.43f, gray_z=-10.12f;

static void city_residents(OfficeScene *s, int guild, int talking_to_gray, float t) {
    if (s->room==GUILD_ENTRY) {
        /* Hall residents relative to the south door and its camera axis. */
        office_draw_mesh(s,21,-1.61f,0,-24.71f,.38f,0,t*.46f);
        office_draw_mesh(s,29,-4.73f,0,-22.88f,.68f,0,t*.46f+.5f);
        city_person(s,city_actor(GRAY_SPEAKER).mesh,gray_x,gray_z,talking_to_gray?1.22f:.74f,t+.3f,0);
        city_person(s,22,10.26f,-20.28f,-.84f,t+.9f,0);
        city_person(s,12,11.91f,-9.38f,-1.4f,t,0);
    } else if (guild) {
        office_draw_mesh(s,21,-.23f,0,-6.66f,0,0,t*.46f);
        office_draw_mesh(s,29,-4.02f,0,-6.04f,.30f,0,t*.46f+.5f);
        city_person(s,12,-2.49f,-3.97f,-2.54f,t+.3f,0);
        city_passer(s,7,6.25f,-2.7f,1.92f,-4.28f,t+1);
    } else {
        if (s->has_residents) {
            /* Children near the cart, the visitor on the right and birds. */
            office_shadow(s,-4.37f,0,-5.62f);
            office_shadow(s,-1.54f,0,-5.88f);
            office_shadow(s,7.58f,0,-11.12f);
            office_draw_mesh(s,MARKET_RESIDENTS,0,0,0,0,0,t*.51f);
        } else {
            city_person(s,28,-4.37f,-5.62f,.08f,t,0);
            city_person(s,26,-1.54f,-5.88f,-1.42f,t+.3f,0);
            city_person(s,13,7.58f,-11.12f,.7f,t+.9f,0);
        }
        city_passer(s,4,7.45f,-16.72f,12.21f,-9.04f,t+2);
    }
}

/* Reserve the opening party before looking at the first portrait. The
 * subsequent dialogue and choice windows can add a guest, but can never
 * evict a travelling companion or reorder the group. */
static void story_party(PszOffice *o,uint32_t portraits,int speaker) {
    uint32_t fixed=o->opening, live=story_portraits(portraits,speaker);
    /* The children are hiding after the Paru fight until they call out. */
    if ((live&MILLIO_CYAN) && !strcmp(o->script,"sq06_ev04.zbb")) live|=MILLIO_CYAN;
    uint32_t exclude=o->remote|(o->guild_party?GRAY_PRESENT:0);
    fixed&=~exclude;
    live&=~exclude;
    for (int pass=0;pass<2;pass++) {
        uint32_t cast=pass?live:fixed;
        for (int id=1;id<32;id++) {
            if (!(cast&(1u<<id))) continue;
            int slot=-1;
            for (int k=0;k<(int)SDL_arraysize(o->actors);k++) {
                int prev=o->actors[k];
                if (prev==id) { slot=-1; break; }
                if (!prev) { slot=k; break; }
                if (!((fixed|live)&(1u<<prev))) slot=k;
            }
            if (slot<0) continue;
            o->actors[slot]=id;
            o->walk_start[slot]=pass && o->party_seen?SDL_GetTicks():0;
        }
    }
    o->staged=o->backdrop==STORY_FIELD?o->field_bg:-o->backdrop;
    if (speaker) o->party_seen=1;
}

/* A character who actually arrives during a conversation walks into
 * frame. Track the head during the approach, including on reply pages. */
static SDL_Point story_guest(PszOffice *o,SDL_Rect vp,int slot,float x,float z,float angle,float t,int speaking) {
    OfficeScene *s=&o->scene;
    int id=o->actors[slot];
    CityActor a=city_actor(id);
    uint32_t elapsed=SDL_GetTicks()-o->walk_start[slot];
    int leaving=(o->departing&(1u<<id))!=0;
    if (leaving && elapsed>=650) return (SDL_Point){vp.x+vp.w/2,vp.y};
    int walk=(leaving || o->walk_start[slot]) && elapsed<650 && a.mesh!=18;
    if (walk) {
        float u=leaving?elapsed/650.f:1-elapsed/650.f;
        OfficeVertex spot=office_project(s,x,0,z);
        int side=spot.x<s->w*.5f?-1:1;
        float edge=(side<0?-s->w*.04f:s->w*1.04f);
        if (spot.z>0) x+=u*(edge-spot.x)/(spot.z*s->h*s->cam.zoom);
        float facing=side*(leaving?1.5708f:-1.5708f);
        angle+=(facing-angle)*SDL_min(1.f,u*4);
    } else o->walk_start[slot]=0;
    office_shadow(s,x,0,z);
    office_draw_mesh(s,a.mesh,x,0,z,angle,walk || (a.mesh==18 && speaking),t*(walk?1.12f:.47f)+id*.29f);
    SDL_Point head=story_head(s,vp,x,a.height,z);
    head.x=SDL_clamp(head.x,vp.x+4,vp.x+vp.w-4);
    return head;
}

#include "psz_story_landing.h"
#include "psz_story_snow.h"
#include "psz_story_actions.h"

static void story_field(PszOffice *o,SDL_Renderer *r,SDL_Rect vp,const PszFrontendUiState *fe,
                        int id,const char *line,int room) {
    OfficeScene *s=&o->scene;
    /* ov004's walking view looks at y=1.5 from five units away. Use
     * the same view in boss rooms until the battle camera takes over. */
    OfficeCamera c={0,2.47534f,4.90332f,.19635f,1.23793f,.50f};
    if (!office_begin(s,r,vp,c,room)) return;
    /* A direct arena entry can start on Sarisa's return without loading
     * e17. The US script has different openings for the player's answers. */
    if (!o->party_seen && line && o->field_bg==19 && !strcmp(o->script,"st01n_ev06.zbb") &&
        (strstr(line,"Sorry to keep you waiting.") || strstr(line,"I came running") || strstr(line,"You've got courage")))
        o->opening|=KAI_PRESENT;
    /* Sarisa sees him well before the first Reve portrait. */
    if (o->action.scene==ACT_BASE && line && (strstr(line,"That voice!") || strstr(line,"Reve?!")))
        o->opening|=o->script[4]=='h'?REVE_PRESENT:KAI_PRESENT;
    if (o->action.scene==ACT_WARNING && line && strstr(line,"C-Captain Reve"))
        o->opening|=REVE_PRESENT;
    story_party(o,fe->story_cast,id);
    if (o->landing) {
        story_landing(o,r,vp,fe,line);
        o->handoff=HANDOFF_ARMED;
        o->last_story_tick=SDL_GetTicks();
        return;
    }
    /* Keep departing actors' spots reserved through any lingering
     * portraits so they cannot rejoin the group before the battle. */
    uint32_t leave=0;
    if (!o->departing && id==2 && line) {
        if (o->side_quest==6 && !strcmp(o->script,"sq06_ev03.zbb") && strstr(line,"unsprung traps"))
            leave=MILLIO_CYAN;
        if (o->action.scene==ACT_DRAGON_RETURN && strstr(line,"Someone you two know?"))
            leave=REVE_PRESENT;
    }
    if (leave) {
        o->departing=leave;
        for (int k=0;k<(int)SDL_arraysize(o->actors);k++)
            if (o->departing&(1u<<o->actors[k])) o->walk_start[k]=SDL_GetTicks();
    }
    uint32_t now=SDL_GetTicks();
    float t=now*.001f;
    SDL_Point head={vp.x+vp.w/2,vp.y};
    FieldPoses poses={0};
    if (o->snow) {
        head=story_snow(o,vp,fe,line);
    } else {
        act_field(o,&poses,id,line,now);
        if (s->hildegao) draw_approach(o,&poses,now);
        if (poses.threat.set) draw_encounter(s,&poses,now);
        StoryPose *bodies[]={&poses.shell,&poses.spare};
        for (size_t i=0;i<SDL_arraysize(bodies);i++) {
            StoryPose *shell=bodies[i];
            if (!shell->set) continue;
            office_shadow(s,shell->x,0,shell->z);
            office_draw_mesh(s,OGI_BODY,shell->x,0,shell->z,shell->yaw,0,0);
        }
        StoryPose *p=&poses.role[0];
        if (s->has_residents && (unsigned)fe->cc_mag_col<5)
            office_draw_mesh(s,MARKET_MAG+fe->cc_mag_col,p->x+poses.mag_x,p->y+poses.mag_y,
                             p->z+poses.mag_z,field_turn,0,t*.65f);
        office_shadow(s,p->x,0,p->z);
        story_player(s,fe,p->x,p->y,p->z,p->set?p->yaw:-.9f,
                     p->set?p->motion:HUNTER_SPAWN,p->set?p->phase:t*.5f);
    }
    /* Stagger the two outer positions so even a four-person party
     * remains visible at 4:3 without moving the camera. */
    static const float spots[][3]={
        {-1.10f,.88f,2.24f}, {1.02f,-.62f,-1.15f},
        {-2.60f,-1.05f,1.22f}, {2.55f,-1.15f,-1.18f},
        {-1.60f,-3.0f,1.05f}, {2.31f,-3.0f,-1.05f}
    };
    for (int k=0;k<(int)SDL_arraysize(o->actors);k++) {
        int actor=o->actors[k];
        if (!actor || (o->snow && actor==1)) continue;
        const StoryPose *pose=&poses.role[actor];
        if (pose->hidden) continue;
        if (pose->set) {
            SDL_Point tip=act_guest(s,vp,actor,pose);
            if (actor==story_actor(id)) head=tip;
            continue;
        }
        float x,z,yaw;
        if (o->field_bg==51 || (o->field_bg==43 && (!strncmp(o->script,"st07",4) || o->side_quest==14))) {
            /* Reunion and mirror scenes can put six guests in one shot. */
            int side=k%2?1:-1;
            x=side*(.83f+.79f*(k/2)); z=-.90f+.26f*(k/2); yaw=-side*1.30f;
        } else {
            x=spots[k][0]; z=spots[k][1]; yaw=spots[k][2];
        }
        SDL_Point tip=story_guest(o,vp,k,x,z,yaw,t,0);
        if (actor==story_actor(id)) head=tip;
    }
    act_effects(o,&poses,now);
    if (office_present(s,r,vp) && line)
        story_balloon(s,r,vp,line,fe->story_visible,head);
    if (line || o->handoff!=HANDOFF_BOSS_BLACK) o->handoff=HANDOFF_ARMED;
    o->last_story_tick=SDL_GetTicks();
}

static void story_city(PszOffice *o, SDL_Renderer *r, SDL_Rect vp, const PszFrontendUiState *fe,
                       int id, const char *line) {
    OfficeScene *s=&o->scene;
    int guild=o->backdrop==STORY_GUILD;
    int entrance=o->intro && o->intro==o->backdrop;
    id=story_actor(id);
    if (guild && (id==GRAY_SPEAKER || (fe->story_cast&GRAY_PRESENT)))
        o->guild_party|=GRAY_PRESENT;
    int gray=guild && o->guild_party;
    int counter=guild && !entrance && !gray;
    OfficeCamera c=gray ? (OfficeCamera){-2.95f,2.80f,-3.52f,.17f,1.25f,.50f} :
                   counter ? (OfficeCamera){0,3.25f,5.6f,.215f,1.14f,.50f} : s->market;
    int room=counter?20:guild?GUILD_ENTRY:19;
    if (!office_begin(s,r,vp,c,room)) return;
    float t=SDL_GetTicks()*.001f;
    city_residents(s,guild,gray,t);
    if (entrance) {
        /* Kai stays in place even after ov017 closes his portrait. */
        o->handoff=HANDOFF_ARMED;
        o->last_story_tick=SDL_GetTicks();
    }
    int alarm=o->action.scene==ACT_ALARM && !guild;
    if (alarm && line) {
        if (strstr(line,"No. No, NO!")) action_cue(&o->action,1,SDL_GetTicks());
        if (strstr(line,"the details can wait")) action_cue(&o->action,2,SDL_GetTicks());
    }
    story_party(o,fe->story_cast,id);
    SDL_Point head=gray && id==GRAY_SPEAKER ?
        story_head(s,vp,gray_x,city_actor(GRAY_SPEAKER).height,gray_z) :
        (SDL_Point){vp.x+vp.w/2,vp.y};
    float px=gray?-2.94f:counter?-.58f:0, pz=gray?-8.94f:counter?.62f:0;
    if (entrance && s->has_residents && (unsigned)fe->cc_mag_col<5)
        office_draw_mesh(s,MARKET_MAG+fe->cc_mag_col,0,0,0,0,0,t*.65f);
    int dismount=o->action.scene==ACT_DISMOUNT;
    if (dismount && line && strstr(line,"let me off here")) action_cue(&o->action,1,SDL_GetTicks());
    float age=dismount && o->action.cue?(SDL_GetTicks()-o->action.start)*.001f:0;
    float off=landing_ease((age-.31f)/.8f);
    if (dismount) {
        px=-.17f-.23f*off;
        pz=.29f;
    }
    office_shadow(s,px,0,pz);
    story_player(s,fe,px,0,pz,dismount?-1.72f:gray?-2.2f:counter?2.23f:1.79f,
                 dismount && off<1 ? MOTION_AID : gray || counter ? HUNTER_IDLE : HUNTER_SPAWN,
                 dismount && off<1?.42f*sinf(off*3.14159f):t*.5f);
    for (int k=0;k<(int)SDL_arraysize(o->actors);k++) {
        int actor=o->actors[k];
        if (!actor) continue;
        static const float counter_spots[][3]={
            {.71f,-.38f,-.91f},{-1.50f,-1.02f,.62f},{1.97f,-1.35f,-1.12f},
            {-2.84f,-1.45f,1.22f},{2.75f,-2.1f,-1.1f},{-3.73f,-2.0f,1.1f}
        };
        static const float gray_spots[][3]={
            {-1.49f,-10.02f,-1.40f},{-2.23f,-11.35f,-.93f},{-3.70f,-11.5f,.52f},
            {-.47f,-10.58f,-1.40f},{-5.42f,-10.67f,1.4f},{-1.10f,-12.3f,-.9f}
        };
        const float *spot=gray?gray_spots[k]:counter_spots[k];
        float x=spot[0],z=spot[1],angle=spot[2];
        if ((!guild || entrance) && !k) { x=1.36f; angle=-1.26f; }
        if (dismount && actor==21) {
            StoryPose girl=act_idle(.24f+.9f*off,.34f,-1.72f,t);
            girl.y=.78f*(1-off);
            girl.head=-.49f*(1-off);
            if (off<1) act_pose(&girl,MOTION_RIDE,1-off);
            SDL_Point tip=act_guest(s,vp,actor,&girl);
            if (id==actor) head=tip;
            continue;
        }
        if (dismount && actor==19) { x=2.35f; z=-1.28f; }
        if (alarm) {
            float age=(SDL_GetTicks()-o->action.start)*.001f;
            if (actor==3) x=2.73f;
            if (actor==7) { x=-2.8f; z=-1.33f; }
            if (actor==8) { x=3.75f; z=-.36f; }
            if (actor==1 && o->action.cue==1 && age<.75f) {
                StoryPose recoil=act_idle(x,z,angle,t);
                act_pose(&recoil,MOTION_RECOIL,age/.75f);
                SDL_Point tip=act_guest(s,vp,actor,&recoil);
                if (actor==id) head=tip;
                continue;
            }
            if (actor!=7 && o->action.cue==2)
                angle=act_angle(angle,atan2f(-2.84f-x,-1.45f-z),landing_ease(age/.37f));
        }
        if ((actor==2 || actor==3) && o->action.scene==ACT_CARRY) {
            /* Kai brings the head to Nicolas at the Guild. */
            if (actor==2) {
                office_shadow(s,1.44f,0,-.47f);
                office_draw_mesh(s,16,1.44f,0,-.47f,-1.53f,MOTION_CARRY,1);
                if (id==actor) head=story_head(s,vp,1.44f,1.81f,-.47f);
            } else {
                office_draw_mesh(s,OGI_HEAD,1.f,1.05f,-.46f,-1.53f,0,0);
                if (id==actor) head=story_head(s,vp,1,1.41f,-.46f);
            }
            continue;
        }
        int speaking=actor==id && line && fe->story_visible<(int)strlen(line);
        SDL_Point tip=story_guest(o,vp,k,x,z,angle,t,speaking);
        if (id==actor) head=tip;
    }
    if (office_present(s,r,vp) && line)
        story_balloon(s,r,vp,line,fe->story_visible,head);
}

static void story_black(SDL_Renderer *r, SDL_Rect vp, int alpha) {
    SDL_BlendMode previous;
    SDL_GetRenderDrawBlendMode(r,&previous);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    fe_fill_rect(r,vp.x,vp.y,vp.w,vp.h,0,0,0,alpha);
    SDL_SetRenderDrawBlendMode(r,previous);
}

/* In an arena ov004 starts its camera track as soon as ov017 releases
 * control. Use the event's closing brightness ramp for the fade-out so
 * the regular handoff never replays a party frame over the boss intro. */
static void story_boss_close(PszOffice *o, SDL_Renderer *r, SDL_Rect vp,
                             const PszFrontendUiState *fe, uint16_t bright) {
    /* The first Photon Eraser flash leads to a plate, not combat. */
    if (o->action.scene==ACT_ERASER && o->action.cue==1) return;
    int white=(bright>>14)==1 ? SDL_min(16,bright&31) : 0;
    /* These mid-dialogue plates follow a field fade to black. Mask only
     * the incoming white ramp. Later flashes and the actual intro belong
     * to the native scene again once the illustration has settled. */
    if (o->plate_fade) {
        if (!o->backdrop && white) {
            story_black(r,vp,white*255/16);
            return;
        }
        o->plate_fade=0;
    }
    /* The first b13 fade in the Newman rematch leads to e43. Cover
     * both ends of the illustration with the same fade as the field,
     * without arming a battle transition during Reve's conversation. */
    if (o->action.scene==ACT_DRAGON_RETURN && o->field_bg==13 &&
        (!o->action.cue || !o->backdrop || (white && !o->boss_page_seen))) {
        if (white) story_black(r,vp,white*255/16);
        return;
    }
    if (!o->handoff || !o->boss_room || o->backdrop!=STORY_FIELD ||
        o->field_bg!=o->boss_room) return;
    if (fe->msg_text[0] || fe->item_count) {
        if (!white) o->boss_page_seen=1;
        return;
    }
    if (!o->boss_page_seen || !fe->story_between || !white) return;
    story_black(r,vp,white*255/16);
    if (white==16) o->handoff=HANDOFF_BOSS_BLACK;
}

/* Fade the last 3D frame to black, hold through the white load screen,
 * then reveal the playable scene. Never blend Kai into the field view. */
static void story_handoff(PszOffice *o, SDL_Renderer *r, SDL_Rect vp,
                          const PszFrontendUiState *fe, int ready) {
    enum { FADE_MS=130, BLACK_MS=50 };
    if (!o->handoff || fe->gs==12) return;
    uint32_t now=SDL_GetTicks();
    if (fe->gs!=1 || fe->hud_id>0 || (o->backdrop!=STORY_FIELD && o->intro!=o->backdrop) ||
        now-o->last_story_tick>1500 || !o->scene.texture) {
        o->handoff=HANDOFF_NONE;
        return;
    }
    if (o->handoff==HANDOFF_BOSS_BLACK) {
        if (!ready) {
            story_black(r,vp,255);
            return;
        }
        o->reveal_start=now;
        o->handoff=HANDOFF_FADE_IN;
    }
    if (o->handoff==HANDOFF_ARMED) {
        o->fade_start=now;
        o->handoff=HANDOFF_FADE_OUT;
    }
    uint32_t elapsed=now-o->fade_start;
    int alpha=255;
    if (o->handoff==HANDOFF_FADE_OUT && elapsed<FADE_MS) {
        SDL_RenderCopy(r,o->scene.texture,NULL,&vp);
        alpha=elapsed*255/FADE_MS;
    } else if (o->handoff==HANDOFF_FADE_IN || (elapsed>=FADE_MS+BLACK_MS && ready)) {
        if (o->handoff==HANDOFF_FADE_OUT) {
            o->reveal_start=now;
            o->handoff=HANDOFF_FADE_IN;
        }
        elapsed=now-o->reveal_start;
        if (elapsed>=FADE_MS) {
            o->handoff=HANDOFF_NONE;
            return;
        }
        alpha=255-elapsed*255/FADE_MS;
    }
    story_black(r,vp,alpha);
}

/* One floating window. Each row corresponds to one ov017 reply. Use the
 * game cursor directly, including the initial period with no selection. */
static void story_replies(PszOffice *o, SDL_Renderer *r, SDL_Rect vp, const PszFrontendUiState *fe) {
    OfficeScene *s=&o->scene;
    int n=fe->item_count;
    if (n<1 || n>6 || !s->font) return;
    const char *rows[6], *p=fe->story_choices;
    int len[6], widest=1;
    for (int i=0;i<n;i++) {
        int width=0;
        rows[i]=p;
        while (*p && *p!='\n') width+=s->advance[story_glyph(*p++)];
        len[i]=(int)(p-rows[i]);
        widest=SDL_max(widest,width);
        if (*p) p++;
    }
    int size=SDL_min(vp.h/20,vp.w*31/100*48/(widest+90));
    size=SDL_max(size,SDL_min(vp.h/28,vp.w*46/100*48/(widest+90)));
    size=SDL_max(1,size);
    int pad=SDL_max(3,size/4), row=size+2*pad;
    int w=SDL_max(vp.w/5,(widest*size+47)/48+2*size), h=n*row+2*pad;
    int x=vp.x+vp.w-vp.w/36-w;
    /* Wide replies would cover Kai on the right at the spawn camera. */
    int left=(s->room==19 || (s->room==GUILD_ENTRY && !o->guild_party))
             && x<vp.x+vp.w*73/100;
    if (left) x=vp.x+vp.w/36;
    int y=vp.y+SDL_min(vp.h*(left?75:61)/100-h/2,vp.h-h-pad*3);
    if (s->room>=FIELD_FIRST && o->actors[1]) {
        /* The second speaker occupies the right side at eye level. */
        y=vp.y+vp.h-h-pad*3;
    }
    if (s->room==1) {
        /* Use the front of the desk, below Dairon's hands. */
        x=vp.x+(vp.w-w)/2;
        y=vp.y+SDL_min(vp.h*78/100-h/2,vp.h-h-pad*3);
    }
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    fe_fill_rect(r,x+pad/2,y+pad/2,w,h,0,6,19,115);
    fe_fill_rect(r,x,y,w,h,11,30,59,226);
    fe_draw_rect(r,x,y,w,h,109,196,246,255);
    fe_draw_rect(r,x+2,y+2,w-4,h-4,161,224,255,150);
    for (int i=0;i<n;i++) {
        int top=y+pad+i*row, on=i==fe->cursor;
        if (on) {
            fe_fill_rect(r,x+pad,top,w-pad*2,row,246,177,42,255);
            fe_fill_rect(r,x+pad,top,w-pad*2,row/2,255,217,94,136);
            fe_draw_rect(r,x+pad,top,w-pad*2,row,255,230,157,240);
            int cy=top+row/2;
            for(int j=-pad;j<=pad;j++)
                fe_fill_rect(r,x+pad*2,cy+j,pad+1-abs(j),1,19,36,61,255);
        } else if (i && i-1!=fe->cursor) {
            fe_fill_rect(r,x+2*pad,top,w-4*pad,1,153,208,252,102);
        }
        story_text(s,r,x+size,top+pad,size,rows[i],len[i],!on);
    }
}

/* The window stays up for several frames after a selection. Start the
 * gesture on the acceptance edge and finish it across message changes. */
static void story_response(PszOffice *o, const PszFrontendUiState *fe) {
    uint32_t now=SDL_GetTicks();
    int accept=fe->story_confirmed && !o->confirmed;
    o->confirmed=fe->story_confirmed;
    if (!o->confirmed) o->acting=0;
    if (accept && fe->cursor>=0 && fe->cursor<fe->item_count) {
        const char *row=fe->story_choices;
        for (int i=0;i<fe->cursor;i++) {
            const char *next=strchr(row,'\n');
            if (!next) return;
            row=next+1;
        }
        char reply[sizeof(fe->story_choices)];
        size_t len=strcspn(row,"\n");
        memcpy(reply,row,len);
        reply[len]=0;
        o->gesture=REPLY_NONE;
        o->gesture_start=now;
        if (!strncmp(reply,"Nod ",4) || !strcmp(reply,"Nod.") || !strcmp(reply,"Agree.") ||
            !strcmp(reply,"Exchange subtle nods with Kai.")) {
            o->gesture=(!strcmp(reply,"Nod energetically.") || !strcmp(reply,"Nod vigorously.") ||
                        !strcmp(reply,"Nod enthusiastically.") || !strcmp(reply,"Nod eagerly.")) ?
                        REPLY_EAGER:REPLY_NOD;
        } else if (!strncmp(reply,"Shake head ",11) || !strcmp(reply,"Shake your head.")) {
            o->gesture=REPLY_SHAKE;
        } else if (!strncmp(reply,"Cock your head ",15) || !strncmp(reply,"Tilt head",9)) {
            o->gesture=REPLY_TILT;
        } else if (o->snow==SNOW_AWAKENING && !strcmp(reply,"Just give me five more minutes.")) {
            o->gesture=REPLY_DROWSY;
        }
        if (o->snow==SNOW_THROW && o->beat==SNOW_WAIT && !strcmp(reply,"Throw a snowball at her.")) {
            o->acting=1;
            o->beat=SNOW_SCOOP;
            o->beat_start=now;
        }
        if (o->snow==SNOW_AWAKENING && o->beat==CAST_ASLEEP && !strcmp(reply,"I can hear you.")) {
            o->acting=1;
            o->beat=CAST_WAKE;
            o->beat_start=now;
        }
    }
    if (!o->gesture) return;
    uint32_t elapsed=now-o->gesture_start;
    if (o->gesture>=REPLY_SHAKE) {
        float t=elapsed/(o->gesture==REPLY_DROWSY?1200.f:800.f);
        if (t>=1) o->gesture=REPLY_NONE;
        else if (o->gesture==REPLY_SHAKE)
            o->scene.head_yaw=.55f*sinf(t*3.141593f)*sinf(t*12.56637f);
        else {
            float hold=landing_ease(t*3)-landing_ease((t-.65f)/.35f);
            if (o->gesture==REPLY_TILT) o->scene.head_roll=.33f*hold;
            else o->scene.nod_pitch=.46f*hold;
        }
        return;
    }
    int strong=o->gesture==REPLY_EAGER;
    uint32_t beat=strong?310:470;
    if (elapsed>=beat*(strong?2:1)) {
        o->gesture=REPLY_NONE;
        return;
    }
    float arc=sinf(3.141593f*(elapsed%beat)/beat);
    o->scene.nod_pitch=arc*arc*(strong?(elapsed<beat?.42f:.32f):.19f);
}

static int story_ensure_font(OfficeScene *s, SDL_Renderer *r) {
    if (s->font) return 1;
    if (!s->pack) return 0;
    s->font=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,768,288);
    if (!s->font) return 0;
    SDL_UpdateTexture(s->font,NULL,s->atlas,768*4);
    SDL_SetTextureBlendMode(s->font,SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(s->font,SDL_ScaleModeLinear);
    return 1;
}

static void story_render_inline_npc(PszOffice *o, SDL_Renderer *r, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!o->scene.pack || !story_ensure_font(&o->scene,r)) return;
    const char *line=fe->msg_text[0]?fe->msg_text:NULL;
    if (line) {
        SDL_Point head={vp.x+vp.w*51/100,vp.y+vp.h*43/100};
        if (fe->story_head_x>0 && vp.w>0 && vp.h>0) {
            float aspect=(float)vp.w/(float)vp.h;
            float nx=((float)(fe->story_head_x-10000)/1000.f)/aspect;
            float ny=(float)fe->story_head_y/1000.f;
            head.x=SDL_clamp(vp.x+(int)(vp.w*(0.5f+0.5f*nx)),vp.x+vp.w*15/100,vp.x+vp.w*85/100);
            head.y=SDL_clamp(vp.y+(int)(vp.h*(0.5f-0.5f*ny)),vp.y+vp.h*26/100,vp.y+vp.h*62/100);
        }
        story_balloon(&o->scene,r,vp,line,fe->story_visible,head);
    }
    if (fe->item_count) {
        o->scene.room=0;
        story_replies(o,r,vp,fe);
    }
}

static void story_render(PszOffice *o, SDL_Renderer *r, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!o->scene.pack) return;
    /* e30 establishes why Kai is cut off. Return to the same switch
     * for his aborted run, with the three travellers still in place. */
    if (!o->backdrop && o->action.scene==ACT_SWITCH && o->field_bg==31 &&
        strstr(fe->msg_text,"I'm on my way!")) {
        o->backdrop=STORY_FIELD;
        action_cue(&o->action,1,SDL_GetTicks());
    }
    story_action_reply(&o->action,fe,SDL_GetTicks());
    /* The recovery prompt sits on the Trinity plate. Show the knocked
     * down party again until her reaction finishes, then resume the plate. */
    if (o->action.scene==ACT_ERASER && o->field_bg==49 && o->action.cue==1) {
        if (!o->backdrop && fe->item_count && strstr(fe->story_choices,"Stand again undaunted.")) {
            o->backdrop=STORY_FIELD;
            o->remote|=1u<<23;
        } else if (o->action.answer && *fe->msg_text && fe->story_speaker==23 &&
                   !strstr(fe->msg_text,"How utterly senseless")) {
            o->backdrop=0;
            action_cue(&o->action,2,SDL_GetTicks());
        }
    }
    if (!o->backdrop) return;
    int room=0;
    if (o->backdrop==STORY_FIELD) {
        room=office_field_room(&o->scene,o->field_bg,o->side_quest);
        if (!room) return; /* older pack: leave the whole native event visible */
    }
    const char *line=fe->msg_text[0]?fe->msg_text:NULL;
    if (line) {
        o->shot=fe->story_speaker;
    } else if (fe->story_between || fe->item_count) {
        if (o->shot<1 || o->shot>=32 || !(fe->story_cast&(1u<<o->shot))) o->shot=0;
    } else {
        return; /* the game owns the backlog and scripted effects */
    }
    int id=o->shot;
    story_response(o,fe);
    /* ov017 holds the confirmed window throughout the entire snowball
     * effect. Clear the accepted question so the action has the frame. */
    int clear_reply=(o->acting && SDL_GetTicks()-o->gesture_start>=150) ||
        (o->action.accepting && SDL_GetTicks()-o->action.accepted>=150);
    if (clear_reply) line=NULL;
    if (o->backdrop==STORY_SYSTEM) {
        if (!fe->item_count) return;
        /* A standalone save prompt has no speaker or location. */
        if (!office_begin(&o->scene,r,vp,(OfficeCamera){0},0)) return;
        fe_fill_rect(r,vp.x,vp.y,vp.w,vp.h,9,19,35,255);
        if (line) story_balloon(&o->scene,r,vp,line,fe->story_visible,
                                 (SDL_Point){vp.x+vp.w/2,vp.y});
    } else if (o->backdrop==STORY_OFFICE) {
        office_render(o,r,vp,fe,id,line,fe->story_visible);
    } else if (room) {
        story_field(o,r,vp,fe,id,line,room);
    } else {
        story_city(o,r,vp,fe,id,line);
    }
    o->scene.nod_pitch=o->scene.head_yaw=o->scene.head_roll=0;
    if (fe->item_count && !clear_reply) story_replies(o,r,vp,fe);
}
#endif
