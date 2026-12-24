/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450770.

extern char ui_mode;
extern int panel_control;
extern int active_control;
int draw_panel_control(int control, unsigned char flags);
int draw_control(int control, unsigned int flags);
int stop_page_key_timers(void);

void release_control(void)
{
    switch ((int)ui_mode) {
    case 11:
        if (active_control != 9999) {
            draw_control(active_control, 0);
        }
        active_control = 9999;
        stop_page_key_timers();
        break;
    case 10:
        if (panel_control != 9999) {
            draw_panel_control(panel_control, 0);
        }
        panel_control = 9999;
        stop_page_key_timers();
        break;
    }
}
