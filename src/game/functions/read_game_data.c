/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004af9c0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define memset memset_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
#undef memset
#undef strcpy
#include "network_state.h"
#include "rules.h"
#include "lap.h"
#include "supplier.h"
#include "transport.h"
#include "network.h"
#include "news.h"
#include "sponsor.h"
#include "mail.h"
#include "result.h"
#include "track.h"
#include "chassis.h"
#include "team.h"
#include "numbered_part.h"

extern int prefers_two_cars_page;
extern char last_grand_prix;
extern char news_page_stories;
extern char spare_news;
extern char mail_count;
extern char car_incident;
extern char driver_incidents;
extern char tv_coverage_teams;
extern char session_type;
extern char shown_cars;
extern short two_cars_view_on;
extern char team_names;
extern short race_index;
extern char season_number;
extern char player_team;
extern char game_settings;
extern char shown_news_count;
int set_engine_acceleration(void);
int memset();
int strcpy();

unsigned int read_game_data(HFILE file)
{
    unsigned char this_buffer [4];
    int team;
    short buffer [2];

    _lread(file, this_buffer, 2);
    _lread(file, buffer, 2);
    _lread(file, &game_settings, 0x132);
    _lread(file, &rules, 0x60);
    _lread(file, &player_team, 2);
    _lread(file, &last_grand_prix, 0x14);
    _lread(file, &sponsors[0], 0x2a4);
    _lread(file, chassis[0], 0x17a0);
    _lread(file, tyre_suppliers[0].name, 0xb4);
    _lread(file, parts_suppliers[0].name, 0xb4);
    _lread(file, security_firms[0].name, 0xd8);
    _lread(file, &numbered_parts, 0x154);
    _lread(file, current_track.name, 0x94);
    _lread(file, tracks[0].name, 0xb90);
    _lread(file, session_track.name, 0x94);
    _lread(file, &race_index, 2);
    _lread(file, &season_number, 1);
    _lread(file, &mail_count, 0x1a);
    _lread(file, mail[0], 0x954c);
    _lread(file, &shown_news_count, 1);
    _lread(file, &news_page_stories, 0x69);
    _lread(file, fuel_suppliers[0].name, 0xb4);
    _lread(file, &race_results[0], 0x222);
    _lread(file, &tv_coverage_teams, 6);
    _lread(file, transport_plans[0].wanted, 0xb6);
    _lread(file, latest_news.stories, 0x3662);
    _lread(file, race_news.stories, 0x3662);
    _lread(file, &spare_news, 0x3662);
    _lread(file, lap_times[0], 0xa488);
    _lread(file, race_time_at_lap[0], 0xa488);
    _lread(file, &shown_cars, 0x126);
    _lread(file, &car_incident, 0x27);
    _lread(file, &race_finishers, 0x30e);
    if (buffer[0] >= 3) {
        _lread(file, &driver_incidents, 0x27);
    }
    else {
        memset(&driver_incidents, 0, 0x27);
    }
    _lread(file, &session_type, 1);
    current_track = tracks[rules.season_tracks[race_index]];
    prefers_two_cars_page = (int)two_cars_view_on;
    set_engine_acceleration();
    if (network.mode != 0) {
        for (team = 0; team < network.players; team = 1 + team) {
            strcpy(((char *)&link_players[team]) + 4,
                &team_names + (unsigned int)teams[team].name * 0x14);
        }
    }
    return 1;
}
