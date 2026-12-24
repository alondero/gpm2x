/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040fda0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rules.h"
#include "window.h"
#include "team.h"

extern int current_music;
extern char commentary_text;
extern char cheats_on;
extern short player_team;
extern int panel_control;
extern char part_count[];
extern char mixer_loaded;
int draw_panel_control(int control, unsigned char flags);
int close_panel(unsigned char flags);
int refresh_panel(void);
unsigned int change_cash(int team, int amount);
int draw_team_bar(int redraw);
int set_cheat_mode_label(void);
int draw_cheat_panel(void);
int play_speech(int tune, int number);
unsigned int replace_removed_part(int team, int component);
int newest_part(int team, int component);

void cheat_panel_action(void)
{
    int the_row;
    int the_hfile;
    int the_team;
    int this_inner;
    int the_other_team;

    the_row = 0;
    the_team = (int)player_team;
    the_other_team = (int)player_team;
    if (((panel_control < 5) && (0 < panel_control)) || (6 < panel_control)) {
        MessageBeep(0);
    }
    switch(panel_control) {
    case 0:
        close_panel(0);
        draw_team_bar(1);
        break;
    case 1:
        for (; the_row < 0x13; the_row = the_row + 1) {
            if (replace_removed_part((int)player_team, the_row) == 0) {
                this_inner = newest_part((int)player_team, the_row);
                if (this_inner < (int)((unsigned char)part_count[the_row] - 1)) {
                    teams[player_team].part_owned[the_row][this_inner + 1] = this_inner + 1;
                }
            }
        }
        break;
    case 2:
        for (; the_row < 0x13; the_row = the_row + 1) {
            for (this_inner = 0; this_inner < (int)(unsigned int)(unsigned char)part_count[the_row]; this_inner = this_inner + 1) {
                *(&teams[player_team].part_owned[the_row][this_inner]) = this_inner;
            }
        }
        break;
    case 3:
        for (; the_row < 6; the_row = the_row + 1) {
            teams[player_team].facility_state[the_row] = 2;
        }
        break;
    case 4:
        for (; the_row < 0x13; the_row = the_row + 1) {
            rules.newest_legal_part[the_row] = (unsigned char)part_count[the_row] - 1;
            rules.next_legal_part[the_row] = rules.newest_legal_part[the_row];
        }
        rules.minimum_weight = 0;
        rules.banned_driver_aids = 0;
        rules.next_banned_driver_aids = rules.banned_driver_aids;
        rules.changed_rules = 0;
        break;
    case 6:
        change_cash((int)player_team, 5000000);
        draw_cheat_panel();
        refresh_panel();
        break;
    case 5:
        change_cash((int)player_team, -5000000);
        draw_cheat_panel();
        refresh_panel();
        break;
    case 7:
        for (the_row = 0; the_row < 0x1a; the_row = the_row + 1) {
            teams[player_team].sponsor_interest[the_row] = 0xffff;
        }
        break;
    case 8:
        the_hfile = _lopen("WAVTEST.TXT", 0);
        if (the_hfile == -1) goto switch_done;
        _hread(the_hfile, &commentary_text, 100);
        _lclose(the_hfile);
        mixer_loaded = 1;
        current_music = 0;
        play_speech(0x32, 0);
        mixer_loaded = 0;
        break;
    case 9:
        for (the_row = 0; the_row < 9; the_row = the_row + 1) {
            if ((int)teams[player_team].line_progress[the_row] < 0x5a) {
                teams[player_team].line_progress[the_row] =
                    teams[player_team].line_progress[the_row] + '\n';
            }
            else {
                teams[player_team].line_progress[the_row] = 100;
            }
        }
        break;
    case 10:
        cheats_on = 1 - (unsigned char)cheats_on;
        set_cheat_mode_label();
        draw_panel_control(10, 0);
    default:
        break;
    }
switch_done:
    ;
}
