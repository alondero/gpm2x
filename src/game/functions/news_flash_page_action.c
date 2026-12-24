/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e81d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern int (*news_flash_finished_call)();
extern unsigned char news_flash_story;
extern unsigned int news_flash_amount;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int active_control;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int book_payment(unsigned int team, int item, int amount);
unsigned char * money_text(unsigned int amount);
int sprintf();

void news_flash_page_action(void)
{
    char this_text[300];

    if (active_control == 1) {
        if (news_flash_story == ' ') {
            sprintf(this_text, load_text(7999), money_text(news_flash_amount));
            show_message(main_window, this_text, load_title(0x1ede), 0);
            book_payment((int)player_team, 0x1b, news_flash_amount);
        }
        (*news_flash_finished_call)();
    }
}
