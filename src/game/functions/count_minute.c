/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448590.

extern unsigned char minutes_used;
extern unsigned char test_is_under_way;
extern unsigned char ui_mode;
extern unsigned char time_limit_minutes;
int close_panel(unsigned char flags);
int next_player_team(void);
int show_team_to_play_panel(unsigned int kind);
int draw_time_limit(int background_is_drawn, int redraw);
int stop_time_limit(void);

void count_minute(void)
{
    ++minutes_used;
    if ((int)(unsigned int)minutes_used < (int)(char)time_limit_minutes) {
        draw_time_limit(0, 1);
    }
    else {
        stop_time_limit();
        next_player_team();
        if ((int)(char)ui_mode == 10) {
            close_panel(4);
        }
        draw_time_limit(0, 1);
        if ((unsigned int)(unsigned char)test_is_under_way != 0) {
            show_team_to_play_panel(3);
        }
        else {
            show_team_to_play_panel(0);
        }
    }
}
