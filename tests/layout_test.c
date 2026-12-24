/* Every table that the headers describe has to fit into the space that src/game/variables.asm gives it, which is the
 * space it had in the original. The compiler has to pack structures as in 1996 for that (CMakeLists.txt, /Zp2).
 */
#include <stdio.h>

#include "chassis.h"
#include "control.h"
#include "course.h"
#include "coverage.h"
#include "driver.h"
#include "engine.h"
#include "event.h"
#include "kept_packet.h"
#include "lap.h"
#include "link_settings.h"
#include "mail.h"
#include "message_window.h"
#include "network.h"
#include "network_state.h"
#include "news.h"
#include "numbered_part.h"
#include "part.h"
#include "player_ready.h"
#include "popup.h"
#include "question.h"
#include "result.h"
#include "rules.h"
#include "score.h"
#include "settings.h"
#include "speed.h"
#include "sponsor.h"
#include "staff.h"
#include "supplier.h"
#include "team.h"
#include "testing.h"
#include "text_field.h"
#include "text_metrics.h"
#include "track.h"
#include "transport.h"
#include "window.h"
#include "window_place.h"

/* What follows a table and has no header. */
extern char baton_wait_ticks[];
extern char big_font[];
extern char buffer_handles[];
extern char car_out_count[];
extern char cars_off_track[];
extern char circuit_choice_from_setup[];
extern char commercial_manager_names[];
extern char course_mark_y[];
extern char coverage_flags[];
extern char designer_names[];
extern char driver_message_first[];
extern char engineer_names[];
extern char finished_race[];
extern char first_listed_component[];
extern char game_colours[];
extern char game_settings[];
extern char glyph_index[];
extern char going_to_race[];
extern char has_baton[];
extern char host_dialog[];
extern char invented_name_number[];
extern char link_packet[];
extern char mail_count[];
extern char manufacturer_names[];
extern char mechanic_names[];
extern char message_first_rectangle[];
extern char modal_dialog_proc[];
extern char modal_title[];
extern char news_flash_finished_call[];
extern char news_flash_story[];
extern char news_page_stories[];
extern char notice_dialog_call[];
extern char original_commercial_manager_names[];
extern char original_mechanic_names[];
extern char page_height[];
extern char pit_board_fraction[];
extern char players_at_announcement[];
extern char race_event_count[];
extern char session_over_ticks[];
extern char sponsor_money_share[];
extern char tag_timer_id[];
extern char team_names[];
extern char text_field_text[];
extern char ticks_between_cars[];
extern char ticks_to_next_car[];
extern char tunnel_opened_from_setup[];
extern char tunnel_point_count[];
extern char typed_machine_name[];
extern char unread_driver_flags_4[];
extern char unread_driver_flags_5[];
extern char unread_race_flag_4[];

static int failures;

static void fits(const char *name, const void *start, unsigned size, const void *next)
{
    unsigned space = (unsigned)((const char *)next - (const char *)start);

    if (size > space) {
        printf("FAILED: %s needs %u bytes and has %u\n", name, size, space);
        failures++;
    }
}

#define FITS(table, next) fits(#table, &table, sizeof(table), &next)

int main(void)
{
    FITS(chassis, manufacturer_names);
    FITS(page_controls, page_height);
    FITS(panel_controls, buffer_handles);
    FITS(course, tunnel_point_count);
    FITS(tv_events, coverage_flags);
    FITS(two_cars_messages, unread_driver_flags_5);
    FITS(race_events, race_event_count);
    FITS(drivers, designer_names);
    FITS(engines, team_names);
    FITS(events, finished_race);
    FITS(kept_packets, outgoing_transfer);
    FITS(lap_times, unread_driver_flags_4);
    FITS(race_time_at_lap, going_to_race);
    FITS(best_laps, driver_message_first);
    FITS(link_settings, has_baton);
    FITS(mail, mail_count);
    FITS(message_window, link_packet);
    FITS(link_players, players_at_announcement);
    FITS(link_machines, host_dialog);
    FITS(network, modal_title);
    FITS(latest_news, news_page_stories);
    FITS(race_news, news_flash_story);
    FITS(news_flash, news_flash_finished_call);
    FITS(numbered_parts, sponsors);
    FITS(parts, numbered_parts);
    FITS(player_ready, typed_machine_name);
    FITS(cars_out, car_out_count);
    FITS(menu_lines, game_settings);
    FITS(tag_players, tag_timer_id);
    FITS(outgoing_transfer, notice_dialog_call);
    FITS(arriving_transfer, modal_dialog_proc);
    FITS(player_question, baton_wait_ticks);
    FITS(race_results, unread_race_flag_4);
    FITS(race_finishers, sponsor_money_share);
    FITS(qualifying_times, original_mechanic_names);
    FITS(fastest_pit_times, commercial_managers);
    FITS(race_times, session_over_ticks);
    FITS(last_lap_times, cars_off_track);
    FITS(rules, fastest_pit_times);
    FITS(high_scores, mail);
    FITS(settings, chassis);
    FITS(straight_speeds, tunnel_opened_from_setup);
    FITS(corner_speeds, first_listed_component);
    FITS(sponsors, commercial_manager_names);
    FITS(wealth_groups, events);
    FITS(designers, settings);
    FITS(engineers, engineer_names);
    FITS(mechanics, invented_name_number);
    FITS(commercial_managers, mechanic_names);
    FITS(tyre_suppliers, big_font);
    FITS(parts_suppliers, tyre_suppliers);
    FITS(fuel_suppliers, game_colours);
    FITS(security_firms, glyph_index);
    FITS(teams, current_track);
    FITS(test_results, pit_board_fraction);
    FITS(text_field, text_field_text);
    FITS(message_window_metrics, message_first_rectangle);
    FITS(tracks, original_commercial_manager_names);
    FITS(current_track, engineers);
    FITS(session_track, circuit_choice_from_setup);
    FITS(team_transport, ticks_to_next_car);
    FITS(transport_plans, ticks_between_cars);
    FITS(windows, course_mark_y);
    FITS(window_places, windows);
    if (failures == 0) {
        printf("every table fits\n");
    }
    return failures != 0;
}
