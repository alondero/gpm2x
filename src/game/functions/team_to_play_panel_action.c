/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448770.

typedef int code();

extern unsigned char unread_race_flag_2;
extern unsigned int team_to_play_kind;
extern unsigned char page_background;
int close_panel(unsigned char flags);
int no_key_action(void);
int show_main_page(void);
int load_backdrop(char *name, unsigned int flags);
int load_icon_bar(void);
int start_time_limit(void);
int update_race_panel(unsigned int mask, unsigned int now);
int resume_race_clock(void);
int fade_to_black(code *callback);

void team_to_play_panel_action(void)
{
    if (team_to_play_kind == 1) {
        close_panel(0);
        resume_race_clock();
        unread_race_flag_2 = 0;
        update_race_panel(0xffff, 1);
    }
    else {
        if (team_to_play_kind == 3) {
            fade_to_black(no_key_action);
            load_backdrop("dumgame.pcx", 0x104);
            load_icon_bar();
        }
        close_panel(4);
        page_background = 0xff;
        show_main_page();
        start_time_limit();
    }
}
