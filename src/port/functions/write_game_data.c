/* Replaces src/game/functions/write_game_data.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: a number of bytes,
 * when everything was written. Callers only ask whether it is 0.
 */
#include "rules.h"
#include "chassis.h"
#include "lap.h"
#include "mail.h"
#include "news.h"
#include "result.h"
#include "sponsor.h"
#include "supplier.h"
#include "track.h"
#include "transport.h"
#include "numbered_part.h"

extern char last_grand_prix[];
extern char news_page_stories[];
extern char spare_news[];
extern char mail_count[];
extern char car_incident[];
extern char driver_incidents[];
extern char tv_coverage_teams[];
extern char session_type[];
extern char shown_cars[];
extern char race_index[];
extern char season_number[];
extern char player_team[];
extern char game_settings[];
extern char shown_news_count[];
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int write_game_data(int file)
{
    short the_buffer;

    the_buffer = 1;
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    the_buffer = 3;
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)game_settings, 0x132) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&rules, 0x60) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)player_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)last_grand_prix, 0x14) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)sponsors, 0x2a4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)chassis, 0x17a0) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tyre_suppliers, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)parts_suppliers, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)security_firms, 0xd8) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)numbered_parts, 0x154) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)current_track.name, 0x94) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tracks, 0xb90) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_track.name, 0x94) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_index, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)season_number, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)mail_count, 0x1a) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)mail, 0x954c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)shown_news_count, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)news_page_stories, 0x69) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)fuel_suppliers, 0xb4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_results, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tv_coverage_teams, 6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)transport_plans, 0xb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)latest_news.stories, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_news.stories, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)spare_news, 0x3662) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)lap_times, 0xa488) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_time_at_lap, 0xa488) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)shown_cars, 0x126) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_incident, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&race_finishers, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_incidents, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_type, 1) == -1) {
        return 0;
    }
    return 1;
}
