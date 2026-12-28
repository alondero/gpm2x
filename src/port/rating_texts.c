/* Texts of their own for the ratings.
 *
 * prepare_game_data writes stars over the texts of these tables. Clang keeps one copy of texts that are equal in a file
 * ("xxxxx" of season.c, "Average" of names.c), so the last rating written there showed for the others too: every driver
 * had five stars. A compiler option against that moves the variables of the game, which must stay where they are.
 */

#include "rating_texts.h"

extern char *short_rating_bars[5], *rating_bars[10], *long_rating_bars[10];
extern char *ability_names[10], *morale_names[5], *supplier_bars[10];

void separate_rating_texts(void)
{
    static char texts[50][12]; /* the longest is "Outstanding" */
    static int done;
    struct {
        char **table;
        int count;
    } tables[6] = {{short_rating_bars, 5}, {rating_bars, 10}, {long_rating_bars, 10},
                   {ability_names, 10}, {morale_names, 5}, {supplier_bars, 10}};
    int t, i, k, used = 0;

    if (done) {
        return;
    }
    done = 1;
    for (t = 0; t < 6; t++) {
        for (i = 0; i < tables[t].count; i++, used++) {
            for (k = 0; k < 11 && tables[t].table[i][k] != 0; k++) {
                texts[used][k] = tables[t].table[i][k];
            }
            tables[t].table[i] = texts[used];
        }
    }
}
