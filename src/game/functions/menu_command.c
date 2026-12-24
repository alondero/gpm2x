/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00523440.

extern unsigned char session_type;
extern short race_screen;
void stop_race_clock();
void load_saved_game();
void ask_to_save_or_load();
void ask_to_restart();
void ask_to_leave_race();
void show_sound_options_panel();
void show_race_stages_panel();
void show_race_news_options_panel();
void show_help();
void show_advice_options_panel();
void show_credits_panel();
void show_about_message();

int menu_command(unsigned int command)
{
    if (session_type > 0 && command < 0xa23f && race_screen == 2) {
        stop_race_clock();
    }
    switch (command) {
    case 0x9c57:
        load_saved_game(0);
        break;
    case 0x9c58:
        ask_to_save_or_load(4);
        break;
    case 0x9c59:
        ask_to_save_or_load(0x80);
        break;
    case 0x9c54:
        ask_to_restart();
        break;
    case 0x9c55:
        ask_to_leave_race();
        break;
    case 0x9c4b:
        show_sound_options_panel(1);
        break;
    case 0x9c4c:
        show_race_stages_panel();
        break;
    case 0x9c4d:
        show_race_news_options_panel();
        break;
    case 0x9c5e:
        show_help();
        break;
    case 0x9c4f:
        show_advice_options_panel();
        break;
    case 0x9c5f:
        show_credits_panel();
        break;
    case 0x9c5d:
        show_about_message();
        break;
    default:
        return 0;
    }
    return 1;
}
