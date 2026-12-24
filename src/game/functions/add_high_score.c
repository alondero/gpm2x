/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5330.

#include "score.h"
#include "network_state.h"
#include "team.h"
#include "message_type.h"

extern unsigned char team_names;
extern unsigned short current_year;
extern unsigned char * manager_names[];
int load_high_scores(void);
int insert_high_score(unsigned short *data);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int _strdate();
int strcpy();

void add_high_score(int other_team)
{
    struct high_score *score;

    load_high_scores();
    score = &high_scores.rows[15];
    score->year = current_year;
    strcpy(score->team, &team_names + (unsigned int)teams[other_team].name * 0x14);
    strcpy(score->manager, manager_names[teams[other_team].manager]);
    score->position = teams[other_team].position;
    score->points = teams[other_team].points;
    score->wins = teams[other_team].season_wins;
    score->is_new = 1;
    _strdate(score->date);
    if (network.mode != 0) {
        send_packet(MSG_HIGH_SCORE, 0, TO_OTHERS, 0, score, 0x3c);
    }
    insert_high_score(score);
}
