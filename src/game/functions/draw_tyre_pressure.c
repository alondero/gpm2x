/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00457b20.

#include "text.h"
#include "chassis.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern int draw_text();
extern int draw_bevel();
extern int shade_area();
extern int show_area();
extern int tyre_pressure_step();
extern int tyre_pressure_string();
extern int restore_area();
__declspec(dllimport) int __stdcall CreatePen(int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall LineTo(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveToEx(int, int, int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
extern double cos();
extern double sin();

void draw_tyre_pressure(int page_kind, int redraw)
{
    int m;
    int k;
    int y_j;
    double angle_2;
    int x;
    int pressure_text;
    double cosine_9;
    int the_old_object;
    int tyre_pressure_p;

    the_old_object = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (page_kind == 4) {
        x = 0x1ed;
        y_j = 0x12d;
    }
    else {
        x = 0x102;
        y_j = 0x48;
    }
    tyre_pressure_p = chassis[page_choice_1][page_choice_2].tyre_pressure;
    if (redraw != 0) {
        restore_area(x - 0x2e, y_j - 0x2e, 0x5c, 0x5c);
    }
    if (page_kind == 4) {
        k = 0x137;
        m = 0x147;
        shade_area(k, m, 0x55, 0x14, 0x700);
        draw_bevel(k, m, k + 0x54, m + 0x13, 0xb, 0xa, 0);
        *(short *)&pressure_text = tyre_pressure_string(tyre_pressure_step(tyre_pressure_p));
        text_colour = 0xb;
        draw_text(load_text(pressure_text & 0xffff), k + 4, m + 2, 0);
        if (redraw != 0) {
            show_area(k, m, 0x55, 0x14);
        }
    }
    cosine_9 = (double)tyre_pressure_p * 6.28318509 / 360.0;
    cosine_9 = cos(cosine_9);
    cosine_9 = cosine_9 * 37.0;
    angle_2 = (double)tyre_pressure_p * 6.28318509 / 360.0;
    angle_2 = -sin(angle_2);
    angle_2 = angle_2 * 37.0;
    MoveToEx(memory_dc, x, y_j, 0);
    LineTo(memory_dc, x + (int)cosine_9, y_j + (int)angle_2);
    DeleteObject(SelectObject(memory_dc, the_old_object));
    if (redraw != 0) {
        show_area(x - 0x2e, y_j - 0x2e, 0x5e, 0x5e);
    }
}
