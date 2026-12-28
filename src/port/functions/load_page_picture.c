/* Replaces src/game/functions/load_page_picture.c.
 *
 * Changed: clears retained HD HUD primitives inside the loaded picture area so stale
 * overlays from the previous page never linger over a newly loaded backdrop. A picture with see-through pixels, such as the
 * shelves of the car parts, hides them only where it has a pixel (hud_add_overlay). The symbols that are painted into the page of
 * the track and that of two cars get their icons (OPTION_MODERN_ICONS); the pixels of the page stay as they are.
 * With the option livery_editor, tells src/port/livery.c what it drew, so that a picture of a car is shown in the
 * colours the player chose.
 */
#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#define free free_hidden
#define malloc malloc_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef WinGSetDIBColorTable
#undef free
#undef malloc
#undef strcat
#undef strcpy
#include "../hud_bridge.h"
#include "../livery.h"
#include "../../platform/paint.h"

extern unsigned int window_dc;
extern unsigned int framebuffer;
extern unsigned int main_window;
extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned char media_folder;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
unsigned int unpack_pcx(unsigned char *screen, unsigned char *data, int screen_width, int width, int height, unsigned int flags);
int fade_in_colours(int colours);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);
int free();
int malloc();
void *calloc();
int strcat();
int strcpy();

/* unpack_pcx leaves see-through pixels alone, so on an empty screen it shows where the picture has any. */
static void hud_overlay_loaded(unsigned char *encoded, int x_start, int y, int x_end, int height, unsigned int flags)
{
    unsigned char *drawn;

    if (!hud_any_modern_option() || height <= 0 || x_end <= x_start) {
        return;
    }
    drawn = (unsigned char *)calloc(height + 4, 0x280); /* rows to spare for places and runs beyond the edges */
    if (drawn == NULL) {
        hud_clear_rect(hud_current_window_handle(), x_start, y, x_end - x_start, height);
        return;
    }
    unpack_pcx(drawn + 0x500, encoded, x_start, x_end, height, flags);
    hud_add_overlay(hud_current_window_handle(), x_start, y, x_end - x_start, height, drawn + 0x500 + x_start, 0x280);
    free(drawn);
}

unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height_2, unsigned int flags)
{
    int x_end;
    void *encoded_allocation_2;
    size_t the_file_size;
    int palette_index_7;
    HFILE file;
    unsigned char *screen_m;
    int the_row_width;
    BYTE the_color_table[1024];
    PALETTEENTRY this_system_palette[256];
    int height_a;
    unsigned char header[128];
    int x_start;
    char filename_2[100];
    BYTE *encoded_cursor_7;
    UINT counter_or_read;

    screen_m = framebuffer;
    file = _lopen(name, 0);
    if (file == -1) {
        strcpy(filename_2, &media_folder);
        strcat(filename_2, name);
        file = _lopen(filename_2, 0);
        if (file == -1) {
            if ((flags & 0x20) == 0) {
                for (counter_or_read = 0; (int)counter_or_read < 0x47b80; counter_or_read = counter_or_read + 1) {
                    *screen_m = 0x11;
                    screen_m = screen_m + 1;
                }
                paint_clear((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
            }
            return 0;
        }
    }
    counter_or_read = _lread(file, header, 0x80);
    if (((char)header[0] != 0xa0) && ((char)header[1] != 5)) {
        _lclose(file);
        if ((flags & 8) != 0) {
            if (show_message(main_window, "I don`t think this is a real PCX file. Do you still wish to try and load it?",
                "PCX loader", 0x31) == 2) {
                return 0;
            }
            goto valid_header;
        }
        return 0;
    }
valid_header:
    if (height_2 == 0) {
        height_2 = 0x1cc;
    }
    if (width == 0) {
        width = 0x280;
    }
    height_a = (int)*(short *)(header + 10);
    if (height_2 < height_a) {
        height_a = height_2;
    }
    the_file_size = _llseek(file, 0, 2);
    if ((flags & 2) != 0) {
        screen_m = screen_m + (((height_2 - 1) - height_a) / 2) * 0x280;
    }
    screen_m = screen_m + y * 0x280;
    the_row_width = (int)*(short *)(header + 0x42);
    if ((flags & 1) != 0) {
        x_start = (width - the_row_width) / 2;
        x_end = x_start + the_row_width;
    }
    else {
        if ((flags & 0x40) != 0) {
            x_start = 0x280 - the_row_width;
            x_end = 0x280;
        }
        else {
            x_start = 0;
            x_end = the_row_width;
        }
    }
    x_start = x_start + x;
    x_end = x_end + x;
    encoded_cursor_7 = malloc(the_file_size);
    encoded_allocation_2 = encoded_cursor_7;
    if (encoded_cursor_7 == (void *)0x0) {
        _lclose(file);
        return 0;
    }
    _llseek(file, 0x80, 0);
    _hread(file, encoded_cursor_7, the_file_size - 0x80);
    _lclose(file);
    if (((flags & 0x10) == 0) || ((flags & 0x80) != 0)) {
        encoded_cursor_7 += the_file_size - 0x80;
        encoded_cursor_7 -= 0x300;
        GetPaletteEntries(palette, 0, 0x100, this_system_palette);
        for (palette_index_7 = 0; palette_index_7 < 0x100; palette_index_7 = palette_index_7 + 1) {
            the_color_table[palette_index_7 * 4 + 2] = *encoded_cursor_7;
            encoded_cursor_7 = encoded_cursor_7 + 1;
            the_color_table[palette_index_7 * 4 + 1] = *encoded_cursor_7;
            encoded_cursor_7 = encoded_cursor_7 + 1;
            the_color_table[palette_index_7 * 4] = *encoded_cursor_7;
            encoded_cursor_7 = encoded_cursor_7 + 1;
            the_color_table[palette_index_7 * 4 + 3] = 0;
        }
        for (palette_index_7 = 0; palette_index_7 < 10; palette_index_7 = palette_index_7 + 1) {
            the_color_table[palette_index_7 * 4 + 2] = this_system_palette[palette_index_7].peRed;
            the_color_table[palette_index_7 * 4 + 1] = this_system_palette[palette_index_7].peGreen;
            the_color_table[palette_index_7 * 4] = this_system_palette[palette_index_7].peBlue;
            the_color_table[palette_index_7 * 4 + 3] = 0;
        }
        for (palette_index_7 = 0xf5; palette_index_7 < 0x100; palette_index_7 = palette_index_7 + 1) {
            the_color_table[palette_index_7 * 4 + 2] = this_system_palette[palette_index_7].peRed;
            the_color_table[palette_index_7 * 4 + 1] = this_system_palette[palette_index_7].peGreen;
            the_color_table[palette_index_7 * 4] = this_system_palette[palette_index_7].peBlue;
            the_color_table[palette_index_7 * 4 + 3] = 0;
        }
        palette = (HPALETTE)set_system_colours(the_color_table, 0x100);
        use_palette(window_dc, palette, 0);
        WinGSetDIBColorTable(memory_dc, 0, 0x100, the_color_table);
    }
    encoded_cursor_7 = encoded_allocation_2;
    if (((flags & 0x100) == 0) || 0) {
        if ((flags & 0x100) == 0) {
            int clear_y = y;
            if ((flags & 2) != 0) {
                clear_y += ((height_2 - 1) - height_a) / 2;
            }
            if ((flags & 0x220) != 0) {
                hud_overlay_loaded(encoded_cursor_7, x_start, clear_y, x_end, height_a, flags);
            }
            else {
                hud_clear_rect(hud_current_window_handle(), x_start, clear_y, x_end - x_start, height_a);
            }
        }
        unpack_pcx(screen_m, encoded_cursor_7, x_start, x_end, height_a, flags);
        if ((flags & 0x100) == 0) {
            hud_add_page_icons(hud_current_window_handle(), (const unsigned char *)framebuffer, x_start,
                (screen_m - (unsigned char *)framebuffer) / 0x280, x_end - x_start, height_a + 1);
        }
        livery_page_drawn(name, encoded_cursor_7, (int)(the_file_size - 0x80), x_start,
            y + ((flags & 2) != 0 ? ((height_2 - 1) - height_a) / 2 : 0), x_end - x_start, height_a, flags);
    }
    free(encoded_allocation_2);
    if ((flags & 0x80) != 0) {
        fade_in_colours(the_color_table);
    }
    else {
        if ((flags & 4) == 0) {
            show_area(x, y, the_row_width, height_a);
        }
    }
    return 1;
}
