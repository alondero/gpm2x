/* Replaces src/game/functions/ask_to_exit.c.
 *
 * Changed: with the option skip_quit_question the game ends without the question.
 */

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#include "text.h"
#include "../../platform/options.h"

extern unsigned char session_type;
extern unsigned short race_flags;
extern unsigned char unsaved_changes;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char exit_was_asked;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int start_race_clock(void);
int close_windows(void);
int hide_windows(void);
int show_windows(void);
int lower_windows_count(void);
int raise_windows_count(void);
int sprintf();
int strcat();

int ask_to_exit(void)
{
    int result_4;
    char this_text[500];

    if (exit_was_asked != 0) {
        return 2;
    }
    if (option(OPTION_SKIP_QUIT_QUESTION)) {
        close_windows();
        return 1;
    }
    exit_was_asked = 1;
    hide_windows();
    lower_windows_count();
    sprintf(this_text, "%s", load_text(0x128e));
    if (unsaved_changes != 0) {
        strcat(this_text, "\n\n");
        strcat(this_text, load_text(0x3b81));
    }
    strcat(this_text, "\n\n");
    strcat(this_text, load_text(0x251c));
    result_4 = show_message(main_window, this_text, load_title(0x12ef), 0x31);
    if (result_4 == 2) {
        raise_windows_count();
        show_windows();
    }
    else {
        close_windows();
    }
    if ((session_type != 0) || ((race_flags & 8) != 0)) {
        start_race_clock();
    }
    exit_was_asked = 0;
    return result_4;
}
