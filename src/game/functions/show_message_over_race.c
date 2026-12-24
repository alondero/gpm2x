/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d6d0.

extern unsigned int current_window;
extern char race_page_open;
extern char session_started;
extern int window_handle;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int resume_race_clock(void);
int stop_race_clock(void);

unsigned int show_message_over_race(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags)
{
    int the_state_copy;
    int context_copy_2;
    int this_result;
    char this_saved;

    the_state_copy = current_window;
    context_copy_2 = window_handle;
    this_saved = race_page_open;
    race_page_open = 0;
    stop_race_clock();
    this_result = show_message(window_handle, text, title, flags);
    race_page_open = this_saved;
    if ((int)(char)session_started == 1) {
        if ((unsigned int)(unsigned char)race_page_open == 1) {
            resume_race_clock();
        }
    }
    return this_result;
}
