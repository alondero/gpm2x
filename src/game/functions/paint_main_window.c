/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00401630.

extern int mouse_x;
extern int mouse_y;
extern short player_team;
extern int page_subject;
extern int memory_dc;
extern char mouse_readout_is_on;
int draw_number();
int fill_rectangle();
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

int paint_main_window(int window, int device)
{
    if (memory_dc != 0) {
        if (mouse_readout_is_on == 1) {
            fill_rectangle(0x208, 0xb9, 0x226, 0xd4, 0xb);
            draw_number(mouse_x, 0x20d, 0xbe, 0xa);
            draw_number(mouse_y, 0x20d, 0xcb, 0xa);
            draw_number(player_team, 0x20d, 0xdf, 0);
            draw_number(page_subject, 0x20d, 0xf3, 0);
        }
        WinGBitBlt(device, 0, 0, 0x27e, 0x1cb, memory_dc, 0, 0);
    }
    return 1;
}
