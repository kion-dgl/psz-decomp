#ifndef PSZ_NET_WS_H
#define PSZ_NET_WS_H

#include <stdint.h>

/* Event codes shared with port/shim/port_host_api.h */
#define PSZ_WS_EV_NONE         0
#define PSZ_WS_EV_ROOMS        1
#define PSZ_WS_EV_HOSTED       2
#define PSZ_WS_EV_JOINED       3
#define PSZ_WS_EV_PEER_JOIN    4
#define PSZ_WS_EV_PEER_LEAVE   5
#define PSZ_WS_EV_DATA         6
#define PSZ_WS_EV_DISCONNECTED 7

#define PSZ_DEFAULT_NET_SERVER "wss://psz-relay.kion-87a.workers.dev"

#define PSZ_WS_MAX_ROOMS       16
#define PSZ_WS_MAX_PEERS       4

typedef struct {
    char    id[64];
    char    host_code[16]; /* 12-digit normalized FC, or "" */
    char    host_name[32];
    uint8_t beacon[80];
    int     players;
    int     friends_only;
    int     is_friend;
} PszWsRoomMeta;

typedef struct {
    int  slot;             /* 0 = Host, 1..3 = Client */
    char fc[16];           /* 12-digit normalized FC, or "" */
    char name[32];
} PszWsPeerMeta;

void        psz_ws_set_server(const char *base_url);
const char *psz_ws_get_server(void);
void        psz_ws_set_identity(const char *fc12, const char *player_name);
void        psz_ws_set_host_privacy(int friends_only);
void        psz_ws_set_friends_csv(const char *csv_codes);
int         psz_ws_host(const uint8_t *beacon, uint32_t beacon_len);
int         psz_ws_scan(void);
int         psz_ws_scan_friends(void);
void        psz_ws_stop_friend_scan(void);
void        psz_ws_arm_direct_join(const char *room_id, const uint8_t *beacon80);
int         psz_ws_join(uint32_t room_idx);
void        psz_ws_disconnect(void);
void        psz_ws_set_entry(int allow);
int         psz_ws_send_binary(const uint8_t *data, uint32_t len);
int         psz_ws_poll_event(uint8_t *out, uint32_t max_len);
int         psz_ws_get_scanned_rooms(PszWsRoomMeta *out, int max_count);
int         psz_ws_get_friend_rooms(PszWsRoomMeta *out, int max_count);
int         psz_ws_get_room_peers(PszWsPeerMeta *out, int max_count);

#endif
