/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e4e90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "score.h"

extern short page_context;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern char team_bar_shown;
extern int control_count;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int play_position_tune(int team);
int draw_high_scores_page(void);
int high_scores_page_action(void);
int load_high_scores(void);

void show_high_scores_page(void)
{
    if (page_context != 0) {
        control_pictures = page_button_pictures;
        play_position_tune((int)player_team);
        load_file("contcanc.edy", control_pictures, 0x14a0);
    }
    load_file_block("cfghots.edy", control_pictures + 0x14a0, 0x14a0, 2);
    load_high_scores();
    open_page((void *)draw_high_scores_page, (void *)high_scores_page_action, (void *)no_key_action);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 500, 0x199, 0, 0x401b, 0, 3, 0);
    if (high_scores.count == 0) {
        disable_control(control_count - 1);
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    show_page(0);
    (*(unsigned char *)((char *)&team_bar_shown)) = 0;
}
