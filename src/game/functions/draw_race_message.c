/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00512650.

extern unsigned char session_type;
extern int page_draw;
extern char ui_mode;
int draw_race_page();
void restore_area();
void update_race_panel();
void draw_text();
void show_area();

void draw_race_message(int text)
{
    int y;

    y = 0x1b6;
    if (page_draw == (int)draw_race_page) {
        if (ui_mode == 0xb) {
            restore_area(0x23, y, 0x87, 0x10);
            if (session_type == 2) {
                update_race_panel(0x200, 0);
            }
            draw_text(text, 0x23, y, 0);
            show_area(0x23, y, 0x87, 0x12);
        }
    }
}
