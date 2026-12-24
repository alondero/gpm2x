/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00524740.

extern int editor_left_position;
extern int editor_right_position;
extern int page_right_click;
extern int main_window;
extern int window_handle;
void close_windows();
int no_key_action();
int track_edit_page_action();
int draw_track_edit_page();
void open_page(int, int, int);
void disable_control(int);
void add_press_hotspot(int, int, int, int, int);
int mark_editor_right_point();
void show_page(int);
void store_window(int, int);
int track_edit_page_key();
int draw_editor_labels();
void open_window(int, int, char *, int, int, int, int);
void add_text_field(int, int, int, int, int, int, int, int);
void add_control(int, char *, int, int, int, int, int, int, int);
void add_hotspot(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

void show_track_edit_page()
{
    editor_left_position = 0;
    editor_right_position = 2;
    close_windows();
    open_page((int)draw_track_edit_page, (int)track_edit_page_action, (int)no_key_action);
    disable_control(0);
    add_press_hotspot(1, 0, 0, 0x280, 0x190);
    page_right_click = (int)mark_editor_right_point;
    show_page(0);
    store_window(0, main_window);
    open_window(0xa, 0, "Track Edit", 4, (int)draw_editor_labels, (int)track_edit_page_key, (int)no_key_action);
    add_text_field(0x32, 0x14, 0x73, 0x2a, 0, 7, "", 0);
    add_text_field(0x32, 0x2d, 0x73, 0x43, 0, 7, "", 0);
    add_control(7, "Set Left", 0x78, 0xf, 2, 0x6e, 5, 0, 0);
    add_control(8, "Set Right", 0x78, 0x2d, 2, 0x6e, 5, 0, 0);
    add_control(9, "Set As Range", 0x14, 0x49, 3, 0x400d, 0, 0, 0);
    add_control(1, "Exit", 0x64, 0xd2, 2, 0x6e, 1, 0, 0);
    add_control(2, "Next Segment", 0xa, 0xd2, 2, 0x6e, 1, 0, 0);
    add_control(3, "Basic init", 0xa, 0xfa, 2, 0x6e, 1, 0, 0);
    add_control(4, "Save Track", 0x64, 0xfa, 2, 0, 0, 0, 0);
    add_hotspot(5, 0x14, 0x73, 0xa, 0xa);
    add_hotspot(6, 0x14, 0x82, 0xa, 0xa);
    add_hotspot(0x19, 0x28, 0x73, 0xa, 0xa);
    add_hotspot(0x1a, 0x28, 0x82, 0xa, 0xa);
    add_hotspot(0xa, 0x64, 0x73, 0x1e, 0x1e);
    add_hotspot(0xb, 0x64, 0x82, 0x1e, 0x1e);
    add_control(0xf, "Dir: L->R", 0x82, 0x6e, 2, 0, 0, 0, 0);
    add_control(0x10, "Dir: R->L", 0x82, 0x8c, 2, 0, 0, 0, 0);
    add_control(0x11, "Vis: L->R", 0xd2, 0x6e, 2, 0, 0, 0, 0);
    add_control(0x12, "Vis: R->L", 0xd2, 0x8c, 2, 0, 0, 0, 0);
    add_control(0x1e, "Init Pits", 0xa, 0x122, 2, 0x6e, 1, 0, 0);
    add_control(0xc, "Dup Dir", 0x64, 0x122, 2, 0, 0, 0, 0);
    add_control(0xe, "R 2 End", 0x64, 0x154, 2, 0, 0, 0, 0);
    show_page(0);
    store_window(1, window_handle);
    SetWindowPos(window_handle, -1, 0, 0, 0, 0, 0xb);
}
