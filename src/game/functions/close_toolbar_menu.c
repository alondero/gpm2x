/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ac00.

extern int toolbar_menu_control;
extern int panel_draw;
extern char ui_mode;
int close_panel(unsigned char flags);
int draw_toolbar_menu_panel(void);
int draw_toolbar_button(int control, unsigned char flags);

void close_toolbar_menu(void)
{
    if ((ui_mode == '\n') && (panel_draw == draw_toolbar_menu_panel)) {
        close_panel(0);
        draw_toolbar_button(toolbar_menu_control, 2);
    }
}
