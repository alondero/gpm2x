/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00512ff0.

extern char text_buffer[];
extern unsigned char session_type;
extern unsigned char text_colour;
extern int app_instance;
void update_race_panel(int mask, int now);
void draw_text();
void redraw_text();
void show_area(int x, int y, int width, int height);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_race_hint(int object)
{
    int text;

    LoadStringA(app_instance, object + 0x44c, text_buffer, 0xff);
    text = (int)text_buffer;
    text_colour = 0xb;
    if (session_type == 2) {
        update_race_panel(0x200, 0);
        draw_text(text, 0x23, 0x1b6, 0);
    } else {
        redraw_text(text, 0x23, 0x1b6, 0x87, 0);
    }
    show_area(0x23, 0x1b6, 0x87, 0x10);
}
