/* Mac single-screen event staging. A portrait is a speaking cue. The
 * party travelling with the player is often silent for several pages. */
#ifndef PSZ_STORY_STAGING_H
#define PSZ_STORY_STAGING_H

enum {
    GRAY_SPEAKER=14, SARISA_PRESENT=1u<<1, KAI_PRESENT=1u<<2, OGI_PRESENT=1u<<3,
    REVE_PRESENT=1u<<6, DAIRON_PRESENT=1u<<7, LINDOW_PRESENT=1u<<8,
    NICOLAS_PRESENT=1u<<9, ANA_PRESENT=1u<<10, GRAY_PRESENT=1u<<GRAY_SPEAKER,
    MILLIO_CYAN=(1u<<16)|(1u<<17),
    HUNTER_PAIR=SARISA_PRESENT|KAI_PRESENT, HUNTER_TEAM=HUNTER_PAIR|OGI_PRESENT
};

/* Alternate expressions share a body. The doubles in side quest 14
 * (28-30) really are different characters. Voices have no floor spot. */
static int story_actor(int id) {
    switch (id) {
    case 4: case 5: return 3;
    case 22: return 6;
    case 24: return 1;
    case 25: return 2;
    case 26: case 27: return 0;
    case 31: return 7;
    default: return id>0 && id<32?id:0;
    }
}

static uint32_t story_portraits(uint32_t portraits,int speaker) {
    uint32_t cast=1u<<story_actor(speaker);
    for (int id=1;id<32;id++) if (portraits&(1u<<id)) cast|=1u<<story_actor(id);
    return cast&~1u;
}

/* ov004 arena entry triggers. Victory reports often reuse the same
 * background. The Shrine intermission starts in arena one, then moves
 * to arena two. Events that end on an illustration keep its native fade. */
static int story_boss_room(const char *script) {
    static const struct { const char *name; int bg; } intros[]={
        {"st01h_ev07.zbb",13},{"st01n_ev06.zbb",19},{"st01c_ev06.zbb",25},
        {"st02h_ev08.zbb",25},{"st02n_ev06.zbb",13},{"st02c_ev08.zbb",19},
        {"st03h_ev05.zbb",19},{"st03n_ev05.zbb",25},{"st03c_ev04.zbb",13},
        {"st04s_ev04.zbb",37},{"st05s_ev04.zbb",31},{"st06s_ev02.zbb",43},
        {"st07h_ev03.zbb",49},{"st07nc_ev03.zbb",49},
        {"st07h_ev04.zbb",50},{"st07nc_ev04.zbb",50},
        {"sq01_ev03.zbb",37},{"sq02_ev03.zbb",25},{"sq04_ev03.zbb",19},
        {"sq05_ev04.zbb",13},{"sq06_ev03.zbb",37},{"sq07_ev03.zbb",31},
        {"sq08_ev03.zbb",43},{"sq09_ev06.zbb",49},{"sq10_ev03.zbb",25},
        {"sq12_ev06.zbb",19},{"sq13_ev04.zbb",31},{"sq14_ev04.zbb",43},
        {"sq15_ev04.zbb",49}
    };
    for (size_t i=0;i<SDL_arraysize(intros);i++)
        if (!strcmp(script,intros[i].name)) return intros[i].bg;
    return 0;
}

static uint32_t story_side_cast(int side,int event,int place) {
    if (place==STORY_OFFICE) return LINDOW_PRESENT;
    if (place==STORY_FIELD) {
        switch (side) {
        case 1: return SARISA_PRESENT|LINDOW_PRESENT;
        case 2: case 7: return OGI_PRESENT;
        case 4: case 12: return SARISA_PRESENT;
        case 5: return 1u<<18; /* Natsume */
        case 6: return KAI_PRESENT|(event==4?0:MILLIO_CYAN);
        case 8: return REVE_PRESENT;
        case 9: return HUNTER_TEAM|(event==1?ANA_PRESENT:0);
        case 10: return 1u<<21;
        case 13: return OGI_PRESENT|NICOLAS_PRESENT;
        case 14: return HUNTER_TEAM|(event==4 || event==5 ? 7u<<28 : 0);
        case 15: return SARISA_PRESENT|REVE_PRESENT;
        default: return 0;
        }
    }
    if (place!=STORY_GUILD) return 0;
    switch (side) {
    case 1: return SARISA_PRESENT|LINDOW_PRESENT|(event==0?DAIRON_PRESENT:0);
    case 2: return LINDOW_PRESENT|OGI_PRESENT|(event==5?1u<<12:0);
    case 3: return LINDOW_PRESENT;
    case 4: return GRAY_PRESENT|SARISA_PRESENT;
    case 5: return GRAY_PRESENT;
    case 6: return GRAY_PRESENT|KAI_PRESENT|(event==0?MILLIO_CYAN:0);
    case 7: return OGI_PRESENT|(1u<<15);
    case 8: return REVE_PRESENT|ANA_PRESENT;
    case 9: return ANA_PRESENT|HUNTER_TEAM;
    case 10: return (1u<<19)|(1u<<20)|(event==5?1u<<21:0);
    case 11: return GRAY_PRESENT|DAIRON_PRESENT;
    case 12: return SARISA_PRESENT|LINDOW_PRESENT|DAIRON_PRESENT;
    case 13: return OGI_PRESENT|NICOLAS_PRESENT;
    case 14: return GRAY_PRESENT|HUNTER_TEAM;
    case 15: return SARISA_PRESENT|REVE_PRESENT;
    default: return 0;
    }
}

/* Select the people already at this location. Leave actual entrances
 * (Kai finding the hunter, the rescue party, the return to the Moon)
 * to their cues. A single script can visit several different rooms. */
static uint32_t story_opening_cast(const char *script,int side,int place,int bg) {
    if (!strcmp(script,"tutorial_kai.zbb")) return KAI_PRESENT;
    if (!strcmp(script,"tutorial_sarisa.zbb")) return SARISA_PRESENT;
    if (!strcmp(script,"npc22.zbb")) return GRAY_PRESENT;
    if (!strcmp(script,"npc30.zbb")) return (1u<<19)|(1u<<20);
    const char *p=strstr(script,"_ev");
    if (!p || p[3]<'0' || p[3]>'9' || p[4]<'0' || p[4]>'9') return 0;
    int event=10*(p[3]-'0')+p[4]-'0';
    if (side) return story_side_cast(side,event,place);
    if (strncmp(script,"st0",3)) return 0;
    int chapter=script[3]-'0',route=script[4];
    if (place==STORY_GUILD) {
        if (chapter==1) {
            if (route=='h') return KAI_PRESENT|(event==3?GRAY_PRESENT:0);
            return SARISA_PRESENT|(route=='c'?GRAY_PRESENT:0);
        }
        if (chapter==2 && ((route=='h' && event==0) || (route!='c' && event==3)))
            return GRAY_PRESENT|HUNTER_PAIR;
        if (chapter==4) return NICOLAS_PRESENT|OGI_PRESENT;
        if (chapter==5) return KAI_PRESENT|OGI_PRESENT;
    }
    if (chapter==1) {
        if (route=='h') return event<=5?KAI_PRESENT:SARISA_PRESENT;
        if (route=='n' && place==STORY_FIELD && event==0) return REVE_PRESENT;
        if (route=='n' && event==7) return HUNTER_PAIR;
        return SARISA_PRESENT;
    }
    if (chapter==2) return HUNTER_PAIR;
    if (chapter==3) {
        if (place==STORY_MARKET) return HUNTER_PAIR|NICOLAS_PRESENT;
        return place==STORY_FIELD && (bg==13 || bg==19 || bg==25) ? HUNTER_TEAM:HUNTER_PAIR;
    }
    if (chapter==4 || chapter==5) {
        if (place==STORY_OFFICE && chapter==4) return KAI_PRESENT|OGI_PRESENT;
        if (chapter==4 && event==5) return HUNTER_TEAM|REVE_PRESENT;
        return HUNTER_TEAM;
    }
    if (chapter==6) {
        uint32_t team=SARISA_PRESENT|OGI_PRESENT;
        if (bg==52 || bg==38) return team|ANA_PRESENT;
        return team|(event==3?REVE_PRESENT:0);
    }
    if (chapter==7) {
        uint32_t team=SARISA_PRESENT|OGI_PRESENT;
        if (bg==52) return team|ANA_PRESENT;
        if (bg==51) return HUNTER_TEAM|REVE_PRESENT|ANA_PRESENT|DAIRON_PRESENT;
        if (bg==43) return team|DAIRON_PRESENT|ANA_PRESENT|(route=='h'?REVE_PRESENT:KAI_PRESENT);
        return team|(route=='h'?REVE_PRESENT:KAI_PRESENT);
    }
    return 0;
}
#endif
