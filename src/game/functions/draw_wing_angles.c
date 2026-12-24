/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00457ed0.

#include "text.h"
#include "chassis.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int memory_dc;
extern int draw_text();
extern int show_area();
extern int restore_area();
__declspec(dllimport) int __stdcall CreateBrushIndirect(int);
__declspec(dllimport) int __stdcall CreatePen(int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall LineTo(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveToEx(int, int, int, int);
__declspec(dllimport) int __stdcall Pie(int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
extern double cos();
extern double sin();
extern int sprintf();

void draw_wing_angles(int page_kind, int redraw)
{
    int m;
    int x_l;
    char text[40];
    int x;
    int old_brush_2;
    double the_cosine;
    double y_offset;
    int height_3;
    struct {
        int style;
        int colour;
        int hatch;
    } the_brush;
    int the_old_pen;
    int this_left;

    the_brush.style = 1;
    the_brush.colour = 0;
    the_brush.hatch = 0;
    old_brush_2 = SelectObject(memory_dc, CreateBrushIndirect((int)&the_brush));
    the_old_pen = SelectObject(memory_dc, CreatePen(0, 2, 0xffffff));
    if (page_kind == 1) {
        this_left = 0x1ec;
        height_3 = 0x5e;
        x = 0x232;
    }
    else {
        if (page_kind == 4) {
            this_left = 0xc5;
            height_3 = 0xf2;
            x = 0x179;
        }
        else {
            this_left = 0x1ee;
            height_3 = 0x58;
            x = 0x234;
        }
    }
    if (redraw != 0) {
        if (page_kind == 4) {
            restore_area(this_left - 2, 0xb2, 0x41, 0x41);
            restore_area(x - 2, 0xb2, 0x41, 0x41);
        }
        else {
            restore_area(this_left - 2, 0x1a, 0x89, height_3);
        }
    }
    the_cosine = (double)*(short *)(&chassis[page_choice_1][page_choice_2].front_wing) * 6.28318509 / 360.0;
    the_cosine = cos(the_cosine);
    the_cosine = the_cosine * 170.0;
    y_offset = (double)*(short *)(&chassis[page_choice_1][page_choice_2].front_wing) * 6.28318509 / 360.0;
    y_offset = -sin(y_offset);
    if ((y_offset = y_offset * 170.0) == 0.0) {
        y_offset = -1.0;
    }
    if (the_cosine <= 2.0) {
        the_cosine = -1.0;
    }
    if (chassis[page_choice_1][page_choice_2].front_wing != 0) {
        Pie(memory_dc, this_left - 0x3c, height_3 - 0x3c, this_left + 0x3c, height_3 + 0x3c, this_left + 0x3c, height_3, this_left + (int)the_cosine, height_3 + (int)y_offset);
    }
    else {
        MoveToEx(memory_dc, this_left, height_3, 0);
        LineTo(memory_dc, this_left + 0x3c, height_3);
    }
    the_cosine = (double)*(short *)(&chassis[page_choice_1][page_choice_2].rear_wing) * 6.28318509 / 360.0;
    the_cosine = cos(the_cosine);
    the_cosine = the_cosine * 170.0;
    y_offset = (double)*(short *)(&chassis[page_choice_1][page_choice_2].rear_wing) * 6.28318509 / 360.0;
    y_offset = -sin(y_offset);
    y_offset = y_offset * 170.0;
    if (the_cosine <= 2.0) {
        the_cosine = -1.0;
    }
    if (y_offset == 0.0) {
        y_offset = -1.0;
    }
    if (chassis[page_choice_1][page_choice_2].rear_wing != 0) {
        Pie(memory_dc, x - 0x3c, height_3 - 0x3c, x + 0x3c, height_3 + 0x3c, x + 0x3c, height_3, x + (int)the_cosine, height_3 + (int)y_offset);
    }
    else {
        MoveToEx(memory_dc, x, height_3, 0);
        LineTo(memory_dc, x + 0x3c, height_3);
    }
    y_offset = 91.0;
    if (page_kind == 1) {
        y_offset = 108.0;
    }
    else {
        sprintf((int)text, load_text(0x1a1a));
    }
    sprintf((int)text, load_text(0x1a1b), chassis[page_choice_1][page_choice_2].front_wing);
    if (page_kind == 4) {
        x_l = 0x96;
        m = 0x147;
        text_colour = 0xb;
        draw_text(load_text(0x26b4), x_l, 0xb7, 0);
        draw_text(load_text(0x26b5), m, 0xb7, 0);
    }
    else {
        text_colour = 0xb;
        draw_text((int)text, this_left, (int)y_offset, 0);
        sprintf((int)text, load_text(0x1a1c), chassis[page_choice_1][page_choice_2].rear_wing);
        text_colour = 0xb;
        draw_text((int)text, x, (int)y_offset, 0);
    }
    DeleteObject(SelectObject(memory_dc, old_brush_2));
    DeleteObject(SelectObject(memory_dc, the_old_pen));
    if (redraw != 0) {
        if (page_kind == 4) {
            show_area(this_left - 2, 0xb2, 0x41, 0x46);
            show_area(x - 2, 0xb2, 0x41, 0x46);
        }
        else {
            show_area(this_left - 2, 0x1a, 0x89, height_3);
        }
    }
}
