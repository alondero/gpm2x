/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043e430.

extern short points_for_place[];
extern char panel_text[];
extern int scratch_buffer;
extern int panel_control;
extern int draw_panel_control();
extern int close_panel();
extern int refresh_panel();
extern int show_customise_game_panel();
extern int next_panel_text_field();
extern int atoi();
extern int sprintf();

void winning_points_panel_action(void)
{
    int entered;
    int *this_scratch_buffer;
    int k;
    int unread;
    int the_unread;
    int changed_place;

    unread = 0x32;
    the_unread = 0;
    this_scratch_buffer = (int *)scratch_buffer;
    switch (panel_control) {
    case -1:
        next_panel_text_field(2, 0x16);
        return;
    case 1:
        for (k = 0; k < 0x15; k++) {
            points_for_place[k] = *this_scratch_buffer;
            this_scratch_buffer++;
        }
    case 0:
        close_panel(4);
        show_customise_game_panel();
        return;
    default:
        changed_place = panel_control - 2;
        entered = atoi((int)(panel_text + panel_control * 0x32));
        entered = entered < 0x55 ? entered : 0x55;
        points_for_place[changed_place] = entered;
        sprintf((int)(panel_text + panel_control * 0x32), "%d", points_for_place[changed_place]);
        draw_panel_control(panel_control, 0);
        refresh_panel();
        return;
    }
}
