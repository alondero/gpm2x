/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Test sessions: the four teams on the track at virtual address 0x0066d3e0, 0x0a bytes each.
 *
 * The first is the player's. FUN_0051fad0 picks the others and show_post_test_report_page (0x0051fc00)
 * makes up their times. FUN_00518fc0 and draw_post_test_report_page use the row numbered player_team
 * for the player's programme, not row 0, so for most teams the original writes past the table.
 */
#ifndef TESTING_H
#define TESTING_H

struct test_result {
    unsigned char team;                 /* +0x00 */
    unsigned char programme;            /* +0x01 one bit for each thing worked on (strings 0x234b to 0x2350) */
    unsigned char driver;               /* +0x02 */
    unsigned short minutes;             /* +0x04 9999 until there is a time */
    unsigned short seconds;             /* +0x06 */
    unsigned short fraction;            /* +0x08 thousandths */
};

extern struct test_result test_results[4];

#endif
