/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448320.

extern char panel_text[];
extern int panel_control;
extern char time_control_minutes;
extern char unread_time_control_byte;
extern char time_limit_minutes;
extern int show_panel();
extern int close_panel();
extern int show_main_page();
extern int start_time_limit();
extern int shade_control();
extern int enable_control();
extern int atoi();

void time_control_panel_action(void)
{
    switch (panel_control) {
    case 0:
        close_panel(4);
        start_time_limit();
        show_main_page();
        return;
    case 1:
        if ((char)atoi((int)(panel_text + 0x96)) > 1) {
            time_control_minutes = atoi((int)(panel_text + 0x96));
        }
        else {
            time_control_minutes = 1;
        }
        unread_time_control_byte = 0;
        enable_control(3, 0);
        show_panel(0);
        return;
    case 2:
        unread_time_control_byte = 0;
        time_control_minutes = 0;
        shade_control(3, 0);
        show_panel(0);
        return;
    case 3:
        if ((char)atoi((int)(panel_text + 0x96)) > 1) {
            time_control_minutes = atoi((int)(panel_text + 0x96));
        }
        else {
            time_control_minutes = 1;
        }
        return;
    case 4:
        if ((char)atoi((int)(panel_text + 0x12c)) > 1) {
            time_limit_minutes = atoi((int)(panel_text + 0x12c));
        }
        else {
            time_limit_minutes = 1;
        }
        enable_control(6, 0);
        show_panel(0);
        return;
    case 5:
        time_limit_minutes = 0;
        shade_control(6, 0);
        show_panel(0);
        return;
    case 6:
        if ((char)atoi((int)(panel_text + 0x12c)) > 1) {
            time_limit_minutes = atoi((int)(panel_text + 0x12c));
        }
        else {
            time_limit_minutes = 1;
        }
        return;
    }
}
