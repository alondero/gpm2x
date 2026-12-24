/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The technical rules and the calendar of the season: one record at virtual address 0x0069ced0.
 *
 * The save file writes all 0x60 bytes. reset_game_data fills it from a table of its own, plan_rule_changes
 * writes the next_ members and apply_new_rules takes them over. draw_rules_page shows them.
 */
#ifndef RULES_H
#define RULES_H

struct rules {
    short engine_capacity;              /* +0x00 tenths of a litre */
    short last_engine_capacity;         /* +0x02 before the last change */
    char newest_legal_part[19];         /* +0x04 for each component */
    char next_legal_part[19];           /* +0x17 */
    short minimum_weight;               /* +0x2a kg */
    unsigned short banned_driver_aids;  /* +0x2c one bit for each aid */
    unsigned short next_banned_driver_aids; /* +0x2e */
    short next_engine_capacity;         /* +0x30 */
    short next_minimum_weight;          /* +0x32 */
    int unread_34;                      /* +0x34 reset_game_data sets 10000 */
    int changed_rules;                  /* +0x38 one bit for each rule that changed (apply_new_rules) */
    unsigned char races_in_season;      /* +0x3c the last race is this minus one */
    short season_tracks[17];            /* +0x3e index in tracks for each race */
};

extern struct rules rules;

#endif
