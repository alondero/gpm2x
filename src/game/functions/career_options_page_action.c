/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043bcf0.

extern unsigned short race_view_on;
extern unsigned char session_type;
extern unsigned char new_game_is_open;
extern unsigned short currency_choice[];
extern unsigned int active_control;
extern unsigned short career_length;
int show_main_page(void);
int show_difficulty_panel(unsigned int kind);
int save_or_load(int mode, char *name);
int play_commentary();

void career_options_page_action(void)
{
    career_length = 10;
    switch(active_control) {
    case 1:
        currency_choice[0] = 0;
        currency_choice[1] = 0x1a;
        career_length = 10;
        show_difficulty_panel(0);
        break;
    case 2:
        show_difficulty_panel(1);
        if (0) {
            race_view_on = 1;
            play_commentary(0x45, 0, 4, 10, 3, 0, 0);
        }
        break;
    case 3:
        career_length = 3;
        show_difficulty_panel(2);
        break;
    case 5:
        if (save_or_load(8, "") == 0) {
            new_game_is_open = 0;
            if (session_type != 0) {
            }
            else {
                show_main_page();
            }
        }
        break;
    case 4:
        career_length = 10;
        show_difficulty_panel(3);
        break;
    }
}
