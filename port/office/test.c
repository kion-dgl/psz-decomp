/* Headless desktop test. Requires a locally baked pack, no ROM or save. */
#include <assert.h>
#include <stdio.h>
#include "psz_setup_ui.h"
#include "psz_frontend_ui.h"
static uint32_t ticks;
#define SDL_GetTicks() ticks
#include "psz_story.h"
#undef SDL_GetTicks

static PszOffice office;
static PszShopUiState shop={.active=1,.view_mode=1,.office=1};
static PszFrontendUiState fe={.gs=1,.active_slot=0};
static SDL_Surface *screen;
static SDL_Renderer *renderer;
static SDL_Texture *icons[4][8];

static uint32_t region(SDL_Rect rc) {
    SDL_RenderFlush(renderer);
    const uint32_t *px=screen->pixels;
    uint32_t hash=0;
    for (int y=rc.y;y<rc.y+rc.h;y++)
        for (int x=rc.x;x<rc.x+rc.w;x++) hash=hash*31u+px[y*screen->pitch/4+x];
    return hash;
}

static void test_handoff(SDL_Rect vp) {
    OfficeCamera spawn=office.scene.cam;
    assert(office.handoff);
    fe.gs=1;
    /* Simulate a white load screen, then a ready field. The screen
     * must reach full black even on a field loaded in one frame. */
    for (int ms=0;ms<=480;ms+=10) {
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        SDL_RenderClear(renderer);
        int ready=office.backdrop==STORY_GUILD || ms>=330;
        story_handoff(&office,renderer,vp,&fe,ready);
        uint32_t sample=region((SDL_Rect){vp.w/2,vp.h/2,1,1})&0xffffff;
        if (!ms) assert(sample && sample!=0xffffff);
        if (ms>=130 && (ms<=180 || !ready)) assert(!sample);
        if (ms==390 && office.backdrop==STORY_MARKET) assert(sample && sample!=0xffffff);
        if (ms==480) assert(!office.handoff && sample==0xffffff);
        assert(!memcmp(&office.scene.cam,&spawn,sizeof(spawn)));
        ticks+=10;
    }
    fe.gs=12;
    office.intro=0;
}

static void test_nod(SDL_Rect vp) {
    SDL_Rect head={518,251,116,95}, feet={525,471,114,104};
    strcpy(fe.story_choices,"Nod energetically.\nNod vaguely.\n");
    for (int i=0;i<2;i++) {
        fe.cursor=i;
        story_render(&office,renderer,vp,&fe);
        assert(!office.gesture);
        fe.story_confirmed=1;
        story_render(&office,renderer,vp,&fe);
        uint32_t start=ticks;
        assert(office.gesture==2-i && office.gesture_start==start);
        ticks+=155;
        story_render(&office,renderer,vp,&fe);
        assert(office.gesture_start==start);
        uint32_t moving=region(head), planted=region(feet);
        int nod=office.gesture;
        office.gesture=0;
        story_render(&office,renderer,vp,&fe);
        assert(region(head)!=moving && region(feet)==planted);
        office.gesture=nod;
        fe.story_confirmed=0;
        fe.item_count=0;
        ticks=start+500;
        story_render(&office,renderer,vp,&fe);
        assert(office.gesture==(i?0:2));
        ticks=start+650;
        story_render(&office,renderer,vp,&fe);
        assert(!office.gesture);
        fe.item_count=2;
    }
    static const struct { const char *text; int gesture; } cases[]={
        {"Agree.", REPLY_NOD}, {"Shake your head.", REPLY_SHAKE},
        {"Shake head no.", REPLY_SHAKE}, {"Cock your head inquisitively.", REPLY_TILT},
        {"Tilt head, puzzled.", REPLY_TILT}, {"Exchange subtle nods with Kai.", REPLY_NOD}
    };
    for (int i=0;i<(int)SDL_arraysize(cases);i++) {
        snprintf(fe.story_choices,sizeof(fe.story_choices),"Remain silent.\n%s\n",cases[i].text);
        fe.cursor=1;
        fe.story_confirmed=0;
        story_render(&office,renderer,vp,&fe);
        assert(!office.gesture);
        fe.story_confirmed=1;
        story_render(&office,renderer,vp,&fe);
        assert(office.gesture==cases[i].gesture);
        ticks+=280;
        story_render(&office,renderer,vp,&fe);
        uint32_t moving=region(head), planted=region(feet);
        office.gesture=0;
        story_render(&office,renderer,vp,&fe);
        assert(!office.gesture && region(head)!=moving && region(feet)==planted);
        assert(!office.scene.head_roll && !office.scene.head_yaw && !office.scene.nod_pitch);
    }
    fe.story_confirmed=0;
    story_render(&office,renderer,vp,&fe);
    strcpy(fe.story_choices,"Yes\nNo\n");
    fe.story_confirmed=1;
    story_render(&office,renderer,vp,&fe);
    assert(!office.gesture);
    fe.story_confirmed=0;
    fe.cursor=0;
}

static void test_city(SDL_Rect vp) {
    story_location(&office,"event/script/st01h_ev00.zbb");
    story_location(&office,"event/background/b01.ntft");
    fe.story_between=0;
    fe.story_speaker=2;
    fe.story_cast=4;
    fe.story_position=2;
    strcpy(fe.story_name,"Kai");
    strcpy(fe.msg_text,"Are you ready?");
    fe.story_visible=(int)strlen(fe.msg_text);
    fe.item_count=2;
    strcpy(fe.story_choices,"Yes\nNo\n");
    fe.cursor=0;
    story_render(&office,renderer,vp,&fe);
    assert(office.actors[0]==2 && office.scene.room==19);
    /* ov004 aims at y=1.5 above the spawn. The foot anchor is just
     * below 85% of the viewport on both 4:3 and widescreen displays. */
    OfficeScene *s=&office.scene;
    OfficeVertex aim=office_project(s,0,1.5f,0), foot=office_project(s,0,0,0);
    assert(fabsf(aim.x-s->w*.5f)<.1f && fabsf(aim.y-s->h*.5f)<.1f);
    assert(fabsf(foot.y/s->h-.857f)<.004f);
    SDL_Rect people={210,270,560,300}, menu={900,300,210,200};
    SDL_Rect children={212,277,280,118};
    uint32_t residents=region(children);
    uint32_t crowd=region(people), first=region(menu);
    fe.cursor=1;
    story_render(&office,renderer,vp,&fe);
    assert(region(menu)!=first && region(people)==crowd);
    ticks=1400;
    story_render(&office,renderer,vp,&fe);
    assert(region(people)!=crowd && fe.cursor==1 && region(children)!=residents);
    if (s->has_residents) {
        SDL_Rect mag={475,229,58,90};
        uint32_t colors[5];
        for (int i=0;i<5;i++) {
            fe.cc_mag_col=i;
            story_render(&office,renderer,vp,&fe);
            colors[i]=region(mag);
            for (int j=0;j<i;j++) assert(colors[i]!=colors[j]);
        }
        fe.cc_mag_col=0;
    }
    /* A long response window must stay off the lead actor. */
    SDL_Rect kai={732,274,96,275};
    uint32_t speaker=region(kai);
    strcpy(fe.story_choices,"I won't forsake my friends.\nI'll fight to save mankind.\n");
    story_render(&office,renderer,vp,&fe);
    assert(region(kai)==speaker);
    test_nod(vp);
    fe.cc_head=2; fe.slots[0].class_id=1;
    test_nod(vp);
    fe.cc_head=0; fe.slots[0].class_id=0;
    test_handoff(vp);
    fe.item_count=6;
    strcpy(fe.story_choices,"One\nTwo\nThree\nFour\nFive\nPrevious page\n");
    for (int i=0;i<6;i++) {
        fe.cursor=i;
        story_render(&office,renderer,(SDL_Rect){0,0,800,600},&fe);
        assert(fe.cursor==i && office.actors[0]==2);
        foot=office_project(s,0,0,0);
        assert(fabsf(foot.x-s->w*.5f)<.1f && fabsf(foot.y/s->h-.857f)<.004f);
    }
    fe.item_count=0;
    fe.story_speaker=1;
    fe.story_cast=6;
    story_render(&office,renderer,vp,&fe);
    assert(office.actors[0]==2 && office.shot==1);
    story_location(&office,"event/script/st01h_ev01.zbb");
    story_location(&office,"event/background/b04.ntft");
    fe.story_speaker=2;
    fe.story_cast=4;
    story_render(&office,renderer,vp,&fe);
    assert(s->room==GUILD_ENTRY && !memcmp(&s->market,&s->cam,sizeof(s->cam)));
    uint32_t actors=region(kai);
    fe.story_cast=fe.story_speaker=fe.msg_text[0]=0;
    fe.story_between=1;
    story_render(&office,renderer,vp,&fe);
    assert(office.actors[0]==2 && region(kai)==actors);
    test_handoff(vp);
    /* Gray is the floor NPC beside the crates. His first portrait is
     * alone, but Kai must be present through the entire exchange. */
    story_location(&office,"event/script/st01h_ev03.zbb");
    story_location(&office,"event/background/b04.ntft");
    strcpy(fe.msg_text,"Hello, Kai.");
    fe.story_visible=11;
    fe.story_speaker=14;
    fe.story_cast=1u<<14;
    story_render(&office,renderer,vp,&fe);
    assert(s->room==GUILD_ENTRY && office.shot==14 && office.actors[0]==2);
    assert(city_actor(14).mesh==27);
    OfficeCamera gray_cam=s->cam;
    SDL_Point tip=story_head(s,vp,gray_x,city_actor(14).height,gray_z);
    assert(tip.x<vp.w*2/5 && tip.y>vp.h/3);
    SDL_Rect tail={tip.x-14,tip.y-14,32,16};
    SDL_Rect gray={350,273,105,245}, partner={709,310,105,220};
    uint32_t bubble=region(tail), resident=region(gray), companion=region(partner);
    fe.story_speaker=2;
    fe.story_cast=4;
    story_render(&office,renderer,vp,&fe);
    assert(region(tail)!=bubble && region(gray)==resident && region(partner)==companion);
    fe.story_cast=fe.story_speaker=fe.msg_text[0]=0;
    story_render(&office,renderer,vp,&fe);
    assert(!memcmp(&s->cam,&gray_cam,sizeof(gray_cam)));
    assert(region(gray)==resident && region(partner)==companion);

    /* The walk-up uses a different background and has no companion. */
    story_location(&office,"event/script/npc22.zbb");
    story_location(&office,"event/background/b05.ntft");
    fe.story_cast=1u<<14;
    fe.story_speaker=14;
    strcpy(fe.msg_text,"Hello, Kai.");
    story_render(&office,renderer,vp,&fe);
    assert(!office.actors[0] && region(partner)!=companion);
    assert(region(gray)==resident && region(tail)==bubble);
    story_location(&office,"event/script/st01n_ev01.zbb");
    story_location(&office,"event/background/b04.ntft");
    fe.story_speaker=1;
    fe.story_cast=2;
    story_render(&office,renderer,vp,&fe);
    assert(s->room==20 && !office.guild_party && office.actors[0]==1);
}

static void test_valley(SDL_Rect vp) {
    OfficeScene *s=&office.scene;
    story_location(&office,"event/script/st01h_ev04.zbb");
    story_location(&office,"event/event/e04.ntft");
    assert(!office.backdrop && office.intro==0);
    story_location(&office,"event/background/b08.ntft");
    assert(office.backdrop==STORY_FIELD);
    fe.story_speaker=2;
    fe.story_cast=KAI_PRESENT;
    fe.story_between=0;
    fe.item_count=0;
    strcpy(fe.msg_text,"Welcome to Gurhacia Valley.");
    fe.story_visible=(int)strlen(fe.msg_text);
    story_render(&office,renderer,vp,&fe);
    if (!s->field_count) {
        /* Version 5 packs leave the original event and choices visible. */
        uint32_t original=region(vp);
        fe.item_count=2;
        strcpy(fe.story_choices,"Yes\nNo\n");
        story_render(&office,renderer,vp,&fe);
        assert(!office.handoff && region(vp)==original);
        return;
    }
    assert(s->room==FIELD_FIRST && office.actors[0]==2);
    OfficeVertex aim=office_project(s,0,1.5f,0), foot=office_project(s,0,0,0);
    assert(fabsf(aim.x-s->w*.5f)<.1f && fabsf(aim.y-s->h*.5f)<.1f);
    assert(fabsf(foot.y/s->h-.844f)<.004f);
    /* Kai joins gameplay behind and to the left of the hunter. Check
     * that the actor covers the trail on that side of the screen. */
    OfficeVertex kai=office_project(s,-1.1f,1.f,.88f);
    int pixel=(int)kai.y*s->w+(int)kai.x;
    assert(s->depth[pixel]>s->static_depth[pixel]);
    SDL_Rect actors={275,300,358,343}, menu={860,335,270,126};
    uint32_t pair=region(actors);
    fe.item_count=2;
    fe.cursor=0;
    strcpy(fe.story_choices,"Yes, let's review.\nNo, I remember.\n");
    story_render(&office,renderer,vp,&fe);
    uint32_t first=region(menu);
    fe.cursor=1;
    story_render(&office,renderer,vp,&fe);
    assert(region(menu)!=first && region(actors)==pair);
    fe.item_count=fe.story_cast=fe.story_speaker=fe.msg_text[0]=0;
    fe.story_between=1;
    story_render(&office,renderer,vp,&fe);
    assert(region(actors)==pair);

    story_location(&office,"event/script/tutorial_kai.zbb");
    story_location(&office,"event/background/b08.ntft");
    fe.item_count=5;
    fe.cursor=4;
    strcpy(fe.story_choices,"Action Palette\nAttack methods\nOther actions\nField rules\nExit\n");
    story_render(&office,renderer,vp,&fe);
    assert(s->room==FIELD_FIRST && office.actors[0]==2 && office.handoff);
    assert(region(actors)==pair);
    test_handoff(vp);
    story_location(&office,"event/script/st02n_ev04.zbb");
    story_location(&office,"event/background/b08.ntft");
    assert(office.backdrop==STORY_FIELD && !office.handoff && office.opening==HUNTER_PAIR);
}

static void test_fields(SDL_Rect vp) {
    OfficeScene *s=&office.scene;
    if (s->field_count<2) return; /* legacy v5 / v6 */
    fe=(PszFrontendUiState){.gs=12,.active_slot=0,.story_speaker=1,
        .story_cast=SARISA_PRESENT,.story_visible=50};
    strcpy(fe.msg_text,"Ready to go?");
    story_location(&office,"event/script/test.zbb");
    /* All seven fields have two entrances, two goals, a checkpoint
     * and an arena. The Shrine has a second arena. */
    for (int bg=8;bg<=52;bg++) {
        char file[64];
        snprintf(file,sizeof(file),"event/background/b%02d.ntft",bg);
        story_location(&office,file);
        story_render(&office,renderer,vp,&fe);
        assert(office.backdrop==STORY_FIELD && office.field_bg==bg);
        assert(s->room>=FIELD_FIRST && s->room==office_field_room(s,bg,0));
        assert(office.actors[0]==1 && !office.actors[1]);
        assert(office.handoff);
    }
    story_location(&office,"event/script/sq11_ev01.zbb");
    assert(office.field_bg==55 && office_field_room(s,55,11));
    /* Every quest-specific view must draw, including the separate
     * Wetlands water/sky mesh. Detect holes in the backdrop. */
    for (int i=0;i<s->field_count;i++) {
        int bg=s->fields[2*i], mask=s->fields[2*i+1];
        int side=0;
        while (mask && !(mask&(1<<side))) side++;
        int room=office_field_room(s,bg,side);
        assert(room==FIELD_FIRST+i);
        assert(office_begin(s,renderer,vp,s->cam,room));
        int holes=0;
        for (int j=0;j<s->w*s->h;j++) if (!s->static_depth[j]) holes++;
        assert(holes<s->w*s->h/1000);
    }
    story_location(&office,"event/script/sq05_ev03.zbb");
    story_location(&office,"event/background/b12.ntft");
    assert(office.side_quest==5 && office.field_bg==11);
    story_location(&office,"event/script/sq09_ev06.zbb");
    story_location(&office,"event/background/b49.ntft");
    assert(office.field_bg==49);
    story_location(&office,"event/script/sq09_ev07.zbb");
    story_location(&office,"event/background/b49.ntft");
    assert(office.side_quest==9 && office.field_bg==50);
    story_location(&office,"event/script/sq13_ev01.zbb");
    story_location(&office,"event/background/b28.ntft");
    story_render(&office,renderer,vp,&fe);
    assert(s->room==office_field_room(s,28,13) && s->room!=office_field_room(s,28,0));
    story_location(&office,"event/event/e04.ntft");
    assert(!office.backdrop && !office.handoff);
    story_location(&office,"event/background/b28.ntft");
    assert(office.field_bg==28 && office.side_quest==13);

    /* Both routes run the same tutorial with a reused b08 marker. */
    for (int cast=0;cast<2;cast++) {
        story_location(&office,cast?"event/script/st01c_ev02.zbb":"event/script/st01n_ev02.zbb");
        story_location(&office,cast?"event/background/b20.ntft":"event/background/b14.ntft");
        story_render(&office,renderer,vp,&fe);
        int room=s->room;
        assert(room==office_field_room(s,cast?20:14,0));
        for (int i=0;i<3;i++) story_location(&office,"event/script/tutorial_sarisa.zbb");
        story_location(&office,"event/background/b08.ntft");
        story_render(&office,renderer,vp,&fe);
        assert(s->room==room && office.actors[0]==1 && !office.actors[1]);
        test_handoff(vp);
    }
    story_location(&office,"event/script/st04s_ev02.zbb");
    story_location(&office,"event/background/b34.ntft");
    story_party(&office,SARISA_PRESENT|KAI_PRESENT,1);
    story_party(&office,(1u<<25)|(1u<<5),3);
    story_party(&office,0,26);
    assert(office.actors[0]==1 && office.actors[1]==2 &&
           office.actors[2]==3 && !office.actors[3]);
    story_location(&office,"event/background/b53.ntft");
    assert(!office.backdrop);
    story_location(&office,"event/script/st01h_ev00.zbb");
    story_location(&office,"event/background/b01.ntft");
    assert(!office.field_bg && !office.side_quest && office.backdrop==STORY_MARKET);
}

static void test_party(SDL_Rect vp) {
    if (office.scene.field_count<2) return;
    fe=(PszFrontendUiState){.gs=12,.story_speaker=1,.story_cast=SARISA_PRESENT,
                            .story_visible=6,.story_position=1};
    strcpy(fe.msg_text,"Ready?");
    story_location(&office,"event/script/st02h_ev04.zbb");
    story_location(&office,"event/background/b20.ntft");
    story_render(&office,renderer,vp,&fe);
    assert(office.actors[0]==1 && office.actors[1]==2 && !office.walk_start[1]);
    SDL_Rect kai={672,300,110,230};
    uint32_t partner=region(kai);
    fe.story_speaker=25;
    fe.story_cast=1u<<25;
    story_render(&office,renderer,vp,&fe);
    assert(!office.actors[2] && region(kai)==partner);
    fe.story_speaker=fe.story_cast=fe.msg_text[0]=0;
    fe.story_between=1;
    story_render(&office,renderer,vp,&fe);
    assert(region(kai)==partner);

    /* This boss has only one speaker. Both silent partners are present. */
    story_location(&office,"event/script/st05s_ev04.zbb");
    story_location(&office,"event/background/b31.ntft");
    story_party(&office,KAI_PRESENT,2);
    assert(office.actors[0]==1 && office.actors[1]==2 && office.actors[2]==3);
    story_location(&office,"event/script/sq06_ev03.zbb");
    story_location(&office,"event/background/b37.ntft");
    story_party(&office,1u<<16,16);
    assert(office.actors[0]==2 && office.actors[1]==16 && office.actors[2]==17);
    fe.story_speaker=2;
    strcpy(fe.msg_text,"This area's chock full of unsprung traps.");
    story_render(&office,renderer,vp,&fe);
    assert(office.departing==MILLIO_CYAN && office.walk_start[1]==ticks && office.walk_start[2]==ticks);
    ticks+=700;
    story_render(&office,renderer,vp,&fe);
    assert(office.departing==MILLIO_CYAN && office.actors[0]==2);
    story_location(&office,"event/script/sq06_ev04.zbb");
    story_location(&office,"event/background/b37.ntft");
    story_party(&office,KAI_PRESENT,2);
    assert(!office.departing && office.actors[0]==2 && !office.actors[1]);
    story_party(&office,0,16);
    assert(office.actors[1]==16 && office.actors[2]==17 && office.walk_start[2]==ticks);
    fe.story_speaker=fe.msg_text[0]=0;
    story_location(&office,"event/script/st07nc_ev01.zbb");
    story_location(&office,"event/background/b46.ntft");
    story_party(&office,ANA_PRESENT,10);
    assert(office.actors[0]==1 && office.actors[1]==2 && office.actors[2]==3 && !office.actors[3]);
    story_location(&office,"event/script/sq14_ev04.zbb");
    story_location(&office,"event/background/b43.ntft");
    story_party(&office,1u<<28,28);
    assert(office.actors[0]==1 && office.actors[1]==2 && office.actors[2]==3 &&
           office.actors[3]==28 && office.actors[4]==29 && office.actors[5]==30);

    /* Kai is absent during the search, then returns with Sarisa. */
    story_location(&office,"event/script/st01n_ev06.zbb");
    story_location(&office,"event/background/b19.ntft");
    story_party(&office,SARISA_PRESENT,1);
    assert(office.actors[0]==1 && !office.actors[1]);
    story_location(&office,"event/event/e17.ntft");
    for (int i=0;i<3;i++) story_location(&office,"event/script/st01n_ev06.zbb");
    story_location(&office,"event/background/b19.ntft");
    story_party(&office,SARISA_PRESENT,1);
    assert(office.actors[1]==2 && !office.walk_start[1]);
    story_location(&office,"event/script/st01n_ev06.zbb");
    story_location(&office,"event/background/b19.ntft");
    assert(office.opening==SARISA_PRESENT);
    fe.story_speaker=1;
    strcpy(fe.msg_text,"Hunter! I'm here! Sorry to keep you waiting.");
    story_render(&office,renderer,vp,&fe);
    assert(office.actors[1]==2 && !office.walk_start[1]);
    fe.msg_text[0]=fe.story_speaker=0;
    story_location(&office,"event/script/st01h_ev08.zbb");
    story_location(&office,"event/background/b13.ntft");
    story_party(&office,SARISA_PRESENT,1);
    story_party(&office,0,26);
    assert(!office.actors[1]);
    story_party(&office,KAI_PRESENT,2);
    assert(office.actors[1]==2 && office.walk_start[1]==ticks);
    ticks+=700;
    story_render(&office,renderer,vp,&fe);
    assert(!office.walk_start[1] && office.actors[1]==2);
}

static void test_boss_intro(SDL_Rect vp) {
    if (office.scene.field_count<2) return;
    story_location(&office,"event/script/st07h_ev04.zbb");
    story_location(&office,"event/background/b49.ntft");
    assert(office.boss_room==50 && office.boss_room!=office.field_bg);
    story_location(&office,"event/background/b50.ntft");
    assert(office.field_bg==office.boss_room);
    story_location(&office,"event/background/b53.ntft");
    assert(!office.backdrop && !office.handoff);
    assert(!story_boss_room("sq03_ev03.zbb") && !story_boss_room("sq09_ev07.zbb"));
    assert(story_boss_room("sq06_ev03.zbb")==37);

    story_location(&office,"event/script/st01h_ev07.zbb");
    story_location(&office,"event/background/b13.ntft");
    fe=(PszFrontendUiState){.gs=12,.story_speaker=1,.story_cast=SARISA_PRESENT,.story_visible=6};
    strcpy(fe.msg_text,"Ready?");
    story_render(&office,renderer,vp,&fe);
    story_boss_close(&office,renderer,vp,&fe,0x4010);
    assert(!office.boss_page_seen);
    story_boss_close(&office,renderer,vp,&fe,0);
    fe.item_count=2;
    story_boss_close(&office,renderer,vp,&fe,0x4010);
    assert(office.handoff==HANDOFF_ARMED);
    fe.item_count=fe.msg_text[0]=0;
    fe.story_between=1;
    story_render(&office,renderer,vp,&fe);
    story_boss_close(&office,renderer,vp,&fe,0x4010);
    assert(office.handoff==HANDOFF_BOSS_BLACK);
    fe.gs=1;
    SDL_Rect center={vp.w/2,vp.h/2,1,1};
    for (int i=0;i<3;i++) {
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        SDL_RenderClear(renderer);
        story_handoff(&office,renderer,vp,&fe,i!=0);
        assert((region(center)&0xffffff)==(i==2?0xffffff:0));
        ticks+=160;
    }
    assert(!office.handoff);
    story_location(&office,"event/script/st01h_ev08.zbb");
    story_location(&office,"event/background/b13.ntft");
    assert(!office.boss_room && !office.boss_page_seen);
}

static void landing_page(SDL_Rect vp,const char *line,int beat) {
    SDL_strlcpy(fe.msg_text,line,sizeof(fe.msg_text));
    fe.story_visible=(int)strlen(line);
    fe.story_between=!*line;
    fe.story_speaker=*line?1:0;
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==beat && office.scene.room==office_field_room(&office.scene,10,0));
    assert(office.actors[0]==1 && !office.actors[1] && office.handoff==HANDOFF_ARMED);
}

static void test_landing_steps(int sideways,float dx,float dz) {
    float angle=1.06f+landing_stance(&office.scene), sn=sinf(angle), cs=cosf(angle);
    float last_x[2]={0},last_z[2]={0},last_y[2]={0};
    int lifts[2]={0};
    for (int frame=0;frame<=120;frame++) {
        LandingSteps feet={.blend=1,.cast_cos=1};
        float root=landing_walk(&feet,frame/120.f,sideways,dx,dz,angle);
        assert(feet.dy[0]==0 || feet.dy[1]==0);
        for (int i=0;i<2;i++) {
            /* An airborne source sample must not pull a planted sole
             * off the ground or slide it as Sarisa passes over it. */
            float sole[]={i?.1f:-.1f,0,0}, x=.12f,y=.32f,z=-.22f;
            landing_pose(&feet,sole,&x,&y,&z);
            x-=sole[0];
            float wx=root*dx+cs*x+sn*z, wz=root*dz+cs*z-sn*x;
            assert(y>=0 && y<=.13f);
            if (!y && !last_y[i]) {
                assert(fabsf(wx-last_x[i])<.0001f && fabsf(wz-last_z[i])<.0001f);
            }
            if (y && !last_y[i]) lifts[i]++;
            last_x[i]=wx; last_z[i]=wz; last_y[i]=y;
        }
    }
    for (int i=0;i<2;i++) {
        assert(lifts[i]>=2 && !last_y[i]);
        assert(fabsf(last_x[i]-dx)<.0001f && fabsf(last_z[i]-dz)<.0001f);
    }
}

static void test_landing(SDL_Rect vp) {
    story_location(&office,"event/script/st01h_ev06.zbb");
    story_location(&office,"event/background/b10.ntft");
    if (!office.scene.has_story_motion) {
        story_location(&office,"event/event/e12.ntft");
        assert(!office.backdrop && !office.landing);
        return;
    }
    test_landing_steps(0,1.67f,1.39f);
    test_landing_steps(1,-.53f,.36f);
    fe=(PszFrontendUiState){.gs=12,.cc_mag_col=-1};
    landing_page(vp,"Rrrngh... Whew!",LAND_IMPACT);
    OfficeCamera camera=office.scene.cam;
    SDL_Rect torso={510,318,124,130};
    uint32_t upright=region(torso);
    ticks+=60;
    landing_page(vp,"So, this is the surface.",LAND_LOOK);
    assert(region(torso)==upright);
    ticks+=1200;
    landing_page(vp,"So, this is the surface.",LAND_LOOK);
    assert(region(torso)!=upright);
    landing_page(vp,"Huh? Somebody's lying there...",LAND_NOTICE);
    landing_page(vp,"",LAND_APPROACH);
    story_location(&office,"event/event/event.dscse");
    story_location(&office,"event/event/e12.ntft");
    ticks+=750;
    landing_page(vp,"",LAND_APPROACH);
    ticks+=2250;
    landing_page(vp,"A human?",LAND_CHECK);
    landing_page(vp,"A-ha! Techniques!",LAND_PREPARE);
    landing_page(vp,"Aaand, Resta!",LAND_RESTA);
    uint32_t cast=office.beat_start;
    ticks+=850;
    landing_page(vp,"Aaand, Resta!",LAND_RESTA);
    assert(office.beat_start==cast);
    SDL_Rect motes={580,375,100,104};
    uint32_t sparkle=region(motes);
    ticks+=1800;
    landing_page(vp,"Aaand, Resta!",LAND_RESTA);
    assert(office.beat_start==cast && region(motes)!=sparkle);
    landing_page(vp,"I think it worked.",LAND_RELIEF);
    landing_page(vp,"When you get up...",LAND_WAIT);
    landing_page(vp,"",LAND_WAKE);
    story_location(&office,"event/background/b10.ntft");
    ticks+=650;
    landing_page(vp,"",LAND_WAKE);
    ticks+=1050;
    landing_page(vp,"Eeeeek!",LAND_JUMP);
    ticks+=610;
    landing_page(vp,"I'm sorryyy!",LAND_SORRY);
    ticks+=3000;
    landing_page(vp,"I'm sorryyy!",LAND_SORRY);
    landing_page(vp,"",LAND_FLEE);
    ticks+=790;
    landing_page(vp,"",LAND_FLEE);
    SDL_Rect path={0,300,422,260};
    uint32_t running=region(path);
    ticks+=1900;
    landing_page(vp,"",LAND_FLEE);
    uint32_t empty=region(path);
    assert(empty!=running && !memcmp(&camera,&office.scene.cam,sizeof(camera)));
    ticks+=1300;
    landing_page(vp,"",LAND_FLEE);
    assert(region(path)==empty);
    story_location(&office,"event/script/st01h_ev07.zbb");
    story_location(&office,"event/background/b13.ntft");
    assert(!office.landing && !office.beat && office.opening==SARISA_PRESENT);
    story_location(&office,"event/event/e12.ntft");
    assert(!office.backdrop);
}

static void test_snow(SDL_Rect vp) {
    story_location(&office,"event/script/st01c_ev00.zbb");
    story_location(&office,"event/background/b20.ntft");
    if (!office.scene.has_snow_motion) {
        assert(!office.snow);
        return;
    }
    assert(office.snow==SNOW_AWAKENING);
    fe.gs=12;
    fe.slots[0].class_id=8;
    fe.story_speaker=1;
    fe.story_cast=SARISA_PRESENT;
    fe.story_visible=100;
    fe.story_between=0;
    fe.item_count=2;
    strcpy(fe.msg_text,"Can you hear my voice?");
    strcpy(fe.story_choices,"I can hear you.\nPretend not to hear anything.\n");
    fe.cursor=fe.story_confirmed=0;
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==CAST_ASLEEP && office.actors[0]==1 && !office.actors[1]);
    OfficeCamera camera=office.scene.cam;
    fe.story_confirmed=1;
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==CAST_WAKE && office.acting);
    uint32_t start=ticks;
    ticks+=250;
    story_render(&office,renderer,vp,&fe);
    assert(office.beat_start==start && office.acting);
    fe.item_count=fe.story_confirmed=0;
    strcpy(fe.msg_text,"Ah!");
    story_render(&office,renderer,vp,&fe);
    assert(office.beat_start==start && !office.acting);

    story_location(&office,"event/script/st01c_ev00.zbb");
    story_location(&office,"event/background/b20.ntft");
    fe.item_count=2;
    fe.cursor=fe.story_confirmed=1;
    strcpy(fe.msg_text,"Can you hear my voice?");
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==CAST_ASLEEP && !office.acting);
    fe.item_count=fe.story_confirmed=0;
    strcpy(fe.msg_text,"Maybe a quick hit of Zonde would do the trick.");
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==CAST_CHARGE);
    ticks+=1300;
    story_render(&office,renderer,vp,&fe);
    assert(office.beat_start==ticks-1300);
    strcpy(fe.msg_text,"Hm? Was that movement just now?");
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==CAST_STIR);
    ticks+=530;
    strcpy(fe.msg_text,"Ah!");
    story_render(&office,renderer,vp,&fe);
    assert(office.beat==CAST_WAKE);
    ticks+=1300;
    story_render(&office,renderer,vp,&fe);
    assert(!memcmp(&camera,&office.scene.cam,sizeof(camera)));
    story_location(&office,"event/background/b01.ntft");
    assert(!office.snow);

    const char *scripts[]={"event/script/st02h_ev04.zbb","event/script/st03n_ev03.zbb"};
    for (int route=0;route<2;route++) for (int reply=0;reply<3;reply++) {
        story_location(&office,scripts[route]);
        story_location(&office,"event/background/b20.ntft");
        assert(office.snow==SNOW_THROW);
        fe.slots[0].class_id=route?5:0;
        fe.item_count=3;
        fe.cursor=2;
        fe.story_confirmed=0;
        strcpy(fe.msg_text,"That taught me a lot.");
        strcpy(fe.story_choices,"Now you're seeing it yourself.\nIt's delicious, too.\nThrow a snowball at her.\n");
        story_render(&office,renderer,vp,&fe);
        assert(office.beat==SNOW_WAIT && office.actors[0]==1 && office.actors[1]==2);
        fe.cursor=reply;
        fe.story_confirmed=1;
        story_render(&office,renderer,vp,&fe);
        ticks+=850;
        story_render(&office,renderer,vp,&fe);
        if (reply!=2) { assert(office.beat==SNOW_WAIT && !office.acting); continue; }
        assert(office.beat==SNOW_SCOOP && office.beat_start==ticks-850 && office.acting);
        story_location(&office,"event/effect/snowball.dscse");
        ticks+=580;
        story_location(&office,"event/effect/snowball.dscse");
        story_render(&office,renderer,vp,&fe);
        assert(office.beat==SNOW_SWING && office.beat_start==ticks-580);
        ticks+=285;
        fe.item_count=fe.story_confirmed=0;
        strcpy(fe.msg_text,"Waugh! Wh-Wh-What was that?!");
        story_render(&office,renderer,vp,&fe);
        assert(office.beat==SNOW_HIT && !office.acting);
        ticks+=3000;
        story_render(&office,renderer,vp,&fe);
        assert(office.beat_start==ticks-3000 && !memcmp(&camera,&office.scene.cam,sizeof(camera)));
    }
    story_location(&office,"event/script/st02h_ev05.zbb");
    assert(!office.snow && !office.beat && !office.gesture);
}

static FieldPoses stage_page(int speaker,const char *line,int delay) {
    FieldPoses f={0};
    ticks+=delay;
    act_field(&office,&f,speaker,line,ticks);
    return f;
}

static void test_actions(SDL_Rect vp) {
    story_location(&office,"event/script/st03h_ev03.zbb");
    if (!office.scene.has_field_motion) {
        assert(!office.action.scene);
        return;
    }
    assert(office.action.scene==ACT_BOARD);
    StoryAction *a=&office.action;
    fe=(PszFrontendUiState){.gs=12,.story_visible=100,.story_speaker=1,.story_between=1};
    FieldPoses f;
    const char *boards[]={"event/script/st03h_ev03.zbb","event/script/st02c_ev04.zbb"};
    const char *rescues[]={"event/script/st02h_ev08.zbb","event/script/st02c_ev08.zbb"};
    for (int route=0;route<2;route++) for (int reply=0;reply<3;reply++) {
        story_location(&office,boards[route]);
        story_location(&office,"event/background/b14.ntft");
        strcpy(fe.story_choices,"Yes.\nNo.\nThe boardwalk looks rotten.\n");
        fe.item_count=3;
        fe.cursor=reply;
        fe.story_confirmed=0;
        story_render(&office,renderer,vp,&fe);
        assert(!a->answer && !a->cue);
        fe.story_confirmed=1;
        story_render(&office,renderer,vp,&fe);
        stage_page(1,"GAH!",460);
        f=stage_page(1,"GAH!",630);
        assert((f.role[1].motion==MOTION_BALANCE)==(reply==2));
        assert(!f.role[2].set);
        assert(!stage_page(1,"GAH!",2200).role[1].motion);

        story_location(&office,rescues[route]);
        story_location(&office,"event/event/e17.ntft");
        strcpy(fe.story_choices,"Jump in.\nLet Kai lead.\nHide behind Sarisa.\n");
        story_render(&office,renderer,vp,&fe);
        assert(!office.backdrop && a->answer==reply+1);
        ticks+=420;
        story_location(&office,route?"event/background/b19.ntft":"event/background/b25.ntft");
        story_render(&office,renderer,vp,&fe);
        assert(a->accepted==ticks-420);
        f=stage_page(1,NULL,1000);
        if (!reply) assert(f.role[0].motion==MOTION_READY && f.role[0].z<0);
        if (reply==1) assert(f.role[2].z<-1.5f && f.role[0].z==0);
        if (reply==2) assert(f.role[0].z>f.role[1].z);
    }
    fe.story_confirmed=fe.item_count=0;
    story_location(&office,"event/script/st01n_ev06.zbb");
    story_location(&office,"event/background/b19.ntft");
    stage_page(1,"I'll go see what I can see",0);
    stage_page(0,NULL,120);
    assert(stage_page(0,NULL,1350).role[1].hidden);
    story_location(&office,"event/event/e17.ntft");
    a->answer=3;
    for (int i=0;i<3;i++) story_location(&office,"event/script/st01n_ev06.zbb");
    story_location(&office,"event/background/b19.ntft");
    f=stage_page(0,NULL,170);
    assert(a->answer==3 && f.role[1].motion==MOTION_RUN && f.role[2].x>4);
    assert(stage_page(1,"I came running",1400).role[2].x<1.2f);

    story_location(&office,"event/script/st04s_ev04.zbb");
    story_location(&office,"event/background/b37.ntft");
    for (int i=1;i<=3;i++) {
        ticks+=1000;
        story_location(&office,"event/effect/thunder.dscse");
        assert(a->bolts==(i==1?1:2));
        if (i==3) assert(a->strike==ticks-1000);
        story_render(&office,renderer,vp,&fe);
    }
    story_location(&office,"event/script/sq14_ev02.zbb");
    story_location(&office,"event/background/b40.ntft");
    assert(!a->bolts && !a->answer && !a->cue);
    stage_page(2,"Okay, sorry.",0);
    f=stage_page(29,"...",1400);
    assert(f.role[2].hidden && !f.role[29].hidden);
    stage_page(29,"Ha ha",0);
    stage_page(1,"Stop right there",1500);
    f=stage_page(2,"Hey Sarisa,",1500);
    assert(!f.role[2].hidden && f.role[29].hidden);
    stage_page(1,"Justice is served!",1600);
    f=stage_page(1,"Justice is served!",470);
    assert(f.role[1].motion==MOTION_KICK && f.role[2].motion==MOTION_FALL);
    stage_page(1,"I'll chase him",2500);
    assert(stage_page(1,NULL,1120).dust>0);
    f=stage_page(2,"Sorry",3000);
    assert(f.role[1].hidden && f.role[2].phase==1 && f.role[2].motion==MOTION_FALL);

    story_location(&office,"event/script/st03h_ev04.zbb");
    story_location(&office,"event/background/b16.ntft");
    f=stage_page(3,"Down here!",0);
    assert(f.role[3].detached && f.role[3].y==0);
    stage_page(2,"I'll lug you around",1000);
    f=stage_page(0,NULL,1200);
    assert(f.role[3].detached && f.role[3].y>1 && f.role[2].motion==MOTION_CARRY);
    story_location(&office,"event/script/st04s_ev02.zbb");
    story_location(&office,"event/background/b34.ntft");
    stage_page(2,"A-ha! A CAST body",0);
    f=stage_page(3,"slide me into the neck",1500);
    assert(f.shell.set && f.role[3].detached);
    f=stage_page(3,"GrraaAAAUGH",1500);
    assert(!f.shell.set && !f.role[3].detached);

    for (int i=0;i<2;i++) {
        story_location(&office,i?"event/script/st07nc_ev03.zbb":"event/script/st07h_ev03.zbb");
        story_location(&office,"event/background/b49.ntft");
        stage_page(1,"Aaaugh!",360);
        story_location(&office,"event/background/b53.ntft");
        assert(!office.backdrop);
        fe.item_count=2;
        fe.cursor=i;
        fe.story_confirmed=1;
        strcpy(fe.story_choices,"Stand again undaunted.\nWordlessly rise once again.\n");
        story_render(&office,renderer,vp,&fe);
        assert(office.backdrop==STORY_FIELD && a->answer==i+1);
        f=stage_page(23,"How utterly senseless",760);
        assert(f.role[0].motion==(i?MOTION_RISE:MOTION_READY));
        strcpy(fe.story_choices,"A later reply.\nAnother reply.\n");
        story_action_reply(a,&fe,ticks);
        assert(!a->accepting);
        fe.story_speaker=23;
        strcpy(fe.msg_text,"Your persistence is bothersome.");
        story_render(&office,renderer,vp,&fe);
        assert(!office.backdrop);
        fe.msg_text[0]=0;
    }
    story_location(&office,"event/script/npc20.zbb");
    assert(!a->scene && !a->cue && !a->answer);
}

static void test_followups(void) {
    if (!office.scene.has_field_motion) return;
    story_location(&office,"event/script/sq14_ev03.zbb");
    story_location(&office,"event/background/b42.ntft");
    stage_page(2,"one flying kick",0);
    assert(stage_page(2,NULL,590).role[2].head<-.18f);
    stage_page(1,"I'm sorry about that",1000);
    assert(stage_page(1,NULL,520).role[1].motion==MOTION_LEAN);
    assert(stage_page(1,NULL,1900).role[1].head==0);

    story_location(&office,"event/script/sq06_ev03.zbb");
    story_location(&office,"event/background/b37.ntft");
    fe=(PszFrontendUiState){.gs=12,.item_count=2,.story_confirmed=1};
    strcpy(fe.story_choices,"Start running.\nStand back.\n");
    story_action_reply(&office.action,&fe,ticks);
    assert(stage_page(0,NULL,410).role[0].z<-.8f);
    story_location(&office,"event/script/sq06_ev04.zbb");
    story_location(&office,"event/background/b37.ntft");
    stage_page(2,"where'd they go",0);
    assert(!office.action.answer && office.action.cue==1);
    stage_page(16,"Hey!",1050);
    FieldPoses f=stage_page(0,NULL,1400);
    assert(f.role[16].set && f.role[17].set && f.role[16].x<1.5f && f.role[17].x>-2.6f);

    for (int kai=0;kai<2;kai++) for (int reply=0;reply<3;reply++) {
        story_location(&office,kai?"event/script/st07nc_ev05.zbb":"event/script/st07h_ev05.zbb");
        story_location(&office,"event/background/b50.ntft");
        stage_page(kai?2:6,kai?"end of the line":"Leave me here",100);
        fe.item_count=3;
        fe.cursor=reply;
        strcpy(fe.story_choices,kai?"Punch him.\nHelp him up.\nYell at him.":"Punch him.\nThrow him to the ground.\nShout at him.");
        ticks+=1400;
        story_action_reply(&office.action,&fe,ticks);
        f=stage_page(0,NULL,440);
        const int expected[]={MOTION_PUNCH,MOTION_AID,MOTION_CALL};
        assert(f.role[0].motion==expected[reply]);
        story_action_reply(&office.action,&fe,ticks);
        assert(office.action.accepted==ticks-440);
        if (kai) {
            stage_page(3,"carry Kai",1800);
            assert(stage_page(1,NULL,1780).role[2].motion==MOTION_SUPPORT);
        }
    }
}

static void test_arena_attacks(SDL_Rect vp) {
    if (!office.scene.dragon) {
        assert(!office.scene.tentacle);
        return;
    }
    assert(office.scene.tentacle && office.scene.tentacle!=office.scene.dragon);
    StoryAction *a=&office.action;
    fe=(PszFrontendUiState){.gs=12,.item_count=2,.story_speaker=1,.story_cast=SARISA_PRESENT};
    for (int reply=0;reply<2;reply++) {
        story_location(&office,"event/script/st01h_ev07.zbb");
        story_location(&office,"event/event/e13.ntft");
        assert(!office.backdrop);
        fe.cursor=reply;
        fe.story_confirmed=1;
        strcpy(fe.story_choices,"Dash in and help.\nStay back and watch.\n");
        story_action_reply(a,&fe,ticks);
        story_location(&office,"event/background/b13.ntft");
        FieldPoses f=stage_page(0,NULL,820);
        assert(f.threat.mesh==office.scene.dragon && f.role[1].motion==MOTION_RUN);
        assert((f.role[0].motion==MOTION_RUN)==!reply);
        assert(!stage_page(1,"Huff, huff...!",3000).threat.set);
        assert(!stage_page(1,"Huff, huff...!",5000).threat.set);

        story_location(&office,"event/script/st03h_ev05.zbb");
        story_location(&office,"event/background/b19.ntft");
        strcpy(fe.story_choices,"Cock your head inquisitively.\nIt wasn't me.\n");
        story_action_reply(a,&fe,ticks);
        assert(!a->answer && !stage_page(3,"It ate my body.",300).threat.set);
        stage_page(1,"Watch where you put",0);
        assert(stage_page(1,NULL,850).threat.phase<.6f);
        stage_page(1,"T-Tentacles?!",10);
        f=stage_page(0,NULL,850);
        assert(f.role[3].detached && f.threat.mesh==office.scene.tentacle && f.threat.phase==1.f);
        strcpy(fe.story_choices,"I wish I had popcorn.\nI'll save you!\n");
        fe.story_confirmed=0;
        story_action_reply(a,&fe,ticks);
        assert(!a->answer && stage_page(0,NULL,5000).threat.phase==1.f);
        fe.story_confirmed=1;
        story_action_reply(a,&fe,ticks);
        stage_page(0,NULL,0);
        if (!reply) {
            assert(stage_page(1,"Help!",1200).threat.phase==1.f);
            stage_page(2,"Quit messing around",0);
        }
        f=stage_page(0,NULL,550);
        assert((f.role[0].motion==MOTION_AID)==reply);
        assert((f.role[2].x<0)==!reply && f.role[3].detached);
        assert(fabsf(f.role[2].x-f.role[3].x-.38f)<.01f);
        assert(!stage_page(1,"Th-Thank you",900).threat.set);
        assert(!stage_page(1,"Th-Thank you",6000).threat.set);

        story_location(&office,"event/script/sq04_ev03.zbb");
        story_location(&office,"event/background/b19.ntft");
        strcpy(fe.story_choices,"Watch out!\nOctopus!\n");
        story_action_reply(a,&fe,ticks);
        stage_page(1,"Yikes!",100);
        f=stage_page(0,NULL,350);
        assert((f.role[1].y>.12f)==!reply);
        assert(stage_page(0,NULL,1700).threat.set==reply);
        stage_page(1,"help me!",0);
        assert(!stage_page(0,NULL,1200).threat.set);
        story_location(&office,"event/script/sq04_ev04.zbb");
        story_location(&office,"event/background/b19.ntft");
        assert(!a->answer && !office.boss_room && !stage_page(1,"Yikes!",420).threat.set);
    }
    story_location(&office,"event/script/st02n_ev06.zbb");
    story_location(&office,"event/background/b13.ntft");
    assert(!stage_page(6,"Stop where you are",900).threat.set);
    fe=(PszFrontendUiState){.gs=12,.story_speaker=22,.story_cast=REVE_PRESENT};
    strcpy(fe.msg_text,"Continue as you will, but do not forget our cause.");
    story_render(&office,renderer,vp,&fe);
    assert(!office.departing);
    fe.story_speaker=2;
    strcpy(fe.msg_text,"Someone you two know?");
    story_render(&office,renderer,vp,&fe);
    assert(office.departing==REVE_PRESENT);
    story_boss_close(&office,renderer,vp,&fe,0);
    fe.msg_text[0]=0;
    fe.story_between=1;
    story_boss_close(&office,renderer,vp,&fe,0x4010);
    assert(office.handoff==HANDOFF_ARMED);
    story_location(&office,"event/event/e43.ntft");
    story_location(&office,"event/background/b13.ntft");
    assert(!stage_page(0,NULL,550).threat.set);
    fe.story_between=0;
    fe.story_cast=HUNTER_PAIR;
    strcpy(fe.msg_text,"Here comes trouble!");
    story_render(&office,renderer,vp,&fe);
    ticks+=960;
    story_render(&office,renderer,vp,&fe);
    assert(stage_page(1,NULL,0).threat.mesh==office.scene.dragon);
    story_boss_close(&office,renderer,vp,&fe,0);
    fe.msg_text[0]=0;
    fe.story_between=1;
    story_boss_close(&office,renderer,vp,&fe,0x4010);
    assert(office.handoff==HANDOFF_BOSS_BLACK);
    story_location(&office,"event/script/sq12_ev06.zbb");
    story_location(&office,"event/background/b19.ntft");
    fe.story_between=0;
    fe.story_speaker=1;
    strcpy(fe.msg_text,"Quit pointing");
    story_render(&office,renderer,vp,&fe);
    ticks+=735;
    story_render(&office,renderer,vp,&fe);
    fputs("Dragon passes, Octo rescues, warnings and rematch passed. ",stdout);
}

static void approach_start(const char *script,int bg) {
    char path[64];
    SDL_snprintf(path,sizeof path,"event/script/%s.zbb",script);
    story_location(&office,path);
    SDL_snprintf(path,sizeof path,"event/background/b%02d.ntft",bg);
    story_location(&office,path);
    assert(office.field_bg==bg);
}

static void test_approaches(SDL_Rect vp) {
    if (!office.scene.hildegao) return;
    StoryAction *a=&office.action;
    FieldPoses f;
    fe=(PszFrontendUiState){.gs=12,.item_count=2};
    for (int reply=0;reply<2;reply++) {
        approach_start("st01c_ev06",25);
        f=stage_page(1,"Look!",0);
        assert(f.role[11].motion==MOTION_FALL && f.pack[0].mesh==office.scene.hildegao);
        fe.cursor=reply;
        strcpy(fe.story_choices,"I'll act as bait.\nYou act as bait.\n");
        fe.story_confirmed=0;
        story_action_reply(a,&fe,ticks);
        assert(!a->answer);
        fe.story_confirmed=1;
        story_action_reply(a,&fe,ticks);
        assert(stage_page(1,NULL,670).role[reply].motion==MOTION_ACTION);
        f=stage_page(1,"Grraaaa",2400);
        assert(f.pack[0].mesh==office.scene.hildegao+2);
        assert(stage_page(1,"Grraaaa",2200).pack[0].mesh==office.scene.hildegao);

        approach_start("sq10_ev03",25);
        float start=stage_page(21,"Help!",110).role[21].z;
        f=stage_page(21,NULL,2100);
        assert(f.role[21].z>start && f.pack[0].set && !f.pack[1].set);
        strcpy(fe.story_choices,"Help.\nWatch.\n");
        story_action_reply(a,&fe,ticks);
        f=stage_page(0,NULL,900);
        assert(a->answer==reply+1);
        if (reply) assert(f.role[21].motion==MOTION_CALL && f.role[21].y>0);
        else assert(f.role[0].motion==MOTION_READY && f.role[0].z<0);
    }
    approach_start("sq06_ev03",37);
    assert(!stage_page(2,NULL,100).raider.set);
    assert(stage_page(2,"Don't go off running",0).raider.set);
    stage_page(2,"Tripped a trap",1800);
    f=stage_page(0,NULL,760);
    assert(f.alarm==1 && f.raider.motion==MOTION_FALL);
    approach_start("sq08_ev03",43);
    assert(!stage_page(6,"Enough of this foolishness",0).alarm);
    assert(stage_page(6,"Wh-What?!",1600).alarm==1);
    assert(stage_page(6,NULL,150).role[6].motion==MOTION_FALL);

    approach_start("sq07_ev03",31);
    f=stage_page(3,NULL,0);
    assert(f.flowers && !f.drop);
    stage_page(3,"What?! Hostiles!",1);
    f=stage_page(3,NULL,350);
    assert(f.drop>0 && f.drop<1);
    assert(stage_page(3,"old man's flowers",520).drop==1);
    approach_start("sq07_ev04",31);
    assert(!stage_page(3,NULL,0).flowers);

    approach_start("sq13_ev04",31);
    stage_page(3,"Wait!",0);
    assert(stage_page(9,"stop in my tracks",1400).role[9].x>3);
    stage_page(9,"No sooner said",400);
    assert(stage_page(0,NULL,1650).role[9].hidden);
    approach_start("sq01_ev03",37);
    assert(stage_page(1,"Mag is shivering",0).companion_mag.set);
    stage_page(1,"circling us",610);
    stage_page(1,"please step back",650);
    assert(stage_page(1,NULL,1300).role[8].z>1);
    approach_start("sq09_ev06",49);
    assert(stage_page(3,"Allow me some time",0).terminal);
    assert(stage_page(3,NULL,1650).role[3].motion==MOTION_SIGNAL);
    stage_page(3,"For Mother Trinity, the priority",0);
    stage_page(1,"whole place is shaking",1400);
    assert(stage_page(1,NULL,600).pulse==1);

    approach_start("st03n_ev05",25);
    f=stage_page(2,NULL,20);
    assert(f.pack[0].set && !f.pack[1].set);
    float radius=hypotf(f.role[3].x-f.role[2].x,f.role[3].z-f.role[2].z);
    f=stage_page(2,NULL,2350);
    assert(f.pack[2].set && fabsf(hypotf(f.role[3].x-f.role[2].x,f.role[3].z-f.role[2].z)-radius)<.001f);
    approach_start("sq02_ev03",25);
    assert(!stage_page(3,"Is that it?",0).pack[0].set);
    stage_page(3,"Blast it.",1000);
    assert(stage_page(3,NULL,1000).pack[2].set);
    approach_start("st06s_ev02",43);
    stage_page(6,"Eradicate them immediately",0);
    stage_page(6,"Leave them to me",1000);
    stage_page(6,"time for words has passed",900);
    f=stage_page(6,NULL,650);
    assert(f.pulse==1 && f.role[6].motion==MOTION_SIGNAL);
    for (int i=0;i<2;i++) {
        approach_start(i?"st07nc_ev04":"st07h_ev04",49);
        assert(!stage_page(0,NULL,1800).shade);
        story_location(&office,"event/background/b50.ntft");
        assert(stage_page(0,"Accept me",1800).shade==1);
        stage_page(1,"Over my dead body",500);
        assert(stage_page(1,NULL,880).role[1].z<0);
    }

    const char *events[]={"sq09_ev06","sq15_ev04","st04s_ev04"};
    for (int i=0;i<3;i++) {
        approach_start(events[i],i==2?37:49);
        story_location(&office,i==2?"event/event/e27.ntft":"event/background/b53.ntft");
        assert(office.plate_fade && !office.backdrop);
        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        SDL_RenderClear(renderer);
        story_boss_close(&office,renderer,vp,&fe,0x4010);
        SDL_Rect center={vp.x+vp.w/2,vp.y+vp.h/2,1,1};
        uint32_t pixel;
        assert(!SDL_RenderReadPixels(renderer,&center,SDL_PIXELFORMAT_ARGB8888,&pixel,4));
        assert(!(pixel&0xffffff) && office.plate_fade);
        story_boss_close(&office,renderer,vp,&fe,0);
        assert(!office.plate_fade);
    }
    fputs("Arena actions, choices and illustration fades passed. ",stdout);
}

static int keys(int buttons) {
    return office_input(&office,&shop,1,buttons);
}

static void draw(const char *folder,const char *name) {
    SDL_Rect vp={0,0,screen->w,screen->h};
    office_guild(&office,renderer,vp,icons,PSZ_PROMPT_PLAT_KB,1,&fe,&shop);
    SDL_RenderPresent(renderer);
    assert(office.scene.texture && office.active);
    if (folder && name) {
        char path[1024];
        snprintf(path,sizeof(path),"%s/%s.bmp",folder,name);
        assert(SDL_SaveBMP(screen,path)==0);
    }
}

int main(int argc,char **argv) {
    if (argc<2) return 2;
    const char *out=argc>2?argv[2]:NULL;
    assert(!keys(1024));
    assert(office_load(&office.scene,argv[1]));
    screen=SDL_CreateRGBSurfaceWithFormat(0,1152,648,32,SDL_PIXELFORMAT_ARGB8888);
    renderer=SDL_CreateSoftwareRenderer(screen);
    assert(renderer);
    for (int i=0;i<8;i++) icons[3][i]=psz_create_prompt_tex(renderer,3,i);
    keys(0);
    shop.dialog_active=1;
    assert(!keys(1024));
    shop.dialog_active=0;
    assert(!keys(1024));
    keys(0);
    assert(keys(1024) && office.active && office.page==office.pages);
    keys(0);
    draw(out,"entrance");
    for(int i=0;i<14;i++) for (int j=0;j<4;j++) {
        fe.slots[0].class_id=i;
        fe.cc_head=j;
        fe.cc_hair_col=2;
        fe.cc_skin=2;
        fe.cc_costume=4;
        draw(NULL,NULL);
        assert(office.scene.look==(i*4+j)*45+44);
    }
    fe.cc_head=fe.cc_hair_col=fe.cc_skin=fe.cc_costume=0;
    fe.slots[0].class_id=0;
    assert(!office_walkable(-2,-.2f) && !office_walkable(3,-1.8f));
    assert(!office_walkable(5.6f,4));
    /* The footfall clock follows actual travel, including sliding along
     * the banister. A held direction against a solid surface stays idle. */
    assert(!office.walking && office.stride==0);
    office.x=1.69f; office.z=.6f;
    assert(keys(16) && !office.walking && office.stride==0);
    assert(keys(16|64) && office.walking && office.x==1.69f);
    assert(fabsf(office.stride-.048f/2.64f)<.0001f && cosf(office.angle)<-.999f);
    keys(0);
    office.x=0; office.z=3.8f; office.stride=0;
    for(int i=0;i<60;i++) assert(keys(64));
    assert(office.walking && fabsf(office.stride-fmodf(60*.068f/2.64f,1))<.0001f);
    draw(out,"stairs");
    for(int i=0;i<50;i++) assert(keys(64));
    assert(office_near_desk(&office) && office.z>=-2.85f && !office.walking);
    float stop=office.stride;
    assert(keys(64) && !office.walking && office.stride==stop);
    keys(0);
    draw(out,"landing");
    keys(1);
    assert(office.page==0 && office.reveal==0);
    keys(0); keys(1);
    assert(office.page==0 && office.reveal>=2*strlen(office.lines[0]));
    draw(out,"welcome");
    keys(0); keys(1);
    assert(office.page==1);
    keys(0); keys(2);
    assert(office.active && office.page==office.pages);
    keys(0); keys(2);
    assert(!office.active && keys(2) && keys(0) && !keys(0));
    strcpy(shop.office_title,"Test mission");
    memset(shop.office_brief,'A',sizeof(shop.office_brief)-1);
    for (int i=2;i<=4;i++) {
        shop.office=i;
        PszShopUiState original=shop;
        keys(1024); keys(0);
        assert(office.active && office.page==0 && office.stride==0);
        assert(office.pages==(i==4?2:7));
        while(office.page<office.pages) {
            keys(1); keys(0);
            draw(NULL,NULL);
        }
        for(int j=0;j<40;j++) keys(128);
        assert(!office.active && !memcmp(&shop,&original,sizeof(shop)));
        keys(0);
    }
    /* Both speakers and the hunter remain on screen when ov017 moves
     * between portraits, no portraits, and the floating reply window. */
    SDL_Rect vp={0,0,screen->w,screen->h};
    story_location(&office,"event/script/st01h_ev02.zbb");
    story_location(&office,"event/background/b07.ntft");
    story_location(&office,"event/background/b07.ntfp");
    assert(office.backdrop==STORY_OFFICE && office.office_cast==4);
    fe.gs=12;
    fe.story_speaker=7;
    fe.story_position=2;
    fe.story_cast=1u<<7;
    strcpy(fe.story_name,"Dairon");
    strcpy(fe.msg_text,"Welcome, Hunter.");
    fe.story_visible=5;
    story_render(&office,renderer,vp,&fe);
    assert(office.shot==7);
    OfficeCamera group=office.scene.cam;
    SDL_Rect hunter={285,270,130,330}, kai={734,270,136,330};
    uint32_t player=region(hunter), guide=region(kai);
    fe.story_speaker=2;
    fe.story_cast=4;
    story_render(&office,renderer,vp,&fe);
    assert(region(hunter)==player && region(kai)==guide);
    assert(!memcmp(&office.scene.cam,&group,sizeof(group)));
    fe.story_speaker=7;
    fe.story_cast=128;
    strcpy(fe.story_choices,"Respond confidently.\nStare at your feet.\n");
    fe.item_count=2;
    story_render(&office,renderer,vp,&fe);
    assert(region(hunter)==player && region(kai)==guide);
    fe.item_count=0;
    fe.story_between=1;
    fe.story_name[0]=fe.msg_text[0]=0;
    story_render(&office,renderer,vp,&fe);
    assert(office.shot==7 && !memcmp(&office.scene.cam,&group,sizeof(group)));
    fe.story_cast=0;
    story_render(&office,renderer,vp,&fe);
    assert(!office.shot && !memcmp(&office.scene.cam,&group,sizeof(group)));
    assert(region(hunter)==player && region(kai)==guide);
    story_location(&office,"event/script/st05s_ev00.zbb");
    story_location(&office,"event/event/e45.ntft");
    story_location(&office,"event/background/b07.ntft");
    fe.story_cast=(1u<<1)|(1u<<3);
    story_render(&office,renderer,vp,&fe);
    assert(!memcmp(&office.scene.cam,&group,sizeof(group)));
    assert((office.office_cast&14)==14);
    fe.story_cast=0;
    story_render(&office,renderer,vp,&fe);
    assert((office.office_cast&14)==14);
    story_location(&office,"event/script/npc20.zbb");
    story_location(&office,"event/background/b07.ntft");
    story_render(&office,renderer,vp,&fe);
    assert(region(hunter)==player && region(kai)!=guide);
    test_city(vp);
    test_valley(vp);
    test_fields(vp);
    test_party(vp);
    test_boss_intro(vp);
    test_landing(vp);
    test_snow(vp);
    test_actions(vp);
    test_followups();
    test_arena_attacks(vp);
    test_approaches(vp);
    office_free(&office.scene);
    for (int i=0;i<8;i++) SDL_DestroyTexture(icons[3][i]);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(screen);
    puts("Office, 56 hunter models, spawn fades, Guild entrance, field dialogue, gestures and supported story motions passed.");
    return 0;
}
