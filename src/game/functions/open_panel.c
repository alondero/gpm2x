/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405b30.

extern unsigned int panel_draw;
extern unsigned int panel_handler;
extern unsigned int panel_y;
extern unsigned int control_pictures;
extern unsigned int panel_x;
extern unsigned char ui_mode;
extern unsigned int panel_height;
extern unsigned int panel_width;
extern unsigned int panel_large_pictures;
extern unsigned char panel_title;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
extern unsigned int panel_control;
extern unsigned int panel_event;
extern unsigned char team_bar_shown;
extern unsigned int current_window;
extern unsigned int kept_team_bar_shown;
int resume_page_timer(void);
int save_or_restore_screen(unsigned int flags);
int upper_case(unsigned char *text);
int hide_control_label(void);
int activate_window(int window);
int strcpy();

void open_panel(char *title, unsigned int width, unsigned int height, int place, unsigned int draw, unsigned int handler)
{
    if (current_window != 0) {
        activate_window(0);
    }
    hide_control_label();
    kept_team_bar_shown = (unsigned int)(unsigned char)team_bar_shown;
    panel_control_count = 0;
    panel_flags = 0;
    panel_event = 0;
    panel_control = 9999;
    panel_draw = draw;
    panel_handler = handler;
    strcpy(&panel_title, title);
    upper_case(&panel_title);
    panel_width = width & 0xffe0;
    panel_height = height & 0xffe0;
    if ((place & 2) != 0) {
        panel_x = 0x28;
    }
    else {
        if ((place & 4) != 0) {
            panel_x = 600 - panel_width;
        }
        else {
            panel_x = 0x280 - panel_width >> 1;
        }
    }
    panel_y = 0x32;
    if ((place & 1) != 0) {
        panel_x = 0x10;
        panel_y = 0x20;
        panel_width = 0x260;
        panel_height = 0x1a0;
    }
    panel_large_pictures = control_pictures;
    resume_page_timer();
    ui_mode = 10;
    if ((place & 8) != 0) {
        panel_flags = panel_flags | 8;
    }
    else {
        save_or_restore_screen(1);
    }
}
