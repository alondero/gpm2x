/* Keys that the original did not have. src/platform/view.c asks here about every key before the game sees it.
 *
 * The keys that belong to the race work on the pages of a session only, and none works while the player types a text.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "network_state.h"

#include "../platform/options.h"
#include "../platform/options_page.h"
#include "../platform/shortcuts.h"
#include "../platform/view.h"
#include "race_pace.h"

#define UI_MENU 2
#define UI_PAGE 11

extern char ui_mode;
extern int main_window;
extern int page_draw;
extern int current_window;
extern int movie;
extern unsigned char exit_was_asked;
extern int message_box_state;
extern char team_bar_shown;
extern unsigned char session_type;
extern unsigned short race_flags;
extern int race_clock_needs_start;
extern int race_clock_stopped;
extern char music_is_paused;
extern int sound_is_playing;
extern int restart_sound;
extern int current_music;
int draw_race_page();
int draw_two_cars_page();
int draw_race_buttons(unsigned int unused_button, int redraw);
void stop_race_clock(void);
void start_race_clock(void);
void pause_music();
void resume_music();
void ask_to_save_or_load(int mode);
void load_saved_game(unsigned char *name);
void set_window_title(int mode);

const char shortcut_help[] =
    "F1\tThis help\n"
    "F10\tOptions of gpm2x\n"
    "F11 or Alt+Enter\tFull screen\n"
    "Ctrl+1 to Ctrl+4\tWindow 1 to 4 times as large as the original\n"
    "Ctrl+S\tSave the game (at your desk)\n"
    "Ctrl+O\tOpen a saved game (at your desk)\n"
    "\n"
    "On the track\n"
    "Enter or Pause\tStart, pause and go on\n"
    "F\tFast forward, on and off\n"
    "Left and Right\tSlower and faster\n"
    "Space\tNext driver\n"
    "P\tPit stops\n"
    "O\tOrders to the driver\n"
    "1 to 5\tThe five buttons beside the telephone\n"
    "=\tOther buttons there: standings, race windows, both cars\n"
    "W\tWeather\n"
    "Escape\tLeave the session\n"
    "\n"
    "Hold Shift while you move a race window to keep it from snapping to edges.";

static int is_on_race_page(void)
{
    return session_type != 0 && ui_mode == UI_PAGE && page_draw == (int)draw_race_page;
}

/* What the button with the flag does (race_page_action, control 0x1d). */
static void pause_or_go_on(void)
{
    if ((race_flags & 0x100) != 0) {
        stop_race_clock();
        race_clock_needs_start = 1;
        race_clock_stopped = 0;
        pause_music();
        sound_is_playing = 1;
    }
    else {
        start_race_clock();
        if (music_is_paused == 1) {
            sound_is_playing = 0;
            restart_sound = 0;
            current_music = 0;
            resume_music();
        }
    }
    draw_race_buttons(0, 1);
}

static int game_takes_commands(void)
{
    return ui_mode == UI_PAGE && team_bar_shown != 0 && movie == 0 && exit_was_asked == 0 && message_box_state != 1;
}

int shortcut_pressed(unsigned int message, int key, int is_repeated)
{
    int control = GetKeyState(VK_CONTROL) < 0;

    if (!option(OPTION_SHORTCUTS)) {
        return 0;
    }
    if (message == WM_SYSCHAR) {
        return key == VK_RETURN; /* or Windows beeps after Alt+Enter */
    }
    if (message != WM_KEYDOWN && message != WM_SYSKEYDOWN) {
        return 0;
    }
    if (key == VK_F11 || (message == WM_SYSKEYDOWN && key == VK_RETURN)) {
        if (!is_repeated) {
            set_option(OPTION_FULL_SCREEN, !option(OPTION_FULL_SCREEN));
            view_options_changed();
        }
        return 1;
    }
    if (key == VK_F10 && !control) {
        if (!is_repeated) {
            int was_running = is_on_race_page() && (race_flags & 0x100) != 0 && network.mode == 0;

            if (was_running) {
                stop_race_clock();
            }
            show_options_page(main_window);
            if (was_running) {
                start_race_clock();
            }
        }
        return 1;
    }
    if (message != WM_KEYDOWN) {
        return 0;
    }
    if (control) {
        if (key >= '1' && key <= '4') {
            view_set_scale((key - '0') * 100);
            return 1;
        }
        if ((key == 'S' || key == 'O') && !is_repeated && game_takes_commands()) {
            if (key == 'S') {
                ask_to_save_or_load(4);
            }
            else {
                load_saved_game(0);
            }
            return 1;
        }
        return 0;
    }
    /* Letters that show_race_page gives to its buttons stay the game's: P, O, W, = and 1 to 5. */
    if (is_on_race_page() && current_window == 0 && !is_repeated) {
        if (key == VK_PAUSE && network.mode == 0) {
            pause_or_go_on();
            return 1;
        }
        if (key == 'F' && network.mode == 0) {
            race_is_fast = !race_is_fast;
            set_window_title(0);
            return 1;
        }
    }
    return 0;
}
