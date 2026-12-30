/* Replaces src/game/functions/load_page_picture.c.
 *
 * Changed: clears retained HD HUD primitives inside the loaded picture area so stale
 * overlays from the previous page never linger over a newly loaded backdrop. A picture with see-through pixels, such as the
 * shelves of the car parts, hides them only where it has a pixel (hud_add_overlay). The symbols that are painted into the page of
 * the track and that of two cars get their icons (OPTION_MODERN_ICONS); the pixels of the page stay as they are.
 * With the option livery_editor, tells src/port/livery.c what it drew, so that a picture of a car is shown in the
 * colours the player chose.
 * With the option image_files, a PNG, JPEG, BMP, TGA or GIF in images\ or a mod replaces the PCX of the same name
 * (src/platform/image.c, docs/IMAGES.md). The PCX, when it is there, still gives the size and the palette.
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
#include "../../platform/image.h"
#include "../../platform/options.h"
#include "../../platform/paint.h"

extern unsigned int window_dc;
extern unsigned int framebuffer;
extern unsigned int main_window;
extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned char media_folder;
extern int picture_area[4];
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

/* Gives the screen the palette rgb (768 bytes R, G, B), the way the original PCX path does. */
static void set_picture_palette(const unsigned char *rgb, BYTE *the_color_table, PALETTEENTRY *this_system_palette)
{
    int palette_index_7;

    GetPaletteEntries(palette, 0, 0x100, this_system_palette);
    for (palette_index_7 = 0; palette_index_7 < 0x100; palette_index_7 = palette_index_7 + 1) {
        the_color_table[palette_index_7 * 4 + 2] = rgb[palette_index_7 * 3];
        the_color_table[palette_index_7 * 4 + 1] = rgb[palette_index_7 * 3 + 1];
        the_color_table[palette_index_7 * 4] = rgb[palette_index_7 * 3 + 2];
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

/* Loads a picture from a common-format image when one of the folders has it. 0 when it has none, or it cannot be read,
 * so that the caller goes on to the PCX. */
static int load_common_picture(LPCSTR name, int x, int y, int width, int height_2, unsigned int flags)
{
    char image_path[IMAGE_PATH_MAX];
    char filename_2[100];
    HFILE original_file;
    unsigned char header[128];
    unsigned char original_palette[768];
    int original_valid = 0, original_width = 0, original_height = 0;
    long original_size;
    struct image_pixels image;
    const unsigned char *palette_to_use;
    int updates_palette;
    BYTE the_color_table[1024];
    PALETTEENTRY this_system_palette[256];
    int the_row_width, height_a, x_start, x_end, y_start, clear_y, skip_zero, clip_area;
    int r, c, px, py;
    unsigned char pixel;
    unsigned char *overlay;

    if (image_find_page(name, image_path, sizeof(image_path)) != 1) {
        return 0;
    }
    original_file = _lopen(name, 0);
    if (original_file == -1) {
        strcpy(filename_2, &media_folder);
        strcat(filename_2, name);
        original_file = _lopen(filename_2, 0);
    }
    if (original_file != -1) {
        if (_lread(original_file, header, 0x80) == 0x80 && (unsigned char)header[0] == 0x0a) {
            original_width = (int)*(short *)(header + 0x42);
            original_height = (int)*(short *)(header + 10);
            original_size = _llseek(original_file, 0, 2);
            if (original_size >= 0x80 + 0x300 && original_width > 0 && original_width <= 4096
                && original_height > 0 && original_height <= 4096
                && _llseek(original_file, original_size - 0x300, 0) != HFILE_ERROR
                && _hread(original_file, original_palette, 0x300) == 0x300) {
                original_valid = 1;
            } else {
                original_width = 0;
                original_height = 0;
            }
        }
        _lclose(original_file);
    }
    if (height_2 == 0) {
        height_2 = 0x1cc;
    }
    if (width == 0) {
        width = 0x280;
    }
    updates_palette = ((flags & 0x10) == 0) || ((flags & 0x80) != 0);
    if (original_valid) {
        palette_to_use = original_palette;
    } else if (updates_palette) {
        palette_to_use = NULL;
    } else {
        palette_to_use = image_current_palette();
    }
    if (!image_load(image_path, original_valid ? original_width : 0, original_valid ? original_height : 0,
                    palette_to_use, &image)) {
        return 0;
    }
    the_row_width = image.width;
    height_a = image.height;
    if (height_2 < height_a) {
        height_a = height_2;
    }
    if (the_row_width <= 0 || height_a <= 0) {
        image_free(&image);
        return 0;
    }
    if ((flags & 1) != 0) {
        x_start = (width - the_row_width) / 2;
        x_end = x_start + the_row_width;
    } else if ((flags & 0x40) != 0) {
        x_start = 0x280 - the_row_width;
        x_end = 0x280;
    } else {
        x_start = 0;
        x_end = the_row_width;
    }
    x_start += x;
    x_end += x;
    y_start = y;
    if ((flags & 2) != 0) {
        y_start += ((height_2 - 1) - height_a) / 2;
    }
    clear_y = y_start;
    if (updates_palette) {
        set_picture_palette(original_valid ? original_palette : image.palette, the_color_table,
                            this_system_palette);
    }
    skip_zero = ((flags & 0x20) != 0) || ((flags & 0x200) != 0);
    clip_area = (flags & 0x200) != 0;
    overlay = NULL;
    if ((flags & 0x100) == 0) {
        if ((flags & 0x220) != 0) {
            overlay = (unsigned char *)calloc((size_t)height_a * (size_t)the_row_width, 1);
            if (overlay == NULL) {
                hud_clear_rect(hud_current_window_handle(), x_start, clear_y, the_row_width, height_a);
            } else {
                for (r = 0; r < height_a; r++) {
                    for (c = 0; c < the_row_width; c++) {
                        px = x_start + c;
                        if (clip_area && (px < picture_area[0] || px > picture_area[0] + picture_area[2]
                                          || r < picture_area[1] || r > picture_area[1] + picture_area[3])) {
                            continue;
                        }
                        if (image.pixels[r * image.width + c] != 0) {
                            overlay[r * the_row_width + c] = image.pixels[r * image.width + c];
                        }
                    }
                }
                hud_add_overlay(hud_current_window_handle(), x_start, clear_y, the_row_width, height_a, overlay,
                                the_row_width);
                free(overlay);
            }
        } else {
            hud_clear_rect(hud_current_window_handle(), x_start, clear_y, the_row_width, height_a);
        }
    }
    if ((flags & 0x100) == 0) {
        for (r = 0; r < height_a; r++) {
            py = y_start + r;
            if (py < 0 || py >= 0x1e0) {
                continue;
            }
            for (c = 0; c < the_row_width; c++) {
                px = x_start + c;
                if (px < 0 || px >= 0x280) {
                    continue;
                }
                if (clip_area && (px < picture_area[0] || px > picture_area[0] + picture_area[2]
                                  || r < picture_area[1] || r > picture_area[1] + picture_area[3])) {
                    continue;
                }
                pixel = image.pixels[r * image.width + c];
                if (skip_zero && pixel == 0) {
                    continue;
                }
                ((unsigned char *)framebuffer)[py * 0x280 + px] = pixel;
            }
        }
        hud_add_page_icons(hud_current_window_handle(), (const unsigned char *)framebuffer, x_start, y_start,
                           the_row_width, height_a + 1);
        livery_page_pixels(name, image.pixels, x_start, y_start, the_row_width, height_a, flags);
    }
    if ((flags & 0x80) != 0) {
        fade_in_colours(the_color_table);
    } else if ((flags & 4) == 0) {
        show_area(x, y, the_row_width, height_a);
    }
    image_free(&image);
    return 1;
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
    if (option(OPTION_IMAGE_FILES) && load_common_picture(name, x, y, width, height_2, flags)) {
        return 1;
    }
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
