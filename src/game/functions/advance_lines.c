/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c1e10.

#include "rules.h"
#include "staff.h"
#include "team.h"

extern unsigned char DAT_0069cf0c;
extern short race_index;
struct week_work { short design; short mechanics; short engineering; short unknown_06; };
extern int find_designer();
extern struct week_work work_on_line();
extern int team_has_test_car();
extern int send_mail();
extern int rand();

void advance_lines(int team)
{
    int this_building_weeks;
    int finished_first;
    int weeks_of_design;
    int engineers_weeks;
    struct week_work week_work_l;
    int finished;
    int k;
    int this_first_work[9] = {0x3e8, 0x3e8, 0x6d6, 0x177, 0x1f4, 0x2ee, 0x2ee, 0x258, 0x384};
    int step_work[9] = {0x384, 0x384, 0x384, 0x96, 0x46, 0x50, 0x50, 0x46, 0x64};
    int progress_gain;
    int this_design_speed;
    int week_engineering_4;
    int line_progress_n_a;
    int the_gains[11] = {0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa, 0xa};
    int levels_before[10];
    int count_n;
    int mechanics_speed;
    int weeks_to_go;
    int this_engineering_speed;
    int this_total_needed;
    int design_time;
    int mechanics_weekly;
    int unread_8;

    unread_8 = 0;
    count_n = 0;
    for (k = 0; k < 9; k++) {
        levels_before[k] = teams[team].line_progress[k] / 0xa;
        if (teams[team].line_progress[k] < 0x64) {
            week_work_l = work_on_line(team, k);
            this_design_speed = week_work_l.design;
            design_time = this_design_speed;
            this_engineering_speed = week_work_l.engineering;
            week_engineering_4 = this_engineering_speed;
            mechanics_speed = week_work_l.mechanics;
            mechanics_weekly = mechanics_speed;
            if (rules.races_in_season - 1 == race_index) {
                this_engineering_speed <<= 2;
                this_design_speed <<= 2;
                mechanics_speed <<= 2;
            }
            if (team_has_test_car(team) != 0) {
                this_engineering_speed = this_engineering_speed * 0x69;
                this_design_speed = this_design_speed * 0x69;
                mechanics_speed = mechanics_speed * 0x69;
                this_engineering_speed = (unsigned int)this_engineering_speed / 0x64;
                this_design_speed = (unsigned int)this_design_speed / 0x64;
                mechanics_speed = (unsigned int)mechanics_speed / 0x64;
            }
            this_total_needed = teams[team].line_progress[k] / 0xa * step_work[k] + this_first_work[k];
            *(unsigned int *)&this_total_needed >>= 2;
            line_progress_n_a = teams[team].line_progress[k];
            while (teams[team].line_progress[k] / 0xa * 0xa + 0xa > line_progress_n_a) {
                progress_gain = the_gains[line_progress_n_a / 0xa];
                line_progress_n_a += progress_gain;
                count_n++;
                if (count_n > 0xa) {
                    break;
                }
            }
            if (count_n != 0) {
                this_total_needed = this_total_needed * count_n;
            }
            teams[team].line_needed[k].design = this_total_needed;
            teams[team].line_needed[k].engineering = this_total_needed;
            teams[team].line_needed[k].mechanics = this_total_needed;
            if (teams[team].line_done[k].design < this_total_needed) {
                teams[team].line_done[k].design += this_design_speed;
            }
            if (teams[team].line_done[k].design >= (unsigned int)this_total_needed >> 1) {
                if (teams[team].line_done[k].engineering < this_total_needed) {
                    teams[team].line_done[k].engineering += this_engineering_speed;
                }
                if (teams[team].line_done[k].engineering >= (unsigned int)this_total_needed >> 1) {
                    if (teams[team].line_done[k].mechanics < (unsigned int)this_total_needed >> 2) {
                        teams[team].line_done[k].mechanics += mechanics_speed;
                    }
                    if ((teams[team].line_done[k].design < this_total_needed || teams[team].line_done[k].engineering < this_total_needed) && teams[team].line_done[k].mechanics >= (unsigned int)(this_total_needed * 0x5a) / 0x190) {
                        teams[team].line_done[k].mechanics = (unsigned int)(this_total_needed * 0x5a) / 0x190;
                    }
                }
            }
            finished = 0;
            if (teams[team].line_done[k].design >= this_total_needed) {
                finished |= 1;
            }
            else {
                finished |= 2;
            }
            if (teams[team].line_done[k].design >= (unsigned int)this_total_needed >> 1) {
                if (teams[team].line_done[k].engineering >= this_total_needed) {
                    finished |= 4;
                }
                else {
                    if (teams[team].line_done[k].engineering > 0) {
                        finished |= 8;
                    }
                    else {
                        finished |= 0x10;
                    }
                }
            }
            if (teams[team].line_done[k].design >= this_total_needed && teams[team].line_done[k].engineering >= this_total_needed && teams[team].line_done[k].mechanics >= (unsigned int)this_total_needed >> 2) {
                teams[team].line_progress[k] = (unsigned char)the_gains[teams[team].line_progress[k] / 0xa] + teams[team].line_progress[k];
                if (teams[team].line_progress[k] / 0xa != levels_before[k]) {
                    finished |= 0x20;
                    teams[team].line_done[k].mechanics = 0;
                    teams[team].line_done[k].engineering = teams[team].line_done[k].mechanics;
                    teams[team].line_done[k].design = teams[team].line_done[k].engineering;
                    if (teams[team].line_progress[k] >= 0x64) {
                        teams[team].line_share[0].line[k] = 0;
                        teams[team].line_share[1].line[k] = 0;
                        teams[team].line_share[2].line[k] = 0;
                    }
                }
                else {
                    finished |= 0x40;
                }
            }
            else {
                if (teams[team].line_done[k].mechanics > 0) {
                    finished |= 0x40;
                }
            }
            weeks_to_go = 0;
            if ((~finished & 0x20) != 0) {
                weeks_of_design = 0;
                engineers_weeks = 0;
                this_building_weeks = 0;
                finished_first = finished;
                if (teams[team].line_done[k].design < this_total_needed) {
                    if (this_design_speed == 0) {
                        finished |= 0x80;
                    }
                    else {
                        weeks_of_design = (unsigned int)(this_total_needed - teams[team].line_done[k].design) / design_time;
                    }
                }
                if (teams[team].line_done[k].engineering < this_total_needed) {
                    if (this_engineering_speed == 0) {
                        finished |= 0x100;
                    }
                    else {
                        engineers_weeks = (unsigned int)(this_total_needed - teams[team].line_done[k].engineering) / week_engineering_4;
                    }
                }
                if (teams[team].line_done[k].mechanics < (unsigned int)this_total_needed >> 2) {
                    if (mechanics_speed == 0) {
                        finished |= 0x200;
                    }
                    else {
                        this_building_weeks = (unsigned int)(((unsigned int)this_total_needed >> 2) - teams[team].line_done[k].mechanics) / mechanics_weekly;
                    }
                }
                if (finished == finished_first) {
                    weeks_to_go = (engineers_weeks >> 1 > weeks_of_design >> 1 ? engineers_weeks >> 1 : weeks_of_design >> 1) + (engineers_weeks >> 1 > this_building_weeks ? engineers_weeks >> 1 : this_building_weeks) + (weeks_of_design >> 1);
                    switch (designers[find_designer(team)].ability) {
                    case 0:
                    case 1:
                        weeks_to_go = -3;
                        break;
                    case 2:
                    case 3:
                        if (race_index < 6) {
                            weeks_to_go = -2;
                        }
                        else {
                            weeks_to_go = -1;
                        }
                        break;
                    case 4:
                    case 5:
                        weeks_to_go += rand() * 0xa / 0x7fff - rand() * 5 / 0x7fff;
                        break;
                    case 6:
                    case 7:
                        weeks_to_go += rand() * 6 / 0x7fff - rand() * 3 / 0x7fff;
                        break;
                    }
                }
            }
            if (teams[team].line_progress[k] > 0x64) {
                teams[team].line_progress[k] = 0x64;
            }
            if (teams[team].line_share[0].line[k] != 0 || teams[team].line_share[1].line[k] != 0 || teams[team].line_share[2].line[k] != 0) {
                send_mail(team, 0, 1, 0, k, finished, weeks_to_go, teams[team].line_done[k].design, teams[team].line_done[k].engineering, teams[team].line_done[k].mechanics, this_total_needed, the_gains[teams[team].line_progress[k] / 0xa], -1);
            }
        }
        if (teams[team].line_progress[k] > 0x64) {
            teams[team].line_progress[k] = 0x64;
        }
    }
}
