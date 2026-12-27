/* Replaces src/game/functions/write_race_state.c.
 *
 * Changed: the size of the cars in the file is that of the 39 cars of the game. The original took the size of their
 * memory, which has room for one car more here (allocate_race). A file with that car would be larger than those of the
 * original, and the original would read it past the end of its own memory.
 */
#include "lap.h"
#include "result.h"
#include "speed.h"
#include "transport.h"
#include "car.h"

#define CARS 39

extern char race_screen[];
extern char unread_race_flag_5[];
extern char race_page_was_shown[];
extern char unread_race_number_1[];
extern char cars_off_track[];
extern char unread_race_flag_1[];
extern char driver_message_first[];
extern char pole_driver[];
extern char grid_slots[];
extern char race_team[];
extern char focus_car[];
extern char page_context[];
extern char unread_race_number_2[];
extern char driver_message_shown[];
extern char car_ahead[];
extern char roll_length[];
extern char car_has_stalled[];
extern char unread_driver_flags_1[];
extern char driver_messages[];
extern char leader_lap[];
extern char unread_race_number_3[];
extern char weather_now[];
extern char race_message_texts[];
extern char lap_positions[];
extern char car_was_stepped[];
extern char unread_race_flag_2[];
extern char running_seat[];
extern char first_finisher[];
extern char car_incident[];
extern char tv_report[];
extern char tv_queue_block[];
extern char running_team[];
extern char zone_colours[];
extern char session_was_begun_early[];
extern char session_over_ticks[];
extern char car_speeds_shown[];
extern char unread_race_number_4[];
extern char ticks_between_cars[];
extern char pit_is_busy[];
extern char ticks_to_next_car[];
extern char teams_to_run[];
extern char unread_driver_flags_2[];
extern char car_incident_was_reported[];
extern char pit_board_minutes[];
extern char scrutineer_picture_shown[];
extern char race_speed[];
extern char grid_is_set[];
extern char track_step_length[];
extern char first_running_team[];
extern char start_line_width[];
extern char teams_to_run_count[];
extern char car_order[];
extern char cars_finished[];
extern char test_track[];
extern char laps_to_run[];
extern char weather_steps[];
extern char unread_race_flag_3[];
extern char grid_from_file[];
extern char helicopter_view_on[];
extern char teams_run[];
extern char car_setup_kept[];
extern char car_count[];
extern char pit_board_seconds[];
extern char unread_race_number_5[];
extern char picking_car_on_track[];
extern char target_weather[];
extern char race_ticks[];
extern char tv_coverage_teams[];
extern char default_car_data[];
extern char weather_interval[];
extern char pit_board_fraction[];
extern char fastest_lap_hundredths[];
extern char unread_driver_flags_3[];
extern char announced_weather[];
extern char unread_race_flag_6[];
extern char race_flags[];
extern char driver_message_next[];
extern char unread_driver_flags_4[];
extern char cars_on_track[];
extern char race_step_count[];
extern char unread_race_table[];
extern char grid_page_was_shown[];
extern char unread_driver_flags_5[];
extern char race_page_open[];
extern char session_started[];
extern char race_seat[];
extern char time_per_point[];
extern char race_message_shown[];
extern char last_driver_message[];
extern char spare_results[];
extern char unread_session_flag_1[];
extern char unread_session_flag_2[];
extern char track_number[];
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int write_race_state(int file)
{
    int the_buffer;
    short buffer_2;

    buffer_2 = 1;
    if (_lwrite(file, (int)&buffer_2, 2) == -1) {
        return 0;
    }
    buffer_2 = 0;
    if (_lwrite(file, (int)&buffer_2, 2) == -1) {
        return 0;
    }
    *(short *)&the_buffer = CARS * sizeof(struct car);
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&cars[0], the_buffer & 0xffff) == -1) {
        return 0;
    }
    *(short *)&the_buffer = 0x55c;
    if (_lwrite(file, (int)&the_buffer, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)team_transport, the_buffer & 0xffff) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)straight_speeds, 0x1f8) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)corner_speeds, 0x1f8) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)first_finisher, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)target_weather, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_is_set, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_was_begun_early, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)focus_car, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_seat, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)track_number, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)start_line_width, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)zone_colours, 0x12c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_results, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_times, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)last_lap_times, 0x222) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)lap_positions, 0xdb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_driver_flags_3, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_incident, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_has_stalled, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)leader_lap, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)time_per_point, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_flags, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_order, 0x4e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_is_set, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)best_laps, 0x138) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_incident_was_reported, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_page_open, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)roll_length, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_page_was_shown, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_setup_kept, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_session_flag_1, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_session_flag_2, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_over_ticks, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)helicopter_view_on, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)first_finisher, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)cars_finished, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)cars_off_track, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)transport_plans, 0xb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)time_per_point, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)track_step_length, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_message_texts, 0x5e6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_message_shown, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_was_stepped, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)picking_car_on_track, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_ahead, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_is_busy, 0x10) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_board_minutes, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_board_seconds, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pit_board_fraction, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_started, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)fastest_lap_hundredths, 4) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_flag_5, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tv_queue_block, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_flag_1, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_flag_3, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)scrutineer_picture_shown, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_slots, 0x140) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)zone_colours, 0x12c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)session_was_begun_early, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)lap_positions, 0xdb6) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)default_car_data, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)grid_from_file, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_speeds_shown, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)test_track, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)weather_interval, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_flag_2, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)weather_steps, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_step_count, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)weather_now, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_ticks, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)target_weather, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tv_report, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)announced_weather, 0x28) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)tv_coverage_teams, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)cars_on_track, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_flag_6, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)ticks_between_cars, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)ticks_to_next_car, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)running_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)running_seat, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)first_running_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)teams_run, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)teams_to_run_count, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_speed, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)car_count, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)teams_to_run, 0xe) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&race_finishers, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&qualifying_times, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)spare_results, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)&fastest_pit_times, 0x30e) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_table, 0x186) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_messages, 0x186) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_driver_flags_4, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_message_shown, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_driver_flags_1, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_message_first, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_driver_flags_2, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_message_next, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_driver_flags_5, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)last_driver_message, 0x27) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)laps_to_run, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)page_context, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_number_4, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_number_2, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_number_5, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_number_1, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)unread_race_number_3, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_flags, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)start_line_width, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)focus_car, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_team, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_seat, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)pole_driver, 1) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_page_was_shown, 2) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)race_screen, 2) == -1) {
        return 0;
    }
    return 1;
}
