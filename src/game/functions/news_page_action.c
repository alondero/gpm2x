/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e7d60.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy
#include "news.h"
#include "control.h"

extern char news_page_stories;
extern char waiting_page_stories;
extern short page_context;
extern int page_choice_1;
extern char ui_mode;
extern int main_window;
extern int panel_control;
extern int active_control;
extern char shown_news_count;
extern unsigned char more_news_waiting;
extern char waiting_news_count;
int show_main_page(void);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int enable_control(int control, int redraw);
int icon_bar_action(void);
int next_event(void);
int show_career_end_page(void);
int open_developer_page(void);
int memcpy();

void news_page_action(void)
{
    HMENU the_menu;

    switch(chosen_value()) {
    case 1:
        if (more_news_waiting != 0) {
            more_news_waiting = 0;
            shown_news_count = waiting_news_count;
            memcpy(&news_page_stories, &waiting_page_stories, 0xae);
        }
        enable_control(0, 0);
        if (page_context == 0) {
            show_main_page();
        }
        else if (page_context == 10) {
            next_event();
        }
        else {
            show_career_end_page();
        }
        break;
    case 2:
        page_choice_1 = page_choice_1 + 1;
        if (shown_news->count - 1 == page_choice_1) {
            dim_control(2, 0);
        }
        undim_control(3, 0);
        show_page(0);
        break;
    case 3:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            dim_control(3, 0);
        }
        undim_control(2, 0);
        show_page(0);
        break;
    case 4:
        the_menu = GetSystemMenu(main_window, 0);
        AppendMenuA(the_menu, 0x800, 100, (LPCSTR)0x0);
        AppendMenuA(the_menu, 0, 100, "Click Me For A Cheat!");
        break;
    case 5:
        open_developer_page();
        break;
    default:
        icon_bar_action();
        break;
    }
}
