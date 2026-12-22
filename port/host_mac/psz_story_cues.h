/* Per-script field blocking. The US event supplies the page and the
 * accepted reply. No animation owns input or changes party membership. */
#ifndef PSZ_STORY_CUES_H
#define PSZ_STORY_CUES_H
enum {
    ACT_NONE, ACT_BOARD, ACT_DRAGON, ACT_SCOUT, ACT_RESCUE, ACT_STRIKE,
    ACT_WARNING, ACT_CRASH, ACT_MEMORIAL, ACT_MAG, ACT_BAIT, ACT_CHILDREN,
    ACT_GUARD, ACT_FEAR, ACT_COURAGE, ACT_RELIEF, ACT_RECOVER, ACT_COPY_OGI,
    ACT_COPY_KAI, ACT_EXHAUSTED, ACT_VOICE, ACT_PANEL,
    ACT_FIND, ACT_CARRY, ACT_SOCKET, ACT_TRANSFER,
    ACT_ALARM, ACT_SWITCH, ACT_ESCAPE, ACT_WOUNDED, ACT_BASE, ACT_ERASER,
    ACT_STAY, ACT_COLLAPSE, ACT_RIDE, ACT_DISMOUNT, ACT_DYE, ACT_TOWEL, ACT_GREEN,
    ACT_APOLOGY, ACT_HIDE, ACT_REGROUP, ACT_OCTO, ACT_AMBUSH, ACT_DRAGON_RETURN,
    ACT_DECOY, ACT_CHASE, ACT_MACHINE, ACT_BOUQUET, ACT_RUINS,
    ACT_MAG_ALERT, ACT_TREMOR, ACT_COMMAND, ACT_SHADOW
};
typedef struct {
    int scene, cue, answer, bolts, accepting;
    uint32_t entered, start, accepted, strike;
} StoryAction;

static int story_action_scene(const char *script) {
    static const struct {const char *script; int scene;} events[]={
        {"st01c_ev06.zbb",ACT_DECOY}, {"sq10_ev03.zbb",ACT_CHASE},
        {"sq02_ev03.zbb",ACT_MACHINE}, {"sq07_ev03.zbb",ACT_BOUQUET},
        {"sq13_ev04.zbb",ACT_RUINS}, {"sq01_ev03.zbb",ACT_MAG_ALERT},
        {"sq09_ev06.zbb",ACT_TREMOR}, {"st06s_ev02.zbb",ACT_COMMAND},
        {"st07h_ev04.zbb",ACT_SHADOW}, {"st07nc_ev04.zbb",ACT_SHADOW},
        {"st01h_ev07.zbb",ACT_DRAGON}, {"st01n_ev00.zbb",ACT_CRASH},
        {"st01n_ev06.zbb",ACT_SCOUT}, {"st01c_ev07.zbb",ACT_MEMORIAL},
        {"st02c_ev04.zbb",ACT_BOARD}, {"st03h_ev03.zbb",ACT_BOARD},
        {"st02h_ev08.zbb",ACT_RESCUE}, {"st02c_ev08.zbb",ACT_RESCUE},
        {"st02h_ev09.zbb",ACT_WARNING}, {"st04s_ev04.zbb",ACT_STRIKE},
        {"st02n_ev05.zbb",ACT_WOUNDED}, {"st05s_ev00.zbb",ACT_ALARM},
        {"st05s_ev05.zbb",ACT_SWITCH}, {"st06s_ev00.zbb",ACT_ESCAPE},
        {"st03h_ev04.zbb",ACT_FIND}, {"st03n_ev04.zbb",ACT_FIND}, {"st03c_ev03.zbb",ACT_FIND},
        {"st03h_ev05.zbb",ACT_OCTO}, {"st03n_ev05.zbb",ACT_CARRY}, {"st03c_ev04.zbb",ACT_CARRY},
        {"sq04_ev03.zbb",ACT_AMBUSH}, {"st02n_ev06.zbb",ACT_DRAGON_RETURN},
        {"st04s_ev00.zbb",ACT_CARRY}, {"st04s_ev01.zbb",ACT_CARRY},
        {"st04s_ev02.zbb",ACT_SOCKET}, {"st06s_ev01.zbb",ACT_TRANSFER},
        {"st07h_ev00.zbb",ACT_BASE}, {"st07nc_ev00.zbb",ACT_BASE},
        {"st07h_ev03.zbb",ACT_ERASER}, {"st07nc_ev03.zbb",ACT_ERASER},
        {"st07h_ev05.zbb",ACT_STAY}, {"st07nc_ev05.zbb",ACT_COLLAPSE},
        {"sq03_ev03.zbb",ACT_DYE}, {"sq03_ev04.zbb",ACT_DYE},
        {"sq03_ev06.zbb",ACT_TOWEL}, {"sq12_ev04.zbb",ACT_GREEN},
        {"sq10_ev04.zbb",ACT_RIDE}, {"sq10_ev05.zbb",ACT_DISMOUNT},
        {"sq06_ev03.zbb",ACT_HIDE}, {"sq06_ev04.zbb",ACT_REGROUP},
        {"sq14_ev03.zbb",ACT_APOLOGY}, {"sq14_ev04.zbb",ACT_PANEL}, {"sq01_ev02.zbb",ACT_MAG}, {"sq05_ev04.zbb",ACT_BAIT},
        {"sq06_ev01.zbb",ACT_CHILDREN}, {"sq08_ev03.zbb",ACT_GUARD},
        {"sq12_ev05.zbb",ACT_FEAR}, {"sq12_ev06.zbb",ACT_COURAGE},
        {"sq12_ev07.zbb",ACT_RELIEF}, {"sq12_ev08.zbb",ACT_RECOVER},
        {"sq14_ev01.zbb",ACT_COPY_OGI}, {"sq14_ev02.zbb",ACT_COPY_KAI},
        {"sq15_ev02.zbb",ACT_EXHAUSTED}, {"sq15_ev03.zbb",ACT_VOICE}
    };
    for (size_t i=0;i<SDL_arraysize(events);i++)
        if (!strcmp(script,events[i].script)) return events[i].scene;
    return ACT_NONE;
}

/* One-based because zero means that the player is still choosing.
 * Some replies straddle an illustration and the return to the arena. */
static void story_action_reply(StoryAction *a,const PszFrontendUiState *fe,uint32_t now) {
    a->accepting=0;
    if (!a->scene || !fe->story_confirmed ||
        fe->cursor<0 || fe->cursor>=fe->item_count) return;
    static const char *const questions[]={
        [ACT_DECOY]="act as bait.", [ACT_CHASE]="Watch.",
        [ACT_BOARD]="The boardwalk looks rotten.", [ACT_DRAGON]="Dash in and help.",
        [ACT_SCOUT]="Go join Sarisa.", [ACT_RESCUE]="Hide behind Sarisa.",
        [ACT_STRIKE]="Ready your weapon.", [ACT_WARNING]="Run to Sarisa's side.",
        [ACT_MAG]="Pet them.", [ACT_BAIT]="Make Natsume back off.",
        [ACT_GUARD]="Shield Reve.", [ACT_FEAR]="I want you by my side.",
        [ACT_COURAGE]="I'm right beside you.", [ACT_RELIEF]="You were brave.",
        [ACT_PANEL]="Go to their rescue.", [ACT_ALARM]="Walk toward the Pillar.",
        [ACT_SWITCH]="Run to help Kai.", [ACT_ERASER]="Stand again undaunted.",
        [ACT_STAY]="Throw him to the ground.", [ACT_COLLAPSE]="Help him up.",
        [ACT_HIDE]="Start running.", [ACT_CARRY]="Lock eyes with the beast.",
        [ACT_OCTO]="I wish I had popcorn.", [ACT_AMBUSH]="Octopus!"
    };
    if ((unsigned)a->scene<SDL_arraysize(questions) && questions[a->scene] &&
        strstr(fe->story_choices,questions[a->scene])) {
        a->accepting=1;
        if (a->answer) return;
        a->answer=fe->cursor+1;
        a->accepted=now;
    }
}

static void action_cue(StoryAction *a,int cue,uint32_t now) {
    if (cue>a->cue) { a->cue=cue; a->start=now; }
}
#endif
