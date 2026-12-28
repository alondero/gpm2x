/* Replaces src/game/functions/start_game.c.
 *
 * Changed: the game no longer asks for a screen with 256 colours. It draws into bitmaps with a colour table of their
 * own, which Windows shows on any screen. The window is as large as the picture of 640 by 460 needs with the borders
 * of today, and can be minimised. src/platform/view.c then shows that picture in any size.
 * Each rating gets a text of its own before the game writes its stars; see src/port/rating_texts.c.
 * With the option livery_editor, the paint layer watches the framebuffer of the main window (src/port/livery.c).
 */

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#define srand srand_hidden
#define strcpy strcpy_hidden
#define time time_hidden
#include <windows.h>
#include <time.h>
#include "../../platform/view.h"
#include "../rating_texts.h"
#include "../../platform/options.h"
#include "../../platform/paint.h"
#undef WinGGetDIBPointer
#undef srand
#undef strcpy
#undef time

extern unsigned int main_framebuffer;
extern unsigned char race_page_open;
extern unsigned int class_instance;
extern unsigned int window_dc;
extern unsigned int save_to_load;
extern unsigned int framebuffer;
extern unsigned int main_memory_dc;
extern unsigned char screen_bitmap;
extern unsigned int main_window;
extern unsigned int memory_dc;
extern unsigned char game_is_starting;
extern unsigned int old_bitmap;
extern unsigned int command_line_save;
extern char app_title[];
int set_dib_colours(void);
int use_game_palette(void);
int load_common_pictures(void);
int find_game_folder(void);
unsigned int allocate_buffers(void);
int find_media_folder(void);
int load_shading_maps(void);
int clear_screen();
int set_default_options(void);
int prepare_game_data(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int clear_system_palette(void);
HDC create_memory_dc(void);
int return_to_game_folder(void);
int register_window_class(void);
int store_window(int window, unsigned int handle);
int restore_window(int window);
int set_up_main_window_entry(void);
char start_link(unsigned int instance, unsigned int handle, unsigned int title);
int __stdcall WinGGetDIBPointer(int, int);
int srand();
int strcpy();
int time();

unsigned int start_game(HINSTANCE instance, int previous_instance, int show_command, char *text)
{
    int dib_copy_5;
    int the_half_height;
    int this_dib_address;
    int this_half_width;
    WNDCLASSA window_class_8;
    HGDIOBJ this_object;
    RECT frame;

    game_is_starting = 1;
    command_line_save = 0;
    if (*text != 0) {
        save_to_load = 1;
        strcpy((char *)((int *)&command_line_save + 2), text);
    }
    else {
        save_to_load = 0;
    }
    class_instance = instance;
    if (previous_instance == 0) {
        window_class_8.hCursor = LoadCursorA((HINSTANCE)0x0, (LPCSTR)0x7f00);
        window_class_8.hIcon = LoadIconA(instance, "APPICON");
        window_class_8.lpszMenuName = (LPCSTR)0x0;
        window_class_8.lpszClassName = app_title;
        window_class_8.hbrBackground = (HBRUSH)0x6;
        window_class_8.hInstance = instance;
        window_class_8.style = 0x1003;
        window_class_8.lpfnWndProc = view_main_proc;
        window_class_8.cbWndExtra = 0;
        window_class_8.cbClsExtra = 0;
        if ((unsigned int)RegisterClassA(&window_class_8) == 0) {
            return 0;
        }
    }
    this_half_width = GetSystemMetrics(0) / 2;
    the_half_height = GetSystemMetrics(1) / 2;
    if (allocate_buffers() == 0) {
        return 0;
    }
    SetRect(&frame, 0, 0, 0x280, 0x1cc);
    AdjustWindowRect(&frame, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
    main_window = CreateWindowExA(0, app_title, app_title, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, CW_USEDEFAULT,
        CW_USEDEFAULT, frame.right - frame.left, frame.bottom - frame.top, (HWND)0x0, (HMENU)0x0, instance, (LPVOID)0x0);
    view_open((HWND)main_window, 0, 0x280, 0x1cc);
    window_dc = GetDC(main_window);
    ShowWindow(main_window, show_command);
    memory_dc = create_memory_dc();
    main_memory_dc = memory_dc;
    this_object = SelectObject(memory_dc, old_bitmap);
    SelectObject(memory_dc, this_object);
    framebuffer = WinGGetDIBPointer(this_object, &screen_bitmap);
    main_framebuffer = framebuffer;
    if (option(OPTION_LIVERY_EDITOR)) {
        paint_open((unsigned char *)main_framebuffer);
    }
    dib_copy_5 = main_framebuffer;
    this_dib_address = (int)&main_framebuffer;
    clear_screen(10);
    clear_system_palette();
    use_game_palette();
    set_dib_colours();
    clear_screen(10);
    if (find_media_folder() == 0) {
        return 0;
    }
    store_window(0, main_window);
    find_game_folder();
    return_to_game_folder();
    load_common_pictures();
    set_default_options();
    race_page_open = 1;
    srand(time((time_t *)0x0));
    register_window_class();
    store_window(0, main_window);
    restore_window(0);
    set_up_main_window_entry();
    show_area(0, 0, 0x280, 0x1cc);
    separate_rating_texts();
    prepare_game_data();
    load_shading_maps();
    game_is_starting = 0;
    start_link(instance, main_window, app_title);
    SetFocus(main_window);
    return 1;
}
