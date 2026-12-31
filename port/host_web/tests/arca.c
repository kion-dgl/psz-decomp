/* Test-only host. Never linked into the browser launcher. */
#include "../host_web.c"

__attribute__((export_name("drive")))
int drive(int frame, int area, int side_b, unsigned keys) {
    static int mode = 6, reached;
    uint8_t *memory = w2c_psz__game_memory(&g_game_inst)->data;
    /* Locate the verifier table by its quest sequence. Linking another
     * shim changes its address. Only the test instance is modified. */
    if (!frame) {
        uint32_t size = w2c_psz__game_memory(&g_game_inst)->size;
        for (unsigned first = 0; first + 22 * 12 <= size; first += 4) {
            if (rd32(memory,first) != 20100 || rd32(memory,first+12) != 20200 ||
                rd32(memory,first+21*12) != 10700) continue;
            unsigned entry = first + (14+area)*12;
            if (rd32(memory,entry) != 10000 + area*100) return 0;
            memcpy(memory + first, memory + entry, 12);
            break;
        }
    }
    uint8_t *map = (uint8_t *)psz_web_field_snapshot();
    if ((side_b || area != 6) ? (map && map[2] == area && map[6] == side_b * 2) : frame >= 1320)
        reached = 1;
    unsigned buttons = reached ? keys : w2c_psz__game_psz_verify_tick(&g_game_inst, mode);
    if (buttons & 0x80000000u) mode = 4;
    g_env.dbg_one_hit = area != 6 || side_b || !reached;
    g_env.dbg_kill_wave = 1;
    return psz_web_step_frame(~buttons, 0x2c00u & ~buttons, 0, 0, 0);
}
