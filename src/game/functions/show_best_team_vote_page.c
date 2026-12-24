/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004105b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int draw_best_team_vote_page(void);
int best_team_vote_page_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int play_position_tune(int team);

void show_best_team_vote_page(void)
{
    control_pictures = page_button_pictures;
    play_position_tune((int)player_team);
    load_file("contcanc.edy", control_pictures, 0x14a0);
    open_page(draw_best_team_vote_page, best_team_vote_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
