/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* A race before it starts: sound, commentary and repairs.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

unsigned int sending_all_pit_stops = 0;
int session_was_resumed = 0;
unsigned char race_timer_is_running = 0;
char unread_session_flag_1 = 1;
char unread_session_flag_2 = 0;

/* How much of a race each fuel tank lasts. */
unsigned char fuel_tank_percentages[7] = {100, 90, 80, 70, 60, 50, 40};

short track_number = 15;

/* 99 is none. */
int held_up_car = 99;
int held_up_ticks = 0;
unsigned char race_tune = 0;
char track_clicks = 0;
unsigned char scrutineer_picture = 0;
int last_announced_car = -1;

char wanted_file_name[260] = "*.gps";

char last_file_name[260] = "none";

char last_custom_file_name[260] = "*.gcf";

int wanted_music = 0;
char mixer_loaded = 0;
unsigned short music_device = 0;

char sound_after_speech[200] = "none";

char sound_after_effect[200] = "none";

/* The phrase that play_commentary says next, for each kind of event. */
int next_pits_phrase = 1;
int next_penalty_phrase = 2;
int next_flag_phrase = 1;
int next_lost_place_phrase = 1;
int next_overtaking_phrase = 7;
int next_spin_phrase = 1;
int next_engine_phrase = 1;
int next_tyre_phrase = 1;
int next_crash_phrase = 1;
int pit_stops_expected = 0;
int results_roll_step = 0;

/* Components that a pit stop can repair (component_names), and the time each takes. */
unsigned char damaged_components[4] = {14, 13, 18, 17};

unsigned short repair_times[4] = {450, 350, 150, 250};

/* -1 is none. */
unsigned int chosen_repair = 4294967295;
unsigned char tv_report_is_closing = 0;
