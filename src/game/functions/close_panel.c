/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00406e20.

extern int panel_y;
extern char text_colour;
extern char kept_team_bar_shown;
extern int panel_x;
extern char ui_mode;
extern char panel_flags;
extern char team_bar_shown;
int resume_page_timer(void);
int save_or_restore_screen(unsigned int flags);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void close_panel(int flags)
{
    if (ui_mode != '\n') {
    }
    else {
        if ((flags & 8) == 0) {
            if (((panel_flags & 8) == 8) == 0) {
                save_or_restore_screen(2);
            }
        }
        ui_mode = 11;
        text_colour = 10;
        resume_page_timer();
        panel_x = 0;
        panel_y = 0;
        (*(unsigned char *)((char *)&team_bar_shown)) = kept_team_bar_shown;
        if ((flags & 4) == 0) {
            refresh_area(0, 0, 0x280, 0x1cb);
        }
    }
}
