/* The platform layer without the game: the packet check, drawing through WinG, options, window sizes, the mixer, and how
 * many steps the race makes.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "../src/port/race_pace.h"
#include "audio.h"
#include "folder.h"
#include "hud.h"
#include "icons.h"
#include "image.h"
#include "mods.h"
#include "network.h"
#include "messages.h"
#include "own_window.h"
#include "dialogs.h"
#include "options_page.h"
#include "options.h"
#include "paint.h"
#include "view.h"
#include "png_writer.h"

int __fastcall block_checksum(int count, int start, const unsigned char *data);
HDC WINAPI WinGCreateDC(void);
BOOL WINAPI WinGRecommendDIBFormat(BITMAPINFO *info);
HBITMAP WINAPI WinGCreateBitmap(HDC dc, const BITMAPINFO *info, void **bits);
void *WINAPI WinGGetDIBPointer(HBITMAP bitmap, BITMAPINFO *info);
UINT WINAPI WinGSetDIBColorTable(HDC dc, UINT start, UINT count, const RGBQUAD *colours);

/* The one of src/platform/runtime.c, linked into this program; <stdlib.h> declares that of the runtime DLL. */
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4273)
#endif
void __cdecl qsort(void *start, size_t count, size_t width, int(__cdecl *compare)(const void *, const void *));
#ifdef _MSC_VER
#pragma warning(pop)
#endif
int WINAPI screen_GetDeviceCaps(HDC dc, int question);
UINT WINAPI screen_GetSystemPaletteEntries(HDC dc, UINT start, UINT count, PALETTEENTRY *entries);

static int failures;

static void check(int passed, const char *what)
{
    printf("%s: %s\n", passed ? "ok" : "FAILED", what);
    failures += !passed;
}

static int __cdecl by_remainder(const void *a, const void *b)
{
    return *(const int *)a % 3 - *(const int *)b % 3;
}

static void check_sort(void)
{
    /* What the qsort in LIBC.LIB of Visual C++ 2.0 makes of the numbers 0 to 19. */
    static const int expected[20] = {15, 0, 18, 3, 12, 6, 9, 7, 1, 4, 10, 16, 13, 19, 11, 14, 17, 2, 8, 5};
    int numbers[20], i;

    for (i = 0; i < 20; i++) {
        numbers[i] = i;
    }
    qsort(numbers, 20, sizeof(numbers[0]), by_remainder);
    check(memcmp(numbers, expected, sizeof(expected)) == 0, "equal entries are sorted into the order of 1994");
}

static void check_colours(void)
{
    PALETTEENTRY colours[256];

    check(screen_GetDeviceCaps(NULL, NUMCOLORS) == 20, "20 colours belong to Windows");
    check(screen_GetSystemPaletteEntries(NULL, 0, 256, colours) == 256 && colours[0].peRed == 0
              && colours[249].peRed == 0xFF && colours[249].peGreen == 0 && colours[255].peBlue == 0xFF,
          "they are black, red and white where the game expects them");
}

/* What view.c needs from the game. */
int __stdcall main_window_message(int window, int message, int wparam, int lparam)
{
    return (int)DefWindowProcA((HWND)window, message, wparam, lparam);
}

int __stdcall child_window_message(int window, int message, int wparam, int lparam)
{
    return main_window_message(window, message, wparam, lparam);
}

int shortcut_pressed(unsigned int message, int key, int is_repeated)
{
    return 0;
}

static void check_options(void)
{
    char name[MAX_PATH], text[20];

    check(option(OPTION_SMOOTH_RACE) == 0 && option(OPTION_SCALE) == 100 && option(OPTION_AUTOSAVE) == 0
              && option(OPTION_MODERN_HUD) == 0 && option(OPTION_MODERN_FONTS) == 0 && option(OPTION_VECTOR_UI) == 0
              && option(OPTION_MODERN_ICONS) == 0,
          "before the options are read, everything is as in the original");
    GetTempPathA(sizeof(name) - 20, name);
    strcat(name, "gpm2x_test.ini");
    DeleteFileA(name);
    SetEnvironmentVariableA("GPM2X_INI", name);
    load_options();
    check(strcmp(settings_file(), name) == 0, "GPM2X_INI names the file");
    check(option(OPTION_SMOOTH_RACE) == 1 && option(OPTION_AUTOSAVE) == 3
              && option(OPTION_MODERN_HUD) == 1 && option(OPTION_MODERN_FONTS) == 1 && option(OPTION_VECTOR_UI) == 1
              && option(OPTION_IMAGE_FILES) == 1,
          "without the file, the options have their defaults");
    WritePrivateProfileStringA("display", "scale", "99999", name);
    WritePrivateProfileStringA("sound", "music", "loud", name);
    WritePrivateProfileStringA("game", "shortcuts", "0", name);
    load_options();
    check(option(OPTION_SCALE) == 800, "a number that is too high becomes the highest");
    check(option(OPTION_MUSIC_VOLUME) == 100, "a word instead of a number changes nothing");
    check(option(OPTION_SHORTCUTS) == 0, "an option can be turned off");
    set_option(OPTION_MUSIC_VOLUME, 40);
    GetPrivateProfileStringA("sound", "music", "", text, sizeof(text), name);
    check(option(OPTION_MUSIC_VOLUME) == 40 && strcmp(text, "40") == 0, "a change counts at once and is written down");
    set_option(OPTION_MIXER, 0);
    GetPrivateProfileStringA("sound", "mixer", "", text, sizeof(text), name);
    check(option(OPTION_MIXER) == 1 && strcmp(text, "0") == 0 && chosen_option(OPTION_MIXER) == 0,
          "a change that needs a new start is only written down");
    set_option(OPTION_ORIGINAL, 1);
    check(option(OPTION_ORIGINAL) == 0 && option(OPTION_SCALE) == 800 && option(OPTION_NETWORK) == 1,
          "so is original=1, and the running game keeps its options");
    set_option(OPTION_MUSIC_VOLUME, 60);
    check(option(OPTION_MIXER) == 1 && option(OPTION_MUSIC_VOLUME) == 60, "another change does not bring it in");
    load_options();
    check(option(OPTION_SCALE) == 100 && option(OPTION_MIXER) == 0 && option(OPTION_NETWORK) == 0
              && option(OPTION_MODERN_HUD) == 0 && option(OPTION_MODERN_FONTS) == 0 && option(OPTION_VECTOR_UI) == 0
              && option(OPTION_IMAGE_FILES) == 0 && option(OPTION_ORIGINAL) == 1, "original=1 turns everything off");
    DeleteFileA(name);
    load_options();
}

static int is_area(const RECT *area, int left, int top, int right, int bottom)
{
    return area->left == left && area->top == top && area->right == right && area->bottom == bottom;
}

static void check_view(void)
{
    RECT client = {0, 0, 1920, 1080}, shown, moving, fixed = {100, 100, 740, 560};
    int i, missed = 0;

    view_fit(640, 460, &client, &shown);
    check(is_area(&shown, 208, 0, 1711, 1080), "a wide screen gets bars at the sides");
    SetRect(&client, 0, 0, 640, 1000);
    view_fit(640, 460, &client, &shown);
    check(is_area(&shown, 0, 270, 640, 730), "a high one gets them above and below");

    check(view_to_game(208, 208, 1503, 640) == 0 && view_to_game(1710, 208, 1503, 640) == 639, "the edges of the picture");
    check(view_to_game(0, 208, 1503, 640) == 0 && view_to_game(1900, 208, 1503, 640) == 639, "a place beside it is its edge");
    for (i = 0; i < 640; i++) {
        missed += view_to_game(208 + (i * 1503 + 751) / 640, 208, 1503, 640) != i;
    }
    check(missed == 0, "the middle of each enlarged pixel belongs to that pixel");

    SetRect(&moving, 0, 0, 1296, 700);
    view_keep_shape(&moving, WMSZ_RIGHT, 16, 40, 640, 460);
    check(is_area(&moving, 0, 0, 1296, 960), "the height follows the width");
    SetRect(&moving, 0, 0, 700, 960);
    view_keep_shape(&moving, WMSZ_BOTTOM, 16, 40, 640, 460);
    check(is_area(&moving, 0, 0, 1296, 960), "the width follows the height");
    SetRect(&moving, 0, 0, 1296, 1000);
    view_keep_shape(&moving, WMSZ_TOPLEFT, 16, 40, 640, 460);
    check(is_area(&moving, 0, 40, 1296, 1000), "the opposite corner stays where it is");

    SetRect(&moving, 750, 110, 950, 310);
    view_snap(&moving, &fixed, 14);
    check(is_area(&moving, 740, 100, 940, 300), "a window is pulled to the right edge and the top of another one");
    SetRect(&moving, 760, 200, 960, 400);
    view_snap(&moving, &fixed, 14);
    check(is_area(&moving, 760, 200, 960, 400), "but not from far away");
    SetRect(&moving, 745, 700, 945, 900);
    view_snap(&moving, &fixed, 14);
    check(is_area(&moving, 745, 700, 945, 900), "nor when it is somewhere else in the other direction");
}

/* The picture of the original's OK button is not here, so the icons are looked for by a hash that a test can make: that of
 * the pixels is all icon_find knows. Unknown pictures must stay pictures.
 */
static int count_colour(const DWORD *pixels, DWORD colour)
{
    int i, count = 0;

    for (i = 0; i < 320 * 230; i++) {
        count += pixels[i] == colour;
    }
    return count;
}

static void check_icons(void)
{
    static unsigned char unknown[60 * 44], picture[60 * 44], blank[640 * 460];
    static DWORD pixels[320 * 230], page[320 * 230], symbol[320 * 230];
    HWND window = (HWND)(INT_PTR)0x23456;
    RECT shown = {0, 0, 320, 230};
    HDC dc = CreateCompatibleDC(NULL);
    int i, changed = 0;

    memset(picture, 5, sizeof(picture));
    check(icon_find(unknown, 60, 44) == NULL && icon_find(unknown, 7, 9) == NULL, "an unknown picture has no icon");
    set_option(OPTION_VECTOR_UI, 1);
    set_option(OPTION_MODERN_ICONS, 1);
    hud_clear(window);
    check(hud_add_icon(window, unknown, 10, 10, 60, 44, 0) == 0, "and the game draws it itself");

    for (i = 0; i < 320 * 230; i++) {
        page[i] = pixels[i] = 0x00808080;
    }
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    for (i = 0; i < 320 * 230; i++) {
        changed += pixels[i] != page[i];
    }
    check(changed == 30 * 22, "an icon fills its button and nothing beside it");

    /* A menu that opens over the right half of the button: what is drawn there is the page again. */
    memcpy(pixels, page, sizeof(page));
    hud_clear_rect(window, 130, 60, 200, 120);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[60 * 320 + 55] != 0x00808080 && pixels[60 * 320 + 70] == 0x00808080,
          "an icon does not show through what the game draws over a part of it");

    /* Another picture in its place. */
    memcpy(pixels, page, sizeof(page));
    hud_clear(window);
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    hud_add_icon(window, unknown, 100, 100, 60, 44, 0);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(memcmp(pixels, page, sizeof(page)) == 0, "an icon leaves when the game draws a picture over it");

    /* A picture without an icon over the right half of one, drawn as often as the game likes; the text on it stays. */
    memcpy(pixels, page, sizeof(page));
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    hud_add_glass_button(window, 140, 110, 16, 20, 0, 0, 0, "", 0, 0, 0, 0, 0, 0);
    for (i = 0; i < 5000; i++) {
        hud_add_icon(window, unknown, 130, 90, 60, 44, 0);
        hud_drawn_on_page(window, 130, 90, 60, 44, picture, 60, 1); /* as draw_picture does */
    }
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[60 * 320 + 55] != 0x00808080 && pixels[52 * 320 + 67] == 0x00808080 && pixels[52 * 320 + 90] == 0x00808080,
          "an icon does not show through a picture that the game draws over a part of it");
    check(pixels[60 * 320 + 74] != 0x00808080, "and what was drawn on the icon later stays");

    /* Its see-through pixels leave the icon, and an icon that comes later lies on the picture. */
    hud_clear(window);
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    picture[20 * 60 + 5] = picture[20 * 60 + 4] = picture[21 * 60 + 5] = picture[21 * 60 + 4] = 0;
    hud_drawn_on_page(window, 130, 90, 60, 44, picture, 60, 1);
    memcpy(pixels, page, sizeof(page));
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[55 * 320 + 67] != 0x00808080 && pixels[55 * 320 + 69] == 0x00808080, "an icon shows through a hole in a picture");
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    memcpy(pixels, page, sizeof(page));
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[55 * 320 + 69] != 0x00808080, "an icon that comes after the picture lies on it");

    /* A star on a chosen line of a box: the line keeps its colour around the star. */
    hud_clear(window);
    set_option(OPTION_MODERN_FONTS, 1);
    hud_add_shaded_box(window, 90, 90, 100, 60, 0x700, 0, 10, 11);
    hud_drawn_on_page(window, 90, 100, 100, 16, NULL, 0, 1);
    hud_add_star(window, 0x82, 100, 100);
    memcpy(pixels, page, sizeof(page));
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[50 * 320 + 50] == 0x00808080 && pixels[54 * 320 + 54] != 0x00808080 && pixels[62 * 320 + 60] != 0x00808080,
          "a star on a line of a box leaves the line as it is");

    /* A box that opens over a part of an icon hides that part. */
    hud_clear(window);
    memcpy(pixels, page, sizeof(page));
    hud_add_shaded_box(window, 130, 60, 200, 120, 0x700, 0, 10, 11);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    memcpy(symbol, pixels, sizeof(page));
    hud_clear(window);
    memcpy(pixels, page, sizeof(page));
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    hud_add_shaded_box(window, 130, 60, 200, 120, 0x700, 0, 10, 11);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[60 * 320 + 70] == symbol[60 * 320 + 70] && pixels[60 * 320 + 75] == symbol[60 * 320 + 75]
              && pixels[60 * 320 + 55] != 0x00808080, "a box hides the part of an icon that lies under it");

    /* The same over a star, which is there without the drawn icons too. */
    set_option(OPTION_MODERN_ICONS, 0);
    hud_clear(window);
    hud_add_star(window, 0x80, 100, 100);
    hud_add_icon(window, unknown, 108, 90, 60, 44, 0);
    hud_drawn_on_page(window, 108, 90, 60, 44, picture, 60, 1);
    memcpy(pixels, page, sizeof(page));
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(pixels[53 * 320 + 52] != 0x00808080 && pixels[53 * 320 + 55] == 0x00808080, "nor does a star");
    hud_clear(window);
    set_option(OPTION_MODERN_ICONS, 1);
    memcpy(pixels, page, sizeof(page));

    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, "", 100, 100, 60, 44, 0);
    set_option(OPTION_MODERN_ICONS, 0);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(memcmp(pixels, page, sizeof(page)) == 0, "modern_icons=0 shows none");
    set_option(OPTION_MODERN_ICONS, 1);

    /* A symbol of the page itself: under it the page as it is beside it, not the symbol of the original. */
    memcpy(pixels, page, sizeof(page));
    for (i = 0; i < 320 * 230; i++) {
        if (i % 320 >= 50 && i % 320 < 80 && i / 320 >= 50 && i / 320 < 72) {
            pixels[i] = page[i] = 0x00FF00FF;
        }
    }
    memcpy(symbol, page, sizeof(page));
    hud_clear(window);
    hud_add_known_icon(window, ICON_TICK, ICON_PLATE_PAGE, "", 100, 100, 60, 44, 0);
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(count_colour(pixels, 0x00FF00FF) == 0 && pixels[51 * 320 + 51] == 0x00808080 && memcmp(pixels, page, sizeof(page)) != 0,
          "the icon of a symbol takes the place of the symbol");

    /* The strip below the track: a button stands beside the symbol, and the game brings back a part of both. */
    hud_save_screen(window);
    hud_add_known_icon(window, ICON_CROSS, ICON_PLATE_BUTTON, "", 180, 100, 60, 44, 0);
    hud_restore_area(window, 120, 90, 70, 60);
    memcpy(pixels, symbol, sizeof(page));
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(count_colour(pixels, 0x00FF00FF) == 0, "and stays when the game brings back a part of the page");
    hud_clear(window);
    hud_add_page_icons(window, blank, 0, 0, 640, 460);
    memcpy(pixels, symbol, sizeof(page));
    hud_render(window, dc, pixels, 320, 230, &shown, 640, 460, 0);
    check(memcmp(pixels, symbol, sizeof(page)) == 0, "a page without the symbols of the original gets none");
    hud_close_window(window);
    DeleteDC(dc);
}

/* A picture with holes over the whole page, as the shelves of the car parts: rows 200 to 219 and one row at the top right. */
static void check_overlay(void)
{
    static unsigned char shelves[640 * 460], full[640 * 460];
    static DWORD pixels[640 * 460], dimmed[640 * 460];
    HWND window = (HWND)(INT_PTR)0x23456;
    RECT shown = {0, 0, 640, 460};
    HDC dc = CreateCompatibleDC(NULL);
    int i, k;

    memset(shelves + 200 * 640, 7, 20 * 640);
    memset(full, 7, sizeof(full));
    set_option(OPTION_VECTOR_UI, 1);
    set_option(OPTION_MODERN_FONTS, 1);
    hud_clear(window);
    hud_add_menu_row(window, 20, 190, 100, 40, 1);  /* half under the picture */
    hud_add_menu_row(window, 20, 202, 100, 10, 1);  /* wholly under it */
    hud_add_panel_box(window, 160, 40, 320, 384, "");
    hud_add_overlay(window, 0, 0, 640, 460, shelves, 640);
    hud_add_menu_row(window, 500, 190, 100, 40, 1); /* on it */
    for (i = 0; i < 640 * 460; i++) {
        pixels[i] = 0x00808080;
    }
    hud_render(window, dc, pixels, 640, 460, &shown, 640, 460, 0);
    memcpy(dimmed, pixels, sizeof(pixels));
    check(pixels[300 * 640 + 300] != 0x00808080, "a panel stays when the game draws a picture with holes over it");
    check(pixels[210 * 640 + 300] == 0x00808080 && pixels[205 * 640 + 50] == 0x00808080, "the picture hides what lies under it");
    check(pixels[195 * 640 + 50] != 0x00808080 && pixels[225 * 640 + 50] != 0x00808080, "but nothing in its holes");
    check(pixels[210 * 640 + 550] != 0x00808080, "and what comes later lies on it");

    /* The line of text on the shelves is filled and written again and again. */
    hud_clear_rect(window, 200, 205, 100, 10);
    hud_drawn_on_page(window, 200, 205, 100, 10, NULL, 0, 1);
    hud_clear_rect(window, 200, 205, 100, 10);
    for (i = 0; i < 640 * 460; i++) {
        pixels[i] = 0x00808080;
    }
    hud_render(window, dc, pixels, 640, 460, &shown, 640, 460, 0);
    check(memcmp(pixels, dimmed, sizeof(pixels)) == 0, "it goes on hiding what lies under it where the game draws again");

    /* A picture on the panel shows the page, not what the HUD has under the panel. */
    hud_clear(window);
    hud_add_menu_row(window, 150, 300, 100, 40, 1);
    hud_add_panel_box(window, 160, 40, 320, 384, "");
    hud_drawn_on_page(window, 200, 310, 20, 20, NULL, 0, 1);
    for (i = 0; i < 640 * 460; i++) {
        pixels[i] = 0x00808080;
    }
    hud_render(window, dc, pixels, 640, 460, &shown, 640, 460, 0);
    check(pixels[320 * 640 + 210] == 0x00808080, "a picture on a panel is not mixed with what lies under the panel");

    hud_add_overlay(window, 0, 0, 640, 460, full, 640);
    for (i = 0; i < 640 * 460; i++) {
        pixels[i] = 0x00808080;
    }
    hud_render(window, dc, pixels, 640, 460, &shown, 640, 460, 0);
    check(pixels[300 * 640 + 300] == 0x00808080 && pixels[320 * 640 + 155] == 0x00808080, "a picture without holes is a new page");

    /* A very small picture that is all holes takes nothing away. */
    memset(shelves, 0, sizeof(shelves));
    hud_clear(window);
    hud_add_menu_row(window, 100, 100, 9, 9, 1);
    hud_add_overlay(window, 100, 100, 9, 9, shelves, 640);
    for (i = 0; i < 640 * 460; i++) {
        pixels[i] = 0x00808080;
    }
    hud_render(window, dc, pixels, 640, 460, &shown, 640, 460, 0);
    check(pixels[104 * 640 + 104] != 0x00808080, "a small picture of holes only hides nothing");

    /* More pictures than there are bits for them. Each has a row of its own, and an item comes after it on that row. */
    hud_clear(window);
    hud_add_panel_box(window, 400, 40, 100, 300, "");
    hud_add_menu_row(window, 20, 215, 100, 40, 1); /* half under the picture 8 */
    for (i = 0; i < 9; i++) {
        memset(shelves, 0, sizeof(shelves));
        memset(shelves + (60 + 20 * i) * 640, 7, 10 * 640);
        hud_add_overlay(window, 0, 0, 640, 460, shelves, 640);
        hud_add_menu_row(window, 200, 58 + 20 * i, 100, 14, 1);
    }
    for (i = 0; i < 640 * 460; i++) {
        pixels[i] = 0x00808080;
    }
    hud_render(window, dc, pixels, 640, 460, &shown, 640, 460, 0);
    for (i = 0, k = 0; i < 9; i++) {
        k += pixels[(65 + 20 * i) * 640 + 250] != 0x00808080;
    }
    check(k == 9, "what comes between many pictures with holes stays");
    check(pixels[225 * 640 + 50] == 0x00808080 && pixels[205 * 640 + 450] == 0x00808080 && pixels[65 * 640 + 450] == 0x00808080,
          "and each of them hides what lies under it");
    hud_close_window(window);
    DeleteDC(dc);
}

static void check_hud(void)
{
    static const char *titles[3] = {"File", "Options", "Help"};
    static const char menu_lines_joined[] = "&Open...\0&Save\0~\0E&xit\0@";
    struct hud_topbar_layout lo;
    struct hud_hit_result hit;
    RECT client, shown;
    HWND fake_hwnd = (HWND)(INT_PTR)0x12345;
    BITMAPINFO bi;
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    DWORD *bits = NULL;
    int i, changed = 0;

    /* Reactive layout at 1920x1080 widescreen: top bar spans full client width beyond pillarboxed 4:3 game area. */
    SetRect(&client, 0, 0, 1920, 1080);
    view_fit(640, 460, &client, &shown);
    hud_topbar_compute_layout(&client, &shown, HUD_TOPBAR_MENU, titles, "Next Race: Melbourne", "$20,000,000", &lo);
    check(lo.visible && lo.bar.left == 0 && lo.bar.right == 1920 && lo.bar.top == 0
              && lo.menu_rect[0].left < shown.left && lo.cash_rect.right > shown.right
              && lo.center_rect.left > lo.menu_rect[2].right && lo.center_rect.right < lo.cash_rect.left,
          "widescreen top bar spans full window with menus left, race centred, cash right");

    /* Reactive layout at narrow 480x345: menus, center label, and cash never collide. */
    SetRect(&client, 0, 0, 480, 345);
    view_fit(640, 460, &client, &shown);
    hud_topbar_compute_layout(&client, &shown, HUD_TOPBAR_MENU, titles, "Next Race: Melbourne", "$20,000,000", &lo);
    check(lo.visible && lo.bar.right == 480 && lo.menu_rect[2].right <= lo.center_rect.left
              && lo.center_rect.right <= lo.cash_rect.left,
          "narrow window keeps top bar menus, race label, and cash free of overlap");

    /* Reactive hit-testing in widescreen pillarbox region and dropdown rows (skipping separator). */
    SetRect(&client, 0, 0, 1920, 1080);
    view_fit(640, 460, &client, &shown);
    hud_clear(fake_hwnd);
    hud_topbar_set_menu_titles(fake_hwnd, "File", "Options", "Help");
    hud_topbar_set_next_race(fake_hwnd, "Next Race:", "Melbourne");
    hud_topbar_set_cash(fake_hwnd, "$20,000,000");
    hud_topbar_compute_layout(&client, &shown, HUD_TOPBAR_MENU, titles, "Next Race: Melbourne", "$20,000,000", &lo);
    check(hud_hit_test(fake_hwnd, (lo.menu_rect[0].left + lo.menu_rect[0].right) / 2,
                       (lo.bar.top + lo.bar.bottom) / 2, &client, &shown, &hit)
              && hit.kind == HUD_HIT_MENU_TITLE && hit.index == 1 && hit.game_x == 20,
          "clicking File in widescreen pillarbox maps to File menu");

    hud_dropdown_open(fake_hwnd, 1, menu_lines_joined);
    hud_dropdown_set_row_rect(fake_hwnd, 0, 7, 28, 119, 43);
    hud_dropdown_set_row_rect(fake_hwnd, 1, 7, 44, 119, 59);
    hud_dropdown_set_row_rect(fake_hwnd, 2, 7, 70, 119, 85);
    check(hud_dropdown_is_open(fake_hwnd), "dropdown menu state tracks open menu");
    check(hud_hit_test(fake_hwnd, lo.menu_rect[0].left + 20, lo.bar.bottom + 14, &client, &shown, &hit)
              && hit.kind == HUD_HIT_MENU_ROW && hit.index == 0 && hit.game_y == 35,
          "clicking first dropdown row maps to game menu_lines[0]");
    check(hud_hit_test(fake_hwnd, 1500, 500, &client, &shown, &hit) && hit.kind == HUD_HIT_MENU_OUTSIDE,
          "clicking outside an open dropdown reports outside");
    hud_dropdown_close(fake_hwnd);

    /* Snapshot save/restore and 32-bit HD compositor rendering check. */
    hud_save_screen(fake_hwnd);
    hud_add_glass_button(fake_hwnd, 40, 120, 192, 26, 0, 0, 0, "Quick Start", 96, 128, 11, 0, 6, 1);
    hud_add_stat_bar(fake_hwnd, 40, 200, 100, 16, 750, 0, HUD_BAR_GRADIENT, 0x17, 0x21, 1, "75 %", 146, 200);
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = 1280;
    bi.bmiHeader.biHeight = -920;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    dc = CreateCompatibleDC(NULL);
    bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    check(dc != NULL && bmp != NULL && bits != NULL, "32-bit HD compositor DIB can be created");
    if (dc && bmp && bits) {
        old = SelectObject(dc, bmp);
        for (i = 0; i < 1280 * 920; i++) {
            bits[i] = 0x00808080;
        }
        SetRect(&client, 0, 0, 1280, 920);
        SetRect(&shown, 0, 0, 1280, 920);
        hud_render(fake_hwnd, dc, bits, 1280, 920, &shown, 640, 460, 1);
        /* Top bar left motorsport accent + glass button translucent dark fill should alter the grey canvas. */
        check((bits[10 * 1280 + 1] & 0xFF0000) > 0xA00000 && (bits[260 * 1280 + 100] & 0xFF) < 0x60,
              "HD compositor renders metallic top bar and translucent glass button");
        /* Restoring saved screen removes the button added after save_screen. */
        hud_restore_screen(fake_hwnd);
        for (i = 0; i < 1280 * 920; i++) {
            bits[i] = 0x00808080;
        }
        hud_render(fake_hwnd, dc, bits, 1280, 920, &shown, 640, 460, 1);
        changed = (bits[260 * 1280 + 100] != 0x00808080);
        check(!changed, "hud_restore_screen removes overlays drawn after save_screen");

        /* With modern_fonts=0 and vector_ui/modern_hud=1, overlay containers must not obscure framebuffer text. */
        set_option(OPTION_MODERN_FONTS, 0);
        hud_clear(fake_hwnd);
        hud_add_menu_row(fake_hwnd, 40, 40, 120, 16, 1);
        hud_add_panel_box(fake_hwnd, 40, 100, 160, 96, "Panel");
        hud_add_shaded_box(fake_hwnd, 240, 100, 120, 60, 0x700, 1, 10, 11);
        hud_add_car_strip(fake_hwnd, 240, 200, 128, 26);
        for (i = 0; i < 1280 * 920; i++) {
            bits[i] = 0x00808080;
        }
        hud_render(fake_hwnd, dc, bits, 1280, 920, &shown, 640, 460, 0);
        check(bits[96 * 1280 + 160] == 0x00808080 && bits[260 * 1280 + 160] == 0x00808080
                  && bits[240 * 1280 + 540] == 0x00808080 && bits[420 * 1280 + 540] == 0x00808080,
              "overlay containers do not obscure framebuffer text when modern_fonts=0");
        set_option(OPTION_MODERN_FONTS, 1);
        hud_render(fake_hwnd, dc, bits, 1280, 920, &shown, 640, 460, 0);
        check(bits[96 * 1280 + 160] != 0x00808080 && bits[260 * 1280 + 160] != 0x00808080,
              "overlay containers render when modern_fonts=1");

        /* What the game draws into its page after a box (icons, lines) lies on the box, not under it. */
        {
            static const unsigned char icon[4] = {5, 0, 0, 7}; /* 2 by 2, two of the pixels see-through */
            static const unsigned char half[8] = {0, 5, 0, 0, 0, 0, 7, 0}; /* 2 by 2, each made of two bytes */

            hud_clear(fake_hwnd);
            hud_drawn_on_page(fake_hwnd, 250, 110, 10, 10, NULL, 0, 1); /* before the box: under it */
            hud_add_shaded_box(fake_hwnd, 240, 100, 120, 60, 0x700, 1, 10, 11);
            hud_drawn_on_page(fake_hwnd, 270, 110, 2, 2, icon, 2, 1);
            hud_drawn_on_page(fake_hwnd, 280, 110, 2, 2, half, 4, 2);
            hud_add_panel_box(fake_hwnd, 40, 100, 160, 96, "");
            hud_drawn_on_page(fake_hwnd, 60, 150, 10, 10, NULL, 0, 1);
            hud_save_screen(fake_hwnd);
            hud_clear_rect(fake_hwnd, 270, 110, 2, 2);
            for (i = 0; i < 1280 * 920; i++) {
                bits[i] = 0x00808080;
            }
            hud_render(fake_hwnd, dc, bits, 1280, 920, &shown, 640, 460, 0);
            check(bits[220 * 1280 + 540] != 0x00808080, "a shaded part of the page takes its icon away");
            hud_restore_area(fake_hwnd, 268, 108, 6, 6);
            for (i = 0; i < 1280 * 920; i++) {
                bits[i] = 0x00808080;
            }
            hud_render(fake_hwnd, dc, bits, 1280, 920, &shown, 640, 460, 0);
            check(bits[220 * 1280 + 540] == 0x00808080 && bits[223 * 1280 + 543] == 0x00808080
                      && bits[220 * 1280 + 560] == 0x00808080 && bits[222 * 1280 + 562] == 0x00808080
                      && bits[310 * 1280 + 130] == 0x00808080,
                  "an icon drawn on a box or panel keeps its colours");
            check(bits[220 * 1280 + 542] != 0x00808080 && bits[222 * 1280 + 540] != 0x00808080
                      && bits[220 * 1280 + 562] != 0x00808080,
                  "the box shows through the see-through pixels of an icon");
            check(bits[230 * 1280 + 510] != 0x00808080, "a box covers what was drawn before it");
        }

        SelectObject(dc, old);
        DeleteObject(bmp);
        DeleteDC(dc);
    }
    hud_close_window(fake_hwnd);

    /* Unscaled race mini-windows (display.mini_windows=0) must still composite HD overlays via view_blit. */
    {
        WNDCLASSA wc;
        HWND child;
        HDC target_dc, src_dc;
        HBITMAP src_bmp;
        HGDIOBJ src_old;
        HBRUSH grey;
        RECT r = {0, 0, 200, 120};
        DWORD px;

        memset(&wc, 0, sizeof(wc));
        wc.lpfnWndProc = view_child_proc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.lpszClassName = "gpm2x_test_mini";
        RegisterClassA(&wc);
        set_option(OPTION_MINI_WINDOWS, 0);
        set_option(OPTION_MODERN_FONTS, 1);
        set_option(OPTION_VECTOR_UI, 1);
        child = CreateWindowExA(0, "gpm2x_test_mini", "mini", WS_POPUP, 0, 0, 200, 120, NULL, NULL, wc.hInstance, NULL);
        check(child != NULL, "unscaled child window can be created for HUD test");
        if (child != NULL) {
            view_open(child, 7, 200, 120);
            hud_add_glass_button(child, 20, 20, 120, 26, 0, 0, 0, "Pit", 60, 26, 11, 0, 0, 1);
            target_dc = GetDC(child);
            src_dc = CreateCompatibleDC(target_dc);
            src_bmp = CreateCompatibleBitmap(target_dc, 200, 120);
            src_old = SelectObject(src_dc, src_bmp);
            grey = CreateSolidBrush(RGB(128, 128, 128));
            FillRect(src_dc, &r, grey);
            DeleteObject(grey);
            view_blit(target_dc, 0, 0, 200, 120, src_dc, 0, 0, 200, 120);
            px = view_test_present_pixel(child, 30, 32);
            check(px != 0xFFFFFFFFu && (px & 0xFF) < 0x60,
                  "unscaled race mini-window composites HD overlays when mini_windows=0");
            SelectObject(src_dc, src_old);
            DeleteObject(src_bmp);
            DeleteDC(src_dc);
            ReleaseDC(child, target_dc);
            DestroyWindow(child);
        }
        set_option(OPTION_MINI_WINDOWS, 1);
    }
}

static int same_as_whole_repaint(HWND window, DWORD *before)
{
    int width = 0, height = 0;
    const DWORD *bits;

    GdiFlush();
    bits = view_test_present_bits(window, &width, &height);
    if (bits == NULL || width != 700 || height != 560) {
        return 0;
    }
    memcpy(before, bits, 700 * 560 * sizeof(DWORD));
    view_repaint(window);
    GdiFlush();
    return memcmp(before, bits, 700 * 560 * sizeof(DWORD)) == 0;
}

/* One change of the kind the game makes between two pictures. */
static void change_hud(HWND window, int step)
{
    static const char *const names[] = {"Wing", "1:23.456", "Mechanics", "W", "Pit lane closed"};
    const char *name = names[rand() % 5];
    int x = rand() % 560, y = 24 + rand() % 400;

    static unsigned char holes[70 * 50];
    int i;

    switch (step % 20) {
    case 0: hud_add_text(window, name, x, y, 60, rand() % 12, 11, step % 3 - 1); break;
    case 1: hud_add_glass_button(window, x, y, 90, 26, rand() % 2, rand() % 2, 0, name, x + 20, y + 6, 11, 0, 6, rand() % 2); break;
    case 2: hud_add_toggle_button(window, x, y, 90, 26, rand() % 2, 0, name, x + 36, y + 6, 0, 6); break;
    case 3: hud_add_stat_bar(window, x, y, 60, 14, 600, 0, HUD_BAR_GRADIENT, 0x17, 0x21, 1, name, x + 64, y); break;
    case 4: hud_add_panel_box(window, x, y, 140, 90, name); break;
    case 5: hud_add_bevel(window, x, y, x + 7, y + 7, 0xe0, 0xe0, 0); break;
    case 6: hud_add_text_field(window, x, y, x + 80, y + 18, 1, 1, 1, name, x + 4, y + 2, rand() % 6 - 1); break;
    case 7: hud_add_tooltip(window, x, y, 80, 16, name); break;
    case 8: hud_add_pitboard_text(window, name, x, y, 60, 24); break;
    case 9: hud_add_dropdown_button(window, x, y, 120, 26, name); break;
    case 10: hud_add_small_button(window, x, y, 18, 18, rand() % 3, rand() % 2); break;
    case 11: hud_clear_rect(window, x, y, 120, 80); break;
    case 12: hud_restore_area(window, x, y, 120, 80); break;
    case 13: hud_topbar_set_cash(window, name); break;
    case 14: hud_add_known_icon(window, ICON_TICK, ICON_PLATE_BUTTON, name, x, y, 60, 44, rand() % 4); break;
    case 15: hud_add_star(window, 0x80 + rand() % 4, x, y); break;
    case 16: hud_add_known_icon(window, ICON_CROSS, ICON_PLATE_PAGE, "", x, y, 30, 24, 0); break;
    case 17: hud_clear_rect(window, x, y, 40, 30); break; /* covers a part of an icon */
    case 18: hud_drawn_on_page(window, x, y, 40, 30, NULL, 0, 1); break; /* on boxes and icons */
    case 19:
        for (i = 0; i < 70 * 50; i++) {
            holes[i] = i % 70 / 10 % 2 == 0; /* upright bars */
        }
        hud_add_overlay(window, x, y, 70, 50, holes, 70);
        break;
    }
}

/* Without the modern HUD the window gets the stretched picture itself. A part of it has to be the same as in the whole. */
static void check_parts_without_hud(HWND window)
{
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), 700, -560, 1, 32, BI_RGB}};
    DWORD *whole_bits = NULL, *part_bits = NULL;
    HDC whole = CreateCompatibleDC(NULL), parts = CreateCompatibleDC(NULL);
    HBITMAP whole_bitmap = CreateDIBSection(whole, &info, DIB_RGB_COLORS, (void **)&whole_bits, NULL, 0);
    HBITMAP part_bitmap = CreateDIBSection(parts, &info, DIB_RGB_COLORS, (void **)&part_bits, NULL, 0);
    HGDIOBJ old_whole = SelectObject(whole, whole_bitmap), old_part = SelectObject(parts, part_bitmap);
    int i, wrong = 0, drawn = 0;

    check(whole_bits != NULL && part_bits != NULL, "pictures for parts without the HUD can be created");
    if (whole_bits != NULL && part_bits != NULL) {
        memset(part_bits, 0xFF, 700 * 560 * sizeof(DWORD)); /* no colour has this highest byte */
        view_test_show_part(window, whole, 0, 0, 640, 460);
        for (i = 0; i < 200; i++) {
            view_test_show_part(window, parts, rand() % 630, rand() % 450, 12, 12);
        }
        GdiFlush();
        for (i = 0; i < 700 * 560; i++) {
            if (part_bits[i] != 0xFFFFFFFFu) {
                drawn++;
                wrong += (part_bits[i] ^ whole_bits[i]) << 8 != 0;
            }
        }
        check(drawn > 0 && wrong == 0, "without the HUD, small parts are the same as in the whole picture");
    }
    SelectObject(whole, old_whole);
    SelectObject(parts, old_part);
    DeleteObject(whole_bitmap);
    DeleteObject(part_bitmap);
    DeleteDC(whole);
    DeleteDC(parts);
}

static int same_strip(HWND window, const DWORD *before, int top, int bottom)
{
    int width, height;
    const DWORD *bits;

    GdiFlush();
    bits = view_test_present_bits(window, &width, &height);
    return bits != NULL && memcmp(before + top * 700, bits + top * 700, (size_t)(bottom - top) * 700 * sizeof(DWORD)) == 0;
}

/* The lists that roll, such as the grid before a race: each step brings the saved page back, writes the rows, draws the
 * button, which shows itself, writes the heading and only then shows the heading and the rows. */
static void check_unfinished_page(HWND window, HDC target, HDC source, DWORD *before)
{
    int step, i, width, height, heading = 1, rows = 1, finished = 1;

    hud_clear(window);
    hud_save_screen(window);
    for (step = 0; step < 3; step++) {
        hud_restore_screen(window);
        for (i = 0; i < 60; i++) { /* more texts than MOST_PARTS in old and new together */
            hud_add_text(window, "Montermini", 60 + i % 6 * 80, 90 + i / 6 * 24 - step * 4, 60, 9, 11, -1);
        }
        GdiFlush();
        if (step > 0) {
            memcpy(before, view_test_present_bits(window, &width, &height), 700 * 560 * sizeof(DWORD));
        }
        hud_add_glass_button(window, 540, 409, 90, 26, step % 2, 0, 0, "OK", 580, 417, 11, 0, 0, 1);
        view_blit(target, 540, 409, 100, 51, source, 540, 409, 100, 51);
        if (step > 0) {
            heading &= same_strip(window, before, 0, 90);
            rows &= same_strip(window, before, 90, 440);
        }
        hud_add_text(window, "GRID FOR MELBOURNE", 19, 25, 200, 9, 11, -1);
        view_blit(target, 19, 25, 590, 30, source, 19, 25, 590, 30);
        view_blit(target, 50, 60, 590, 300, source, 50, 60, 590, 300);
        finished &= same_as_whole_repaint(window, before);
    }
    check(heading, "a button that shows itself leaves the heading, which the game has yet to write again");
    check(rows, "and the rows, which the game has yet to show");
    check(finished, "and the page is complete when the game has shown its areas");
}

/* In qualifying every car asks for two small pictures at each step. */
static void check_small_pictures(int smooth)
{
    WNDCLASSA wc;
    HWND window;
    HDC target, source;
    HBITMAP bitmap;
    HGDIOBJ old;
    DWORD *before = malloc(700 * 560 * sizeof(DWORD));
    long long start, composed;
    RECT frame = {0, 0, 700, 560};
    int i, wrong = -1;

    set_option(OPTION_SMOOTH, smooth);
    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = view_child_proc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.lpszClassName = "gpm2x_test_small";
    RegisterClassA(&wc);
    window = CreateWindowExA(0, "gpm2x_test_small", "small", WS_POPUP, 0, 0, 640, 460, NULL, NULL, wc.hInstance, NULL);
    check(window != NULL && before != NULL, "window for small pictures can be created");
    if (window == NULL || before == NULL) {
        return;
    }
    view_open(window, 0, 640, 460);
    /* No whole multiple of the game's size, and bars above and below. */
    AdjustWindowRectEx(&frame, GetWindowLongA(window, GWL_STYLE), FALSE, GetWindowLongA(window, GWL_EXSTYLE));
    SetWindowPos(window, NULL, 0, 0, frame.right - frame.left, frame.bottom - frame.top,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    target = GetDC(window);
    source = CreateCompatibleDC(target);
    bitmap = CreateCompatibleBitmap(target, 640, 460);
    old = SelectObject(source, bitmap);
    srand(1);
    for (i = 0; i < 300; i++) {
        RECT box;
        HBRUSH brush = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
        SetRect(&box, rand() % 600, rand() % 420, 640, 460);
        FillRect(source, &box, brush);
        DeleteObject(brush);
    }
    hud_clear(window);
    hud_topbar_set_menu_titles(window, "File", "Options", "Help");
    hud_topbar_set_cash(window, "$ 1,000");
    hud_add_panel_box(window, 100, 100, 200, 120, "Lap times");
    hud_add_text(window, "Best lap", 110, 140, 60, 0, 11, -1);
    hud_save_screen(window);
    view_blit(target, 0, 0, 640, 460, source, 0, 0, 640, 460);

    start = view_test_composed_pixels();
    for (i = 0; i < 52; i++) {
        int x = 10 + i * 11, y = 30 + i * 7;
        view_blit(target, x, y, 12, 12, source, x, y, 12, 12);
    }
    composed = view_test_composed_pixels() - start;
    check(composed > 0 && composed < 700 * 560 / 4, "the small pictures of 26 cars do not compose the whole window each");
    check(same_as_whole_repaint(window, before), "small pictures over a translucent panel leave what a whole repaint shows");

    /* The page of qualifying times shows itself without its last row, after it wrote all lines anew. */
    for (i = 0; i < 40; i++) {
        hud_add_text(window, "01:32.801", 20 + i % 2 * 300, 60 + i / 2 * 16, 60, 0, 11, -1);
    }
    start = view_test_composed_pixels();
    view_blit(target, 0, 0, 640, 459, source, 0, 0, 640, 459);
    composed = view_test_composed_pixels() - start;
    check(composed <= 700 * 560, "a page full of new text is composed once");
    check(same_as_whole_repaint(window, before), "and looks like a whole repaint");
    hud_restore_screen(window);

    /* The strip below the track: its symbols lie over the page from beside them, which small pictures change too. */
    for (i = 0; i < 12; i++) {
        hud_add_known_icon(window, ICON_TICK, ICON_PLATE_PAGE, "", 20 + i * 50, 420, 30, 24, 0);
    }
    view_repaint(window);
    start = view_test_composed_pixels();
    for (i = 0; i < 52 && wrong < 0; i++) {
        int x = 10 + i * 11, y = 400 + i % 5 * 11;
        view_blit(target, x, y, 12, 12, source, (x + 300) % 620, y - 200, 12, 12);
        if (i % 13 == 12 && !same_as_whole_repaint(window, before)) {
            wrong = i;
        }
    }
    composed = view_test_composed_pixels() - start - 4 * 700 * 560;
    check(wrong < 0, "a small picture beside a symbol of the page leaves what a whole repaint shows");
    check(composed < 700 * 560 / 2, "and does not compose the whole window");
    wrong = -1;
    set_option(OPTION_MODERN_ICONS, 0);
    view_blit(target, 10, 10, 12, 12, source, 10, 10, 12, 12);
    check(same_as_whole_repaint(window, before), "modern_icons shows at once when it changes");
    set_option(OPTION_MODERN_ICONS, 1);
    view_blit(target, 10, 10, 12, 12, source, 10, 10, 12, 12);

    for (i = 0; i < 190 && wrong < 0; i++) {
        int x = rand() % 620, y = rand() % 440;
        change_hud(window, i);
        view_blit(target, x, y, 20, 20, source, (x + i) % 620, (y + i) % 440, 20, 20);
        /* A change elsewhere comes with its own area. */
        BitBlt(source, x, y, 20, 20, source, (x + i) % 620, (y + i) % 440, SRCCOPY);
        view_blit(target, 0, 0, 640, 200, source, 0, 0, 640, 200);
        view_blit(target, 0, 200, 640, 260, source, 0, 200, 640, 260);
        if (!same_as_whole_repaint(window, before)) {
            wrong = i;
        }
    }
    if (wrong >= 0) {
        printf("step %d (kind %d) differs\n", wrong, wrong % 19);
    }
    check(wrong < 0, "areas that together are the page show every change of the HUD");
    check_unfinished_page(window, target, source, before);
    check_parts_without_hud(window);
    SelectObject(source, old);
    DeleteObject(bitmap);
    DeleteDC(source);
    ReleaseDC(window, target);
    DestroyWindow(window);
    free(before);
}

enum { PART_WIDTH = 960, PART_HEIGHT = 690, PART_GREY = 0x00808080 }; /* the page at 150 % */

static void fill_part(DWORD *bits, const RECT *part, DWORD colour)
{
    int x, y;

    for (y = part->top; y < part->bottom; y++) {
        for (x = part->left; x < part->right; x++) {
            bits[y * PART_WIDTH + x] = colour;
        }
    }
}

/* Brings a picture up to date as view.c does: only where hud_changed_parts says so. Tells whether it is then the same as
 * one drawn whole. */
static int parts_are_enough(HWND window, HDC dc, DWORD *bits, DWORD *kept)
{
    RECT shown = {0, 0, PART_WIDTH, PART_HEIGHT}, parts[8], part;
    int i, count = hud_changed_parts(window, &shown, 640, 460, parts, 8);

    for (i = 0; i < count; i++) {
        IntersectRect(&part, &parts[i], &shown);
        fill_part(bits, &part, PART_GREY);
        hud_render_part(window, dc, bits, PART_WIDTH, PART_HEIGHT, &shown, 640, 460, 0, &part);
    }
    GdiFlush();
    memcpy(kept, bits, PART_WIDTH * PART_HEIGHT * sizeof(DWORD));
    fill_part(bits, &shown, PART_GREY);
    hud_render(window, dc, bits, PART_WIDTH, PART_HEIGHT, &shown, 640, 460, 0);
    GdiFlush();
    hud_mark_shown(window);
    return count > 0 && memcmp(kept, bits, PART_WIDTH * PART_HEIGHT * sizeof(DWORD)) == 0;
}

/* Icons on boxes when only parts are drawn: a change of what lies on a box is a change of the picture. */
static void check_hud_parts(void)
{
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), PART_WIDTH, -PART_HEIGHT, 1, 32, BI_RGB}};
    HWND window = (HWND)(INT_PTR)0x23456;
    RECT shown = {0, 0, PART_WIDTH, PART_HEIGHT}, part = {110, 200, 400, 230}, parts[8];
    HDC dc = CreateCompatibleDC(NULL);
    DWORD *bits = NULL, *kept = (DWORD *)malloc(PART_WIDTH * PART_HEIGHT * sizeof(DWORD));
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    int x, y, outside = 0;

    hud_clear(window);
    hud_add_panel_box(window, 40, 100, 160, 96, "");
    hud_add_shaded_box(window, 240, 100, 121, 61, 0x700, 1, 10, 11);
    hud_save_screen(window);
    fill_part(bits, &shown, PART_GREY);
    hud_render(window, dc, bits, PART_WIDTH, PART_HEIGHT, &shown, 640, 460, 0);
    hud_mark_shown(window);
    check(hud_changed_parts(window, &shown, 640, 460, parts, 8) == 0, "a HUD that is shown has no changed parts");

    hud_drawn_on_page(window, 251, 111, 33, 17, NULL, 0, 1);
    check(parts_are_enough(window, dc, bits, kept), "an icon drawn on a box is a changed part");
    hud_drawn_on_page(window, 61, 141, 21, 21, NULL, 0, 1);
    check(parts_are_enough(window, dc, bits, kept), "so is one on a panel");
    hud_drawn_on_page(window, 61, 141, 21, 21, NULL, 0, 1);
    check(hud_changed_parts(window, &shown, 640, 460, parts, 8) == 0, "but not when it is drawn there again");
    hud_clear_rect(window, 251, 111, 9, 5);
    check(parts_are_enough(window, dc, bits, kept), "a piece taken away from an icon is a changed part");
    hud_save_area(window, 0, 0, 1, 1);
    hud_restore_area(window, 251, 111, 32, 16);
    check(parts_are_enough(window, dc, bits, kept), "so is an icon that goes when the page is restored there");
    hud_restore_saved_area(window);
    check(parts_are_enough(window, dc, bits, kept), "and one that comes back with a saved area");

    /* A part that cuts through both icons. */
    fill_part(bits, &shown, 0x00123456);
    fill_part(bits, &part, PART_GREY);
    hud_render_part(window, dc, bits, PART_WIDTH, PART_HEIGHT, &shown, 640, 460, 0, &part);
    GdiFlush();
    for (y = 0; y < PART_HEIGHT; y++) {
        for (x = 0; x < PART_WIDTH; x++) {
            outside += (x < part.left || x >= part.right || y < part.top || y >= part.bottom)
                    && bits[y * PART_WIDTH + x] != 0x00123456;
        }
    }
    check(outside == 0 && bits[220 * PART_WIDTH + 115] == PART_GREY, "a part with icons changes nothing outside it");

    fill_part(bits, &shown, PART_GREY);
    hud_render(window, dc, bits, PART_WIDTH, PART_HEIGHT, &shown, 640, 460, 0);
    hud_restore_screen(window);
    check(parts_are_enough(window, dc, bits, kept), "icons that go with the restored screen are a changed part");

    hud_close_window(window);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    free(kept);
}

/* The rectangle that holds all pixels that are not the grey page. */
static RECT drawn_box(const DWORD *bits)
{
    RECT box = {PART_WIDTH, PART_HEIGHT, 0, 0};
    int x, y;

    for (y = 0; y < PART_HEIGHT; y++) {
        for (x = 0; x < PART_WIDTH; x++) {
            if ((bits[y * PART_WIDTH + x] ^ PART_GREY) << 8 != 0) {
                box.left = min(box.left, x);
                box.top = min(box.top, y);
                box.right = max(box.right, x + 1);
                box.bottom = max(box.bottom, y + 1);
            }
        }
    }
    return box;
}

/* The letters of 1996 have other proportions than those of today: "Minardi" had 34 pixels, "Benetton" 45. */
static void check_text_size(void)
{
    static const int fonts[] = {HUD_FONT_REGULAR, HUD_FONT_BOLD, HUD_FONT_HEADING, HUD_FONT_MENU, HUD_FONT_OUTLINE,
                                HUD_FONT_LETTER};
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), PART_WIDTH, -PART_HEIGHT, 1, 32, BI_RGB}};
    HWND window = (HWND)(INT_PTR)0x23456;
    RECT all = {0, 0, PART_WIDTH, PART_HEIGHT};
    HDC dc = CreateCompatibleDC(NULL);
    DWORD *bits = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    int i, scale, other_height = 0, too_wide = 0, narrower = 0;

    set_option(OPTION_MODERN_FONTS, 1);
    for (i = 0; i < 6; i++) {
        for (scale = 1; scale <= 4; scale++) {
            RECT shown = {0, 0, 640 * scale, 460 * scale}, box[2];
            int k;
            for (k = 0; k < 2; k++) {
                fill_part(bits, &all, PART_GREY);
                hud_clear(window);
                hud_add_text(window, "Minardi", 10, 40, k == 0 ? 34 : 200, fonts[i], 11, -1);
                hud_render(window, dc, bits, PART_WIDTH, PART_HEIGHT, &shown, 640, 460, 0);
                GdiFlush();
                box[k] = drawn_box(bits);
            }
            /* Windows draws the edge of a narrowed letter up to one pixel off. A smaller font is off by more at scale 4. */
            other_height += abs(box[0].top - box[1].top) > 1 || abs(box[0].bottom - box[1].bottom) > 1;
            /* The frame of an outline and the smoothed edge of a letter may reach out a little. */
            too_wide += box[0].right > (10 + 34 + 2) * scale + 1;
            narrower += box[0].right < box[1].right;
        }
    }
    check(other_height == 0, "a text has the same height of letters in a narrow place as in a wide one");
    check(too_wide == 0 && narrower > 0, "and still keeps to the width it has");
    hud_close_window(window);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
}

/* Font 3 of the game draws its main letters two pixels below the y it is given, so its callers give a y two pixels
 * above the label beside them. The modern font of that style has to stand in the same place as the label. */
static void check_shadow_origin(void)
{
    static const int styles[2] = {HUD_FONT_REGULAR, HUD_FONT_SHADOW};
    static const int ys[2] = {40, 38};
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), PART_WIDTH, -PART_HEIGHT, 1, 32, BI_RGB}};
    HWND window = (HWND)(INT_PTR)0x23457;
    RECT all = {0, 0, PART_WIDTH, PART_HEIGHT};
    HDC dc = CreateCompatibleDC(NULL);
    DWORD *bits = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    RECT box[2];
    int i;

    set_option(OPTION_MODERN_FONTS, 1);
    for (i = 0; i < 2; i++) {
        fill_part(bits, &all, PART_GREY);
        hud_clear(window);
        hud_add_text(window, "1", 20, ys[i], 20, styles[i], 11, -1);
        hud_render(window, dc, bits, PART_WIDTH, PART_HEIGHT, &all, 640, 460, 0);
        GdiFlush();
        box[i] = drawn_box(bits);
    }
    check(box[0].bottom > box[0].top && abs(box[0].top - box[1].top) <= 1,
          "a value of the shadowed font stands on the line of its label");
    hud_close_window(window);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
}

/* A WAV file of the game's kind: 8 bits, mono, 11025 Hz. */
static int make_wave(unsigned char *file, int samples, unsigned char value, unsigned int claimed)
{
    static const unsigned char head[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0,
        0, 1, 0, 1, 0, 0x11, 0x2B, 0, 0, 0x11, 0x2B, 0, 0, 1, 0, 8, 0, 'd', 'a', 't', 'a'};

    memcpy(file, head, 44);
    memcpy(file + 40, &claimed, 4);
    memset(file + 44, value, samples);
    return 44 + samples;
}

/* The caret of a text field stands where the font of the text has the next letter, in windows of any size. */
#define FIELD_WIDTH 1200
#define FIELD_HEIGHT 300

static void draw_field(HWND window, HDC dc, DWORD *bits, double scale, const char *text, int cursor, int only_text)
{
    RECT shown;

    SetRect(&shown, 0, 0, (int)(640 * scale), (int)(460 * scale));
    memset(bits, 0, FIELD_WIDTH * FIELD_HEIGHT * sizeof(DWORD));
    hud_clear(window);
    if (only_text) {
        hud_add_field_text(window, 20, 30, 240, 48, text, 25, 32, cursor);
    } else {
        hud_add_text_field(window, 20, 30, 240, 48, 1, 1, 1, text, 25, 32, cursor);
    }
    hud_render(window, dc, bits, FIELD_WIDTH, FIELD_HEIGHT, &shown, 640, 460, 0);
    GdiFlush();
}

/* The rectangle in which two pictures differ. */
static RECT difference(const DWORD *one, const DWORD *other)
{
    RECT found = {FIELD_WIDTH, FIELD_HEIGHT, 0, 0};
    int x, y;

    for (y = 0; y < FIELD_HEIGHT; y++) {
        for (x = 0; x < FIELD_WIDTH; x++) {
            if ((one[y * FIELD_WIDTH + x] ^ other[y * FIELD_WIDTH + x]) << 8 != 0) {
                found.left = min(found.left, x);
                found.top = min(found.top, y);
                found.right = max(found.right, x + 1);
                found.bottom = max(found.bottom, y + 1);
            }
        }
    }
    return found;
}

static void check_caret(void)
{
    static const char *const texts[] = {"HHHHHHHHHHHHHHHH", "llllllllllllllll", "HlHlHlHlHlHlHlHl",
                                        "HHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH"};
    static const double scales[] = {1.0, 1.5, 2.0, 3.8};
    BITMAPINFO info = {{sizeof(BITMAPINFOHEADER), FIELD_WIDTH, -FIELD_HEIGHT, 1, 32, BI_RGB}};
    HWND window = (HWND)(INT_PTR)0x54321;
    HDC dc = CreateCompatibleDC(NULL);
    DWORD *bits = NULL, *plain = malloc(FIELD_WIDTH * FIELD_HEIGHT * sizeof(DWORD));
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    int i, k, cursor, only_text, misplaced = 0, touching = 0, missed = 0;

    for (i = 0; i < 4; i++) {
        for (k = 0; k < 4; k++) {
            int length = (int)strlen(texts[i]);
            double scale = scales[k];

            for (only_text = 0; only_text < 2; only_text++) {
                RECT ink, caret;
                draw_field(window, dc, bits, scale, "", -1, only_text);
                memcpy(plain, bits, FIELD_WIDTH * FIELD_HEIGHT * sizeof(DWORD));
                draw_field(window, dc, bits, scale, texts[i], -1, only_text);
                ink = difference(bits, plain);
                memcpy(plain, bits, FIELD_WIDTH * FIELD_HEIGHT * sizeof(DWORD));
                for (cursor = 0; cursor <= length; cursor += length / 4) {
                    /* All these texts repeat every two letters, so the letters before the caret take their share. */
                    double wanted = ink.left + (double)(ink.right - ink.left) * cursor / length;
                    draw_field(window, dc, bits, scale, texts[i], cursor, only_text);
                    caret = difference(bits, plain);
                    misplaced += caret.right <= caret.left || fabs(caret.left - wanted) > 2.0 + 2.0 * scale;
                    touching += caret.top < ink.bottom;
                    missed += hud_field_letter_at(window, 20, 240, texts[i], 25,
                                                  (int)((caret.left + caret.right) / 2 / scale)) != cursor && scale > 1.0;
                }
            }
        }
    }
    check(misplaced == 0, "the caret of a text field stands at its letter");
    check(touching == 0, "and below the letters");
    check(missed == 0, "and a click there finds the same letter");
    check(hud_field_letter_at(window, 20, 240, texts[1], 25, 22) == 0
              && hud_field_letter_at(window, 20, 240, texts[1], 25, 240) == 16, "clicks beside the text go to its ends");
    hud_close_window(window);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    free(plain);
}

static void check_mixer(void)
{
    static unsigned char file[2000];
    static short out[2 * 5000];
    int size;

    audio_test_without_card();
    size = make_wave(file, 1000, 128 + 40, 1000);
    check(audio_play_memory(CHANNEL_EFFECT, file, size), "a sound of the game can be played");
    audio_mix(out, 3000);
    check(out[0] == 40 * 256 && out[1] == 40 * 256 && out[5999] == 40 * 256, "it goes to both sides, as loud as it is");
    audio_play_memory(CHANNEL_SPEECH, file, size);
    audio_mix(out, 100);
    check(out[100] == 80 * 256, "two sounds are added");
    audio_play_memory(CHANNEL_MUSIC, file, size);
    size = make_wave(file, 1000, 255, 1000);
    audio_play_memory(CHANNEL_EFFECT, file, size);
    audio_play_memory(CHANNEL_SPEECH, file, size);
    audio_mix(out, 100);
    check(out[100] == 32767, "too much is cut and does not turn over");
    audio_mix(out, 5000);
    check(out[9999] == 0 && !audio_is_playing(CHANNEL_EFFECT) && !audio_is_playing(CHANNEL_MUSIC), "1000 samples end in time");

    size = make_wave(file, 1000, 128 + 40, 0x7FFFFFFF);
    check(audio_play_memory(CHANNEL_EFFECT, file, size), "a file may claim to be longer than it is");
    audio_pause(CHANNEL_EFFECT, 1);
    audio_mix(out, 5000);
    check(out[0] == 0 && audio_is_playing(CHANNEL_EFFECT), "a pause is silent and loses nothing");
    audio_pause(CHANNEL_EFFECT, 0);
    set_option(OPTION_EFFECTS_VOLUME, 50);
    audio_options_changed();
    audio_mix(out, 100);
    check(out[50] == 20 * 256, "half the volume");
    audio_stop(CHANNEL_EFFECT);
    set_option(OPTION_EFFECTS_VOLUME, 100);
    audio_options_changed();
    check(!audio_play_memory(CHANNEL_EFFECT, "RIFF, but no sound", 18) && !audio_play_memory(CHANNEL_EFFECT, file, 30),
          "something else is refused");
}

static void write_text(const char *name, const char *text)
{
    FILE *file = fopen(name, "wb");

    fputs(text, file);
    fclose(file);
}

static int write_bytes(const char *name, const unsigned char *bytes, int size)
{
    FILE *file = fopen(name, "wb");

    if (file == NULL) {
        return 0;
    }
    fwrite(bytes, 1, (size_t)size, file);
    fclose(file);
    return 1;
}

static void check_image_files(void)
{
    static const unsigned char rgba[4 * 3 * 4] = {
        200, 50, 60, 255, 10, 20, 30, 255, 0, 255, 0, 255, 255, 255, 255, 255,
        0, 0, 0, 255, 1, 2, 3, 0, 50, 60, 70, 100, 100, 110, 120, 128,
        255, 255, 0, 255, 0, 255, 255, 255, 255, 0, 255, 255, 128, 128, 128, 255};
    static const unsigned char close_rgba[2 * 4] = {100, 100, 100, 255, 101, 100, 100, 255};
    unsigned char palette[768], palette2[768], close_palette[768], raw_palette[768], dup_palette[768];
    unsigned char nonwhite_palette[768];
    unsigned char indexed[4] = {0, 10, 10, 0}, dup_indexed[4] = {10, 11, 11, 10}, white_indexed[4] = {10, 11, 255, 10};
    unsigned char red[4] = {200, 50, 60, 255}, clear[4] = {1, 2, 3, 0};
    unsigned char block[0x1000], sheet[2 * 0x400];
    struct image_pixels image;
    char before[MAX_PATH], base[MAX_PATH], found[IMAGE_PATH_MAX];
    int i, ok;

    GetCurrentDirectoryA(sizeof(before), before);
    GetTempPathA(sizeof(base) - 30, base);
    strcat(base, "gpm2x_images");
    CreateDirectoryA(base, NULL);
    SetCurrentDirectoryA(base);
    WritePrivateProfileStringA("mods", "folders", "first, second", settings_file());
    CreateDirectoryA("mods", NULL);
    CreateDirectoryA("mods\\first", NULL);
    CreateDirectoryA("mods\\first\\images", NULL);
    CreateDirectoryA("mods\\second", NULL);
    CreateDirectoryA("mods\\second\\images", NULL);
    CreateDirectoryA("images", NULL);
    CreateDirectoryA("images\\news", NULL);
    CreateDirectoryA("images\\helm1", NULL);
    CreateDirectoryA("images\\spons", NULL);
    CreateDirectoryA("images\\spons\\visor", NULL);
    CreateDirectoryA("images\\compicon", NULL);
    CreateDirectoryA("news", NULL);

    memset(palette, 0, sizeof(palette));
    palette[10 * 3] = 10; palette[10 * 3 + 1] = 20; palette[10 * 3 + 2] = 30;
    palette[11 * 3] = 200; palette[11 * 3 + 1] = 50; palette[11 * 3 + 2] = 60;
    palette[12 * 3] = 0; palette[12 * 3 + 1] = 255; palette[12 * 3 + 2] = 0;
    palette[13 * 3] = 255; palette[13 * 3 + 1] = 255; palette[13 * 3 + 2] = 0;
    palette[14 * 3] = 0; palette[14 * 3 + 1] = 255; palette[14 * 3 + 2] = 255;
    palette[15 * 3] = 255; palette[15 * 3 + 1] = 0; palette[15 * 3 + 2] = 255;
    memset(palette2, 0, sizeof(palette2));
    palette2[10 * 3] = 100; palette2[10 * 3 + 1] = 150; palette2[10 * 3 + 2] = 200;
    palette2[255 * 3] = palette2[255 * 3 + 1] = palette2[255 * 3 + 2] = 255;
    memset(close_palette, 0, sizeof(close_palette));
    close_palette[10 * 3] = 100; close_palette[10 * 3 + 1] = 100; close_palette[10 * 3 + 2] = 100;
    close_palette[11 * 3] = 101; close_palette[11 * 3 + 1] = 100; close_palette[11 * 3 + 2] = 100;
    close_palette[255 * 3] = close_palette[255 * 3 + 1] = close_palette[255 * 3 + 2] = 255;

    check(write_png_rgba("fixture.png", 4, 3, rgba), "a PNG picture can be made");
    check(write_png_rgba("close.png", 2, 1, close_rgba), "a PNG with close colours can be made");
    memset(dup_palette, 0, sizeof(dup_palette));
    dup_palette[10 * 3] = dup_palette[11 * 3] = 0;
    dup_palette[10 * 3 + 1] = dup_palette[11 * 3 + 1] = 0;
    dup_palette[10 * 3 + 2] = dup_palette[11 * 3 + 2] = 0;
    dup_palette[255 * 3] = dup_palette[255 * 3 + 1] = dup_palette[255 * 3 + 2] = 255;
    check(write_png_indexed("dup.png", 2, 2, dup_indexed, dup_palette), "an indexed PNG with repeated colours can be made");
    memcpy(nonwhite_palette, dup_palette, sizeof(nonwhite_palette));
    nonwhite_palette[255 * 3] = nonwhite_palette[255 * 3 + 1] = nonwhite_palette[255 * 3 + 2] = 0;
    check(write_png_indexed("dup255.png", 2, 2, white_indexed, dup_palette),
          "an indexed PNG with white index 255 can be made");
    check(write_png_indexed("indexed.png", 2, 2, indexed, palette2), "an indexed PNG picture can be made");
    check(write_png_rgba("red.png", 1, 1, red) && write_png_rgba("clear.png", 1, 1, clear),
          "small PNG pictures can be made");

    check(image_load("fixture.png", 0, 0, palette, &image), "a PNG picture is read with a palette");
    if (image.pixels != NULL) {
        check(image.width == 4 && image.height == 3, "and has the size of the picture");
        check(image.pixels[0] == 11 && image.pixels[1] == 10 && image.pixels[2] == 12,
              "colours that are in the palette take their places");
        check(image.pixels[3] == 255, "white takes the white of the game");
        check(image.pixels[5] == 0 && image.pixels[6] == 0 && image.pixels[7] != 0 && image.pixels[4] != 0,
              "transparent pixels are 0 and opaque ones are not");
        check(image.pixels[8] == 13 && image.pixels[9] == 14 && image.pixels[10] == 15,
              "the other colours of the palette are found");
    } else {
        check(0, "a PNG picture is read with a palette");
    }
    image_free(&image);

    check(image_load("close.png", 0, 0, close_palette, &image), "close palette colours are mapped");
    check(image.pixels != NULL && image.width == 2 && image.height == 1 && image.pixels[0] == 10
              && image.pixels[1] == 11,
          "to their own entries without a cache collision");
    image_free(&image);

    check(image_load("indexed.png", 0, 0, palette2, &image), "an indexed PNG with transparency is read");
    if (image.pixels != NULL) {
        check(image.width == 2 && image.height == 2 && image.pixels[0] == 0 && image.pixels[1] == 10
                  && image.pixels[2] == 10 && image.pixels[3] == 0,
              "its palette and see-through index are kept");
    } else {
        check(0, "an indexed PNG with transparency is read");
    }
    image_free(&image);

    check(image_load("dup.png", 0, 0, dup_palette, &image), "an indexed PNG with repeated colours is read");
    if (image.pixels != NULL) {
        check(image.width == 2 && image.height == 2 && image.pixels[0] == 10 && image.pixels[1] == 11
                  && image.pixels[2] == 11 && image.pixels[3] == 10,
              "and repeated colours keep the indices of the picture");
    } else {
        check(0, "an indexed PNG with repeated colours is read");
    }
    image_free(&image);

    check(image_load("dup255.png", 0, 0, nonwhite_palette, &image),
          "an indexed PNG with a white index 255 is read against a non-white PCX entry");
    if (image.pixels != NULL) {
        check(image.width == 2 && image.height == 2 && image.pixels[0] == 10 && image.pixels[1] == 11
                  && image.pixels[2] == 255 && image.pixels[3] == 10,
              "and keeps its indices including white index 255");
    } else {
        check(0, "an indexed PNG with a white index 255 is read against a non-white PCX entry");
    }
    image_free(&image);

    check(image_load("fixture.png", 0, 0, NULL, &image), "a PNG picture without a palette is read");
    if (image.pixels != NULL) {
        ok = image.width == 4 && image.height == 3 && image.pixels[5] == 0 && image.pixels[6] == 0
             && image.pixels[3] != 0 && image.pixels[0] != 0 && image.pixels[11] != 0;
        for (i = 10; i <= 244; i++) {
            ok |= image.palette[i * 3] != 0 || image.palette[i * 3 + 1] != 0 || image.palette[i * 3 + 2] != 0;
        }
        check(ok && image.palette[255 * 3] == 255, "with a palette made from it and see-through pixels");
    } else {
        check(0, "a PNG picture without a palette is read");
    }
    image_free(&image);

    check(image_load("fixture.png", 2, 2, palette, &image), "a picture can be scaled");
    check(image.pixels != NULL && image.width == 2 && image.height == 2, "to the size that was asked for");
    image_free(&image);

    write_text("unknown.bmp", "not an image");
    check(!image_load("unknown.bmp", 0, 0, palette, &image), "what is not a picture is refused");

    memset(raw_palette, 0, sizeof(raw_palette));
    raw_palette[10 * 3] = 200; raw_palette[10 * 3 + 1] = 50; raw_palette[10 * 3 + 2] = 60;
    raw_palette[255 * 3] = raw_palette[255 * 3 + 1] = raw_palette[255 * 3 + 2] = 255;
    check(write_bytes("gpm.pal", raw_palette, sizeof(raw_palette)), "a raw palette file can be made");
    check(image_decode_block("helm1.edy", "red.png", 0x1000, block), "a raw palette is used for a sprite block");
    ok = 1;
    for (i = 0; i < 0x1000; i++) {
        ok &= block[i] == 10;
    }
    check(ok, "with its colours");
    DeleteFileA("gpm.pal");

    image_set_palette(palette);
    check(image_decode_block("helm1.edy", "red.png", 0x1000, block), "a sprite block is read from a PNG");
    ok = 1;
    for (i = 0; i < 0x1000; i++) {
        ok &= block[i] == 11;
    }
    check(ok, "and scaled to the size of the block of the sheet");
    check(image_decode_block("helm1.edy", "clear.png", 0x1000, block), "a transparent block is read");
    ok = 1;
    for (i = 0; i < 0x1000; i++) {
        ok &= block[i] == 0;
    }
    check(ok, "as all see-through pixels");

    write_text("images\\compicon\\1.png", "x");
    check(write_png_rgba("images\\compicon\\1.png", 1, 1, red), "a block picture can be placed with contents");
    memset(sheet, 0xAA, sizeof(sheet));
    check(image_apply_sheet("compicon.edy", sheet, sizeof(sheet)) == 1, "one block of a sheet is replaced");
    ok = 1;
    for (i = 0; i < 0x400; i++) {
        ok &= sheet[i] == 0xAA;
        ok &= sheet[0x400 + i] == 11;
    }
    check(ok, "only the block with a picture and all of it");
    check(image_sheet_has_overrides("compicon.edy", sizeof(sheet)), "the sheet knows it has a picture");
    memset(sheet, 0, sizeof(sheet));
    check(image_load_sheet_only("compicon.edy", sheet, sizeof(sheet)) && sheet[0] == 0 && sheet[0x400] == 11,
          "a sheet that is not there is built from its pictures");

    find_mods();
    write_text("mods\\second\\images\\main3.png", "x");
    check(image_find_page("main3.pcx", found, sizeof(found)) == 1, "a picture of a mod is found");
    check(strstr(found, "second") != NULL, "in the second mod");
    write_text("mods\\first\\main3.bmp", "x");
    check(image_find_page("main3.pcx", found, sizeof(found)) == 1, "the first mod comes first");
    check(strstr(found, "first") != NULL && strstr(found, "main3.bmp") != NULL, "with its own file");
    write_text("mods\\first\\images\\main3.tga", "x");
    check(image_find_page("main3.pcx", found, sizeof(found)) == 1, "images in a mod are found");
    check(strstr(found, "first") != NULL && strstr(found, "images") != NULL && strstr(found, "main3.tga") != NULL,
          "in the images folder of the mod");
    DeleteFileA("mods\\second\\images\\main3.png");
    DeleteFileA("mods\\first\\main3.bmp");
    DeleteFileA("mods\\first\\images\\main3.tga");
    write_text("mods\\first\\main3.pcx", "x");
    check(image_find_page("main3.pcx", found, sizeof(found)) == 2, "a mod with the original stops the search");
    DeleteFileA("mods\\first\\main3.pcx");
    write_text("mods\\second\\images\\main3.png", "x");
    write_text("images\\main3.png", "x");
    write_text("main3.bmp", "x");
    check(image_find_page("main3.pcx", found, sizeof(found)) == 1, "the images folder of the game is next");
    check(strstr(found, "images") != NULL && strstr(found, "main3.png") != NULL, "before a picture beside the game");
    DeleteFileA("images\\main3.png");
    DeleteFileA("mods\\second\\images\\main3.png");
    check(image_find_page("main3.pcx", found, sizeof(found)) == 1, "a picture beside the original is found");
    check(strstr(found, "main3.bmp") != NULL, "as the same name with another extension");
    DeleteFileA("main3.bmp");
    write_text("news\\df0.pcx", "x");
    write_text("images\\news\\df0.png", "x");
    check(image_find_page("news\\df0.pcx", found, sizeof(found)) == 1, "a picture in a subfolder keeps its place");
    check(strstr(found, "images") != NULL && strstr(found, "news") != NULL && strstr(found, "df0.png") != NULL,
          "under images in the same subfolder");
    write_text("direct.png", "x");
    check(image_find_page("direct.png", found, sizeof(found)) == 1, "a common image named directly is found");
    check(strstr(found, "direct.png") != NULL, "under its own name");

    write_text("images\\helm1\\3.png", "x");
    write_text("images\\spons\\visor\\2.png", "x");
    check(image_find_block("helm1.edy", 3, found, sizeof(found)) == 1, "a block in images is found");
    check(strstr(found, "helm1") != NULL && strstr(found, "3.png") != NULL, "with the number of the block");
    check(image_find_block("spons\\visor.edy", 2, found, sizeof(found)) == 1, "a block in a subfolder is found");
    check(strstr(found, "spons") != NULL && strstr(found, "visor") != NULL && strstr(found, "2.png") != NULL,
          "under the folder of its sheet");

    DeleteFileA("fixture.png");
    DeleteFileA("close.png");
    DeleteFileA("dup.png");
    DeleteFileA("dup255.png");
    DeleteFileA("indexed.png");
    DeleteFileA("red.png");
    DeleteFileA("clear.png");
    DeleteFileA("unknown.bmp");
    DeleteFileA("images\\compicon\\1.png");
    DeleteFileA("images\\helm1\\3.png");
    DeleteFileA("images\\spons\\visor\\2.png");
    DeleteFileA("images\\news\\df0.png");
    DeleteFileA("news\\df0.pcx");
    DeleteFileA("direct.png");
    WritePrivateProfileStringA("mods", NULL, NULL, settings_file());
    find_mods();

    RemoveDirectoryA("mods\\first\\images");
    RemoveDirectoryA("mods\\first");
    RemoveDirectoryA("mods\\second\\images");
    RemoveDirectoryA("mods\\second");
    RemoveDirectoryA("mods");
    RemoveDirectoryA("images\\compicon");
    RemoveDirectoryA("images\\spons\\visor");
    RemoveDirectoryA("images\\spons");
    RemoveDirectoryA("images\\helm1");
    RemoveDirectoryA("images\\news");
    RemoveDirectoryA("images");
    RemoveDirectoryA("news");
    SetCurrentDirectoryA(before);
    RemoveDirectoryA(base);
}

static void check_mods(void)
{
    char before[MAX_PATH], folder[MAX_PATH], text[8] = "";
    int file;

    GetCurrentDirectoryA(sizeof(before), before);
    GetTempPathA(sizeof(folder) - 20, folder);
    strcat(folder, "gpm2x_mods");
    CreateDirectoryA(folder, NULL);
    SetCurrentDirectoryA(folder);
    CreateDirectoryA("mods", NULL);
    CreateDirectoryA("mods\\first", NULL);
    CreateDirectoryA("mods\\second one", NULL);
    write_text("both.pcx", "game");
    write_text("mods\\first\\both.pcx", "1st");
    write_text("mods\\second one\\both.pcx", "2nd");
    write_text("mods\\second one\\new.pcx", "new");
    WritePrivateProfileStringA("mods", "folders", "first, second one ,missing", settings_file());
    find_mods();
    file = mod_lopen("both.pcx", OF_READ);
    _lread(file, text, 3);
    _lclose(file);
    check(strcmp(text, "1st") == 0, "the first mod with a file wins");
    check(strstr(mod_file("new.pcx"), "second one") != NULL, "a second mod adds files");
    check(strcmp(mod_file("none.pcx"), "none.pcx") == 0, "what no mod has is that of the game");
    check(strcmp(mod_file("C:\\both.pcx"), "C:\\both.pcx") == 0, "a full name is left alone");
    file = mod_lopen("both.pcx", OF_READWRITE);
    _lread(file, text, 3);
    _lclose(file);
    check(strcmp(text, "gam") == 0, "a file that is written to is that of the game");
    WritePrivateProfileStringA("mods", "folders", "..\\mods\\first", settings_file());
    find_mods();
    check(strcmp(mod_file("both.pcx"), "both.pcx") == 0, "a mod cannot lead out of its folder");
    WritePrivateProfileStringA("mods", NULL, NULL, settings_file());
    find_mods();
    DeleteFileA("both.pcx");
    DeleteFileA("mods\\first\\both.pcx");
    DeleteFileA("mods\\second one\\both.pcx");
    DeleteFileA("mods\\second one\\new.pcx");
    RemoveDirectoryA("mods\\first");
    RemoveDirectoryA("mods\\second one");
    RemoveDirectoryA("mods");
    SetCurrentDirectoryA(before);
    RemoveDirectoryA(folder);
}

static void check_folder(void)
{
    char base[MAX_PATH], game[MAX_PATH], spaced[MAX_PATH], exe[MAX_PATH], other[MAX_PATH], bad[MAX_PATH], bad_exe[MAX_PATH];
    char quoted[MAX_PATH + 4], found[MAX_PATH], tiny[4];

    GetTempPathA(sizeof(base) - 20, base);
    strcat(base, "gpm2x_folder");
    CreateDirectoryA(base, NULL);
    snprintf(game, sizeof(game), "%s\\game", base);
    CreateDirectoryA(game, NULL);
    snprintf(exe, sizeof(exe), "%s\\GPM2.EXE", game);
    write_text(exe, "");
    snprintf(other, sizeof(other), "%s\\OTHER.EXE", game);
    write_text(other, "");
    snprintf(spaced, sizeof(spaced), "%s\\spaced game", base);
    CreateDirectoryA(spaced, NULL);
    snprintf(exe, sizeof(exe), "%s\\GPM2.EXE", spaced);
    write_text(exe, "");
    snprintf(bad, sizeof(bad), "%s\\bad", base);
    CreateDirectoryA(bad, NULL);
    snprintf(bad_exe, sizeof(bad_exe), "%s\\GPM2.EXE", bad);
    CreateDirectoryA(bad_exe, NULL);
    check(is_game_folder(game) && !is_game_folder(base) && !is_game_folder(bad),
          "a folder is the game folder when it holds GPM2.EXE as a file");
    check(game_folder_from_command_line(game, found, sizeof(found)) && _stricmp(found, game) == 0,
          "the command line names the folder of the game");
    snprintf(quoted, sizeof(quoted), " \"%s\" save.gps", spaced);
    check(game_folder_from_command_line(quoted, found, sizeof(found)) && _stricmp(found, spaced) == 0,
          "quotes around a path with spaces are allowed and the rest of the line is ignored");
    check(!game_folder_from_command_line(spaced, found, sizeof(found)),
          "an unquoted path with spaces ends at the space and is not the folder");
    snprintf(exe, sizeof(exe), "%s\\GPM2.EXE", game);
    check(game_folder_from_command_line(exe, found, sizeof(found)) && _stricmp(found, game) == 0,
          "the command line names GPM2.EXE and finds the folder that holds it");
    snprintf(exe, sizeof(exe), "%s\\gpm2.exe", game);
    check(game_folder_from_command_line(exe, found, sizeof(found)) && _stricmp(found, game) == 0,
          "the name of GPM2.EXE counts in any case");
    snprintf(exe, sizeof(exe), "%s\\", game);
    check(game_folder_from_command_line(exe, found, sizeof(found)) && _stricmp(found, game) == 0,
          "a folder path with a trailing separator is the same folder");
    check(!game_folder_from_command_line("save.gps", found, sizeof(found))
              && !game_folder_from_command_line("", found, sizeof(found))
              && !game_folder_from_command_line("   ", found, sizeof(found))
              && !game_folder_from_command_line(NULL, found, sizeof(found)),
          "what is not a path to the game stays the save to load");
    check(!game_folder_from_command_line(base, found, sizeof(found)),
          "a folder without GPM2.EXE is not the game folder");
    check(!game_folder_from_command_line(other, found, sizeof(found)),
          "a file that is not called GPM2.EXE is not the game folder");
    snprintf(quoted, sizeof(quoted), "%s\\missing\\GPM2.EXE", base);
    check(!game_folder_from_command_line(quoted, found, sizeof(found)),
          "a path that does not exist is not the game folder");
    check(!game_folder_from_command_line(game, tiny, sizeof(tiny)),
          "a folder name that does not fit is not used");
    snprintf(exe, sizeof(exe), "%s\\GPM2.EXE", game);
    check(!game_folder_from_command_line(exe, tiny, sizeof(tiny)),
          "a GPM2.EXE path whose folder does not fit is not used");
    check(named_game_folder("C:\\GPM2.EXE", found, sizeof(found)) && strcmp(found, "C:\\") == 0
              && named_game_folder("C:/GPM2.EXE", found, sizeof(found)) && strcmp(found, "C:/") == 0,
          "GPM2.EXE at the root of a drive names the root with its separator, not the folder on it");
    check(!named_game_folder("C:\\GPM2.EXE", found, 3), "a drive root that does not fit is not used");

    snprintf(exe, sizeof(exe), "%s\\GPM2.EXE", game);
    DeleteFileA(exe);
    DeleteFileA(other);
    snprintf(exe, sizeof(exe), "%s\\GPM2.EXE", spaced);
    DeleteFileA(exe);
    RemoveDirectoryA(bad_exe);
    RemoveDirectoryA(bad);
    RemoveDirectoryA(spaced);
    RemoveDirectoryA(game);
    RemoveDirectoryA(base);
}

/* Network games: three players in one program, called the way the game does it, by the place in the table. */
#define RELEASE(play) ((ULONG(WINAPI *)(void *))(*(void ***)(play))[2])(play)
#define CREATE_PLAYER(play, id, name) \
    ((HRESULT(WINAPI *)(void *, int *, void *, void *, void *, int, int))(*(void ***)(play))[6])(play, id, name, 0, 0, 0, 0)
#define LIST_SESSIONS(play, call) \
    ((HRESULT(WINAPI *)(void *, void *, int, void *, void *, int))(*(void ***)(play))[13])(play, NULL, 0, call, NULL, 0)
#define PLAYER_NAME(play, id, name, size) \
    ((HRESULT(WINAPI *)(void *, int, void *, int *))(*(void ***)(play))[21])(play, id, name, size)
#define SESSION(play, session, size) ((HRESULT(WINAPI *)(void *, void *, int *))(*(void ***)(play))[22])(play, session, size)
#define OPEN(play, session, flags) ((HRESULT(WINAPI *)(void *, void *, int))(*(void ***)(play))[24])(play, session, flags)
#define RECEIVE(play, from, to, data, size) \
    ((HRESULT(WINAPI *)(void *, int *, int *, int, void *, int *))(*(void ***)(play))[25])(play, from, to, 1, data, size)
#define SEND(play, from, to, data, size) \
    ((HRESULT(WINAPI *)(void *, int, int, int, const void *, int))(*(void ***)(play))[26])(play, from, to, 1, data, size)

static int found_session[20], sessions_found;
static char found_name[64];

static BOOL CALLBACK note_session(const int *session, int *timeout, int flags, void *context)
{
    if ((flags & 1) == 0) {
        memcpy(found_session + 2, session + 2, 16);
        found_session[0] = 80;
        strcpy(found_name, (char *)session[12]);
        sessions_found++;
    }
    return TRUE;
}

static BOOL CALLBACK note_service(const void *id, const char *name, DWORD major, DWORD minor, void *context)
{
    strcpy(context, name);
    return TRUE;
}

/* The next message within two seconds; returns its size, or -1. */
static int next_message(void *play, int *from, void *data)
{
    int tries, size, to;

    for (tries = 0; tries < 200; tries++) {
        size = 25000;
        if (RECEIVE(play, from, &to, data, &size) == S_OK) {
            return size;
        }
        Sleep(10);
    }
    return -1;
}

static void check_network(void)
{
    static int event[7000], large[6000];
    void *host, *first, *second;
    int session[20] = {80, 0x44}, name[4] = {16}, id = 0, first_id = 0, second_id = 0, from, size, i;
    int nobody[20] = {80, 0, 0x0100007F, 0x54BA}; /* 127.0.0.1, port 47700 */
    DWORD start;
    char text[80] = "";

    WritePrivateProfileStringA("network", "port", "47699", settings_file()); /* not that of a game somebody plays */
    set_option(OPTION_NETWORK, 0);
    load_options();
    DirectPlayEnumerateA_0053a048(note_service, text);
    check(text[0] == 0 && DirectPlayCreate(NULL, &host, NULL) != S_OK, "without the option there is no network");
    set_option(OPTION_NETWORK, 1);
    load_options();
    DirectPlayEnumerateA_0053a048(note_service, text);
    check(strstr(text, "TCP") != NULL, "one kind of connection");
    if (DirectPlayCreate(NULL, &host, NULL) != S_OK || DirectPlayCreate(NULL, &first, NULL) != S_OK
        || DirectPlayCreate(NULL, &second, NULL) != S_OK) {
        check(0, "a network game can be made");
        return;
    }
    start = GetTickCount();
    check(OPEN(first, nobody, 1) != S_OK && GetTickCount() - start < 4000, "a computer without a game is noticed in time");
    session[12] = (int)"GPM2 on Test";
    check(OPEN(host, session, 2) == S_OK, "a game can be hosted");
    name[2] = (int)"Host";
    CREATE_PLAYER(host, &id, name);
    LIST_SESSIONS(first, note_session);
    check(sessions_found == 1 && strcmp(found_name, "GPM2 on Test") == 0, "it is found once, with its name");
    check(OPEN(first, found_session, 1) == S_OK && OPEN(second, found_session, 1) == S_OK, "two others join it");
    name[2] = (int)"Anna";
    CREATE_PLAYER(first, &first_id, name);
    size = next_message(host, &from, event);
    check(size > 0 && from == 0 && event[0] == 3 && event[2] == first_id && strcmp((char *)event[8], "Anna") == 0,
          "the host hears who came");
    name[2] = (int)"A name that is much longer than twenty letters";
    CREATE_PLAYER(second, &second_id, name);
    size = next_message(host, &from, event);
    check(event[2] == second_id && strlen((char *)event[8]) == 19, "a long name is cut, because the game keeps 20 letters");
    size = 80;
    check(PLAYER_NAME(host, first_id, event, &size) == S_OK && strcmp((char *)event[2], "Anna") == 0, "names can be asked for");
    size = 0;
    check(SESSION(second, NULL, &size) == (HRESULT)0x8877001E && size > 80 && SESSION(second, event, &size) == S_OK
              && strcmp((char *)event[12], "GPM2 on Test") == 0, "a guest knows the name of the game");

    check(SEND(host, id, first_id, "hello", 6) == S_OK && next_message(first, &from, event) == 6 && from == id
              && strcmp((char *)event, "hello") == 0, "the host talks to a guest");
    SEND(first, first_id, second_id, "psst", 5);
    check(next_message(second, &from, event) == 5 && from == first_id, "one guest talks to the other");
    SEND(second, second_id, 0, "all", 4);
    check(next_message(host, &from, event) == 4 && from == second_id && next_message(first, &from, event) == 4
              && from == second_id, "a guest talks to everybody");
    size = 25000;
    check(RECEIVE(second, &from, &i, event, &size) == (HRESULT)0x887700BE, "and does not hear itself");

    for (i = 0; i < 6000; i++) {
        large[i] = i * 7919;
    }
    network_test_no_memory(1);
    check(SEND(host, id, first_id, large, 24000) != S_OK, "a message that finds no memory is reported");
    check(SEND(host, id, 0, large, 24000) != S_OK, "one to everybody as well");
    network_test_no_memory(0);
    SEND(host, id, 0, "still here", 11);
    check(next_message(first, &from, event) == 11 && strcmp((char *)event, "still here") == 0
              && next_message(second, &from, event) == 11, "and what is sent after it arrives whole");
    for (i = 0; i < 200; i++) {
        large[0] = i;
        SEND(host, id, first_id, large, 24000);
    }
    for (i = 0; i < 200; i++) {
        size = next_message(first, &from, event);
        if (size != 24000 || event[0] != i || memcmp(event + 1, large + 1, 23996) != 0) {
            break;
        }
    }
    check(i == 200, "4.8 megabytes, as a saved game would be, arrive whole and in order");
    check(SEND(host, id, first_id, large, 24001) != S_OK, "a message that the game could not take is refused");

    RELEASE(first);
    check(next_message(host, &from, event) > 0 && event[0] == 5 && event[2] == first_id, "the host notices that a guest left");
    RELEASE(host);
    check(next_message(second, &from, event) > 0 && event[0] == 5 && next_message(second, &from, event) > 0
              && event[0] == 0x31, "and a guest that the host left");
    check(SEND(second, second_id, id, "?", 2) != S_OK, "then nothing can be sent");
    RELEASE(second);
}

static void check_paint(void)
{
    /* 4 by 3, as a picture of a car has transparent places */
    static const unsigned char picture[12] = {1, 0, 2, 3, 0, 0, 4, 5, 0, 6, 0, 7};
    static const unsigned char corner[4] = {1, 2, 3, 4};
    static const unsigned char changed[12] = {9, 0, 2, 3, 0, 0, 4, 5, 0, 6, 0, 7};
    unsigned char *bits = calloc(PAINT_WIDTH * PAINT_HEIGHT, 1);
    unsigned char *other = calloc(PAINT_WIDTH * PAINT_HEIGHT, 1);
    unsigned int table[256], second[256], *target = malloc(PAINT_WIDTH * PAINT_HEIGHT * sizeof(*target));
    int context, again, i, row, col;

    if (bits == NULL || other == NULL || target == NULL) {
        check(0, "the paint test has memory");
        return;
    }
    for (i = 0; i < 256; i++) {
        table[i] = 0x01000000u * i;
        second[i] = 0x00010000u * i;
    }
    /* the framebuffer holds what the picture drew, the way draw_picture leaves it */
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 4; col++) {
            if (picture[row * 4 + col] != 0) {
                bits[(20 + row) * PAINT_WIDTH + 10 + col] = picture[row * 4 + col];
            }
        }
    }
#define SHOW() paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 10, 20, 4, 3, 10, 20, 4, 3)
#define AT(x, y) target[(y) * PAINT_WIDTH + (x)]
#define REFILL()                                                                                                       \
    for (i = 0; i < PAINT_WIDTH * PAINT_HEIGHT; i++) {                                                                 \
        target[i] = 0xdeadbeefu;                                                                                       \
    }
    REFILL();
    check(paint_any() == 0 && !paint_has(bits), "nothing is painted to begin with");
    check(paint_open(bits) && paint_any() == 1 && !paint_has(bits), "a framebuffer is watched, and that paints nothing");
    paint_mark(bits, 10, 20, 4, 3, 200, picture, 4);
    check(!paint_has(bits) && SHOW() == 0, "a table that was not opened paints nothing");
    context = paint_context_open(table);
    check(context > 0, "a table of colours is a context");
    check(SHOW() == 0 && AT(10, 20) == 0xdeadbeefu, "nothing is shown while nothing is marked");
    paint_mark(bits, 10, 20, 4, 3, context, picture, 4);
    check(paint_has(bits) && SHOW() == 7, "the seven pixels of the picture are painted");
    check(AT(10, 20) == 0x01000000u && AT(12, 20) == 0x02000000u && AT(13, 20) == 0x03000000u && AT(10, 21) == 0xdeadbeefu
              && AT(11, 21) == 0xdeadbeefu && AT(12, 21) == 0x04000000u && AT(13, 21) == 0x05000000u
              && AT(10, 22) == 0xdeadbeefu && AT(11, 22) == 0x06000000u && AT(12, 22) == 0xdeadbeefu
              && AT(13, 22) == 0x07000000u && AT(9, 20) == 0xdeadbeefu,
          "each gets the colour of its own byte, and the transparent places keep what was there");

    bits[20 * PAINT_WIDTH + 10] = 9; /* something else draws there */
    REFILL();
    check(SHOW() == 6 && AT(10, 20) == 0xdeadbeefu && AT(12, 20) == 0x02000000u, "a pixel that was drawn over is not painted");
    bits[20 * PAINT_WIDTH + 10] = 1;
    paint_context_set(context, second);
    check(SHOW() == 7 && AT(10, 20) == 0x00010000u && AT(13, 22) == 0x00070000u, "new colours reach the pixels that are marked");
    paint_context_set(context, table);
    again = paint_context_open(second);
    check(again > 0 && again != context, "a second table is a second context");
    paint_mark(bits, 12, 21, 2, 1, again, picture + 6, 4);
    check(SHOW() == 7 && AT(12, 21) == 0x00040000u && AT(13, 21) == 0x00050000u && AT(10, 20) == 0x01000000u,
          "a second table takes over the pixels that it draws");
    paint_mark(bits, 12, 21, 2, 1, context, picture + 6, 4);

    paint_save(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    paint_clear(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    check(!paint_has(bits) && SHOW() == 0, "clearing takes the paint away");
    paint_restore(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    check(paint_has(bits) && SHOW() == 7 && AT(12, 20) == 0x02000000u, "what was saved with the screen comes back with it");
    paint_save(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    paint_clear(bits, 10, 20, 4, 3);
    paint_restore(bits, 10, 20, 4, 3);
    check(paint_has(bits) && SHOW() == 7 && AT(13, 22) == 0x07000000u, "a part of the screen brings its own paint back");

    paint_save_area(bits, 10, 20, 4, 3);
    paint_clear(bits, 10, 20, 4, 3);
    check(!paint_has(bits), "an area is cleared");
    paint_restore_area(bits, 10, 20, 4, 3);
    check(paint_has(bits) && SHOW() == 7 && AT(11, 22) == 0x06000000u, "and the area brings its paint back");
    paint_discard_area(bits);
    paint_restore_area(bits, 10, 20, 4, 3);
    check(!paint_has(bits), "a discarded area brings none");
    paint_mark(bits, 10, 20, 4, 3, context, picture, 4);

    /* An area that is put back where a part of it lies outside the screen brings the part that is on it. */
    paint_save_area(bits, 10, 20, 4, 3);
    paint_clear(bits, 10, 20, 4, 3);
    bits[19 * PAINT_WIDTH + 0] = 2;
    bits[19 * PAINT_WIDTH + 1] = 3;
    bits[20 * PAINT_WIDTH + 0] = 4;
    bits[20 * PAINT_WIDTH + 1] = 5;
    bits[21 * PAINT_WIDTH + 1] = 7;
    paint_restore_area(bits, -2, 19, 4, 3);
    REFILL();
    check(paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 0, 19, 2, 3, 0, 19, 2, 3) == 5 && AT(0, 19) == 0x02000000u
              && AT(1, 19) == 0x03000000u && AT(0, 20) == 0x04000000u && AT(1, 20) == 0x05000000u
              && AT(1, 21) == 0x07000000u && AT(0, 21) == 0xdeadbeefu,
          "an area put back with a part outside the screen at the left brings the part that is on it");
    paint_clear(bits, 0, 19, 2, 3);
    bits[12] = 4;
    bits[13] = 5;
    bits[PAINT_WIDTH + 11] = 6;
    bits[PAINT_WIDTH + 13] = 7;
    paint_restore_area(bits, 10, -1, 4, 3);
    REFILL();
    check(paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 10, 0, 4, 2, 10, 0, 4, 2) == 4 && AT(12, 0) == 0x04000000u
              && AT(13, 0) == 0x05000000u && AT(11, 1) == 0x06000000u && AT(13, 1) == 0x07000000u
              && AT(10, 1) == 0xdeadbeefu && AT(12, 1) == 0xdeadbeefu,
          "and with a part above it as well");
    paint_clear(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    bits[19 * PAINT_WIDTH + 0] = bits[19 * PAINT_WIDTH + 1] = bits[20 * PAINT_WIDTH + 0] = bits[20 * PAINT_WIDTH + 1] = 0;
    bits[21 * PAINT_WIDTH + 1] = bits[12] = bits[13] = bits[PAINT_WIDTH + 11] = bits[PAINT_WIDTH + 13] = 0;
    paint_mark(bits, 10, 20, 4, 3, context, picture, 4);

    /* The same table paints a pixel again before the screen comes back: what comes back is what was saved. */
    paint_save(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    bits[20 * PAINT_WIDTH + 10] = 9;
    paint_mark(bits, 10, 20, 4, 3, context, changed, 4);
    bits[20 * PAINT_WIDTH + 10] = 1;
    paint_restore(bits, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    REFILL();
    check(SHOW() == 7 && AT(10, 20) == 0x01000000u,
          "a pixel that its own table painted again in between is painted as it was saved");

    /* A rectangle in one colour of a table, as the editor fills its palette. */
    paint_fill(bits, 20, 30, 3, 2, context, 5);
    REFILL();
    check(paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 20, 30, 3, 2, 20, 30, 3, 2) == 6
              && AT(20, 30) == 0x05000000u && AT(22, 31) == 0x05000000u,
          "a rectangle in one colour of a table is painted with it");
    paint_fill(bits, 20, 30, 3, 2, 250, 5);
    paint_fill(bits, 20, 30, 3, 2, 0, 5);
    check(paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 20, 30, 3, 2, 20, 30, 3, 2) == 6,
          "and a table that is not open paints nothing over it");
    paint_clear(bits, 20, 30, 3, 2);

    REFILL();
    check(paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 10, 20, 8, 6, 10, 20, 4, 3) == 28 && AT(10, 20) == 0x01000000u
              && AT(11, 21) == 0x01000000u && AT(14, 20) == 0x02000000u && AT(16, 21) == 0x03000000u
              && AT(15, 23) == 0x04000000u && AT(17, 22) == 0x05000000u && AT(12, 25) == 0x06000000u
              && AT(17, 25) == 0x07000000u && AT(12, 20) == 0xdeadbeefu && AT(10, 22) == 0xdeadbeefu,
          "a picture that is shown twice as large is painted twice as large");
    REFILL();
    check(paint_present(bits, target, 12, 24, 10, 22, 4, 3, 10, 20, 4, 3) == 1 && target[22 * 12 + 10] == 0x01000000u
              && target[22 * 12 + 11] == 0xdeadbeefu && target[23 * 12 + 10] == 0xdeadbeefu,
          "on a smaller surface only the part that fits is painted");

    paint_mark(bits, 10, 20, 4, 3, 0, picture, 4);
    check(!paint_has(bits), "another picture over it takes the paint away where it draws");
    paint_mark(bits, PAINT_WIDTH - 2, PAINT_HEIGHT - 2, 4, 3, context, corner, 2);
    paint_mark(bits, -1, -1, 2, 2, context, corner, 2);
    check(paint_has(bits)
              && paint_present(bits, target, PAINT_WIDTH, PAINT_HEIGHT, 0, 0, PAINT_WIDTH, PAINT_HEIGHT, 0, 0, PAINT_WIDTH,
                               PAINT_HEIGHT) == 5
              && AT(PAINT_WIDTH - 2, PAINT_HEIGHT - 2) == 0x01000000u && AT(PAINT_WIDTH - 1, PAINT_HEIGHT - 1) == 0x04000000u
              && AT(0, 0) == 0x04000000u,
          "a picture that hangs over the edge is painted as far as the framebuffer goes");

    check(paint_open(other) && paint_any() == 2 && paint_open(bits) == 1 && paint_any() == 2, "two framebuffers, one of them twice");
    paint_mark(other, 0, 0, 4, 3, context, picture, 4);
    paint_restore(other, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    check(!paint_has(other) && paint_has(bits), "a screen that was saved before anything was painted comes back unpainted");
    paint_mark(other, 0, 0, 4, 3, context, picture, 4);
    paint_close(other);
    check(paint_any() == 1 && paint_has(bits), "closing a framebuffer leaves the other");
    /* A surface of another size whose rows are longer than it is wide, as the picture of a movie is: every pixel
     * that a picture drew into it gets the table that is given for it. */
    {
        unsigned char movie[12 * 20], owners[12 * 20], part_owners[16];
        int painted, wrong = 0;

        for (i = 0; i < 12 * 20; i++) {
            movie[i] = (unsigned char)(i % 7 + 1);
        }
        memset(owners, 0, sizeof(owners));
        owners[2 * 12 + 3] = (unsigned char)context;
        owners[2 * 12 + 4] = (unsigned char)again;
        owners[19 * 12 + 9] = (unsigned char)context;
        owners[19 * 12 + 10] = (unsigned char)context; /* beside the surface */
        owners[0] = 200;                               /* a table that is not open */
        check(!paint_open_size(NULL, 10, 20) && !paint_open_size(movie, 0, 20) && !paint_open_size(movie, 10, 0)
                  && paint_open_size(movie, 10, 20) && paint_any() == 2 && !paint_has(movie),
              "a surface of another size is watched, and nothing of it is painted");
        paint_drawn_by(movie, 0, 0, 10, 20, owners, movie, 12);
        REFILL();
        painted = paint_present(movie, target, PAINT_WIDTH, PAINT_HEIGHT, 0, 0, 10, 20, 0, 0, 10, 20);
        for (row = 0; row < 20; row++) {
            for (col = 0; col < 10; col++) {
                int at = row * 12 + col;
                unsigned int expected = 0xdeadbeefu;

                if (at == 2 * 12 + 3 || at == 19 * 12 + 9) {
                    expected = table[movie[at]];
                }
                else if (at == 2 * 12 + 4) {
                    expected = second[movie[at]];
                }
                if (target[row * PAINT_WIDTH + col] != expected) {
                    wrong++;
                }
            }
        }
        check(paint_has(movie) && painted == 3 && wrong == 0,
              "each pixel of it is painted with the table that was given for it, and no other pixel is");
        movie[2 * 10 + 3] = 5; /* something else draws there, in the place of the surface */
        REFILL();
        check(paint_present(movie, target, PAINT_WIDTH, PAINT_HEIGHT, 0, 0, 10, 20, 0, 0, 10, 20) == 2,
              "a pixel of it that was drawn over is not painted");
        movie[2 * 10 + 3] = 7;
        for (i = 0; i < 16; i++) {
            part_owners[i] = (unsigned char)(i % 2 ? again : context);
        }
        paint_drawn_by(movie, 8, 18, 4, 4, part_owners, movie + 18 * 12 + 8, 12);
        REFILL();
        painted = paint_present(movie, target, PAINT_WIDTH, PAINT_HEIGHT, 8, 18, 2, 2, 8, 18, 2, 2);
        check(painted == 4 && AT(8, 18) == 0x01000000u && AT(9, 18) == 0x00020000u && AT(8, 19) == 0x06000000u
                  && AT(9, 19) == 0x00070000u,
              "a picture that hangs over the edge of it is painted as far as the surface goes");
        memset(owners, 0, sizeof(owners));
        paint_drawn_by(movie, 0, 0, 10, 20, owners, movie, 12);
        check(!paint_has(movie), "and a picture without a table takes the paint away");
        paint_close(movie);
        check(paint_any() == 1 && paint_has(bits), "closing it leaves the framebuffer");
    }
    paint_context_close(context);
    paint_context_close(again);
    check(SHOW() == 0, "a closed context paints nothing");
    paint_close(bits);
    check(paint_any() == 0, "and nothing is watched any more");
#undef SHOW
#undef AT
#undef REFILL
    free(bits);
    free(other);
    free(target);
}

static void check_pace(void)
{
    static const int times[] = {25, 16, 31, 100, 47, 0, 15, 16};
    int rest = 0, steps = 0, milliseconds = 0, i;

    for (i = 0; i < 8000; i++) {
        steps += race_steps_due(times[i % 8], 13, &rest);
        milliseconds += times[i % 8];
    }
    check(steps == milliseconds * 13 / 100, "however often the timer rings, the race makes the same steps in the same time");
    race_pace_rest = 5;
    race_pace_start(70000);
    check(race_pace_rest == 0 && race_pace_elapsed(70016) == 16 && race_pace_elapsed(70041) == 25,
          "after a pause the race goes on with the time since then");
    rest = 0;
    check(race_steps_due(60000, 13, &rest) == 13, "a race that stood still does not catch up");
    check((race_speed_for(1) - 3) >> 1 == 1 && (race_speed_for(33) - 3) >> 1 == 33 && race_speed_for(1000) <= 255,
          "race_step gets the wanted steps from its one byte");
}

static int wanted_keys[4], keys_pressed, question_was_modal;

/* Plays the player while a question waits: presses the next key in its window. */
static void CALLBACK press_in_question(HWND window, UINT message, UINT_PTR id, DWORD now)
{
    HWND question = own_window("gpm2x question");

    (void)window;
    (void)message;
    (void)id;
    (void)now;
    if (question != NULL && keys_pressed < 4 && wanted_keys[keys_pressed] != 0) {
        question_was_modal = !IsWindowEnabled(view_main_window());
        SendMessageA(question, WM_KEYDOWN, wanted_keys[keys_pressed++], 1);
    }
}

static int ask(UINT flags, int key, int second_key)
{
    UINT_PTR timer = SetTimer(NULL, 0, 10, press_in_question);
    int answer;

    wanted_keys[0] = key;
    wanted_keys[1] = second_key;
    keys_pressed = question_was_modal = 0;
    answer = message_MessageBoxA(NULL, "Do you still want to test?", "Chief Mechanic", flags);
    KillTimer(NULL, timer);
    return answer;
}

/* Notices go by themselves and never stop the game; questions wait for an answer, as MessageBox did. */
/* Dialogs --------------------------------------------------------------------------------------------------------- */

static int file_step;
static char typed_name[60];
static int dialog_was_drawn, files_listed, asked_to_replace, page_was_modal;

/* Answers the list of files: types a name or takes the first file, then presses the button. */
static VOID CALLBACK answer_files(HWND unused, UINT message, UINT_PTR timer, DWORD time)
{
    HWND question = own_window("gpm2x question"), dialog = own_window("#32770");

    if (question != NULL) {
        asked_to_replace++;
        PostMessageA(question, WM_KEYDOWN, file_step == 2 ? VK_ESCAPE : VK_RETURN, 0);
        file_step = 3;
        return;
    }
    if (dialog == NULL || !IsWindowVisible(dialog)) {
        return;
    }
    if (file_step == 3) {
        PostMessageA(dialog, WM_COMMAND, IDCANCEL, 0);
        return;
    }
    dialog_was_drawn = dialog_is_drawn(dialog);
    files_listed = (int)SendDlgItemMessageA(dialog, FILE_LIST, LB_GETCOUNT, 0, 0);
    if (typed_name[0] != 0) {
        SetDlgItemTextA(dialog, FILE_NAME, typed_name);
    }
    PostMessageA(dialog, WM_COMMAND, IDOK, 0);
}

static int choose(HWND owner, int is_save, const char *typed, int step, char *path, char *title)
{
    OPENFILENAMEA wanted = {0};
    UINT_PTR timer;
    int result;

    wanted.lStructSize = sizeof(wanted);
    wanted.hwndOwner = owner;
    wanted.lpstrFile = path;
    wanted.nMaxFile = MAX_PATH;
    wanted.lpstrFileTitle = title;
    wanted.nMaxFileTitle = 60;
    wanted.lpstrDefExt = "*.gps                 "; /* as set_file_filters gives it */
    snprintf(typed_name, sizeof(typed_name), "%s", typed);
    file_step = step;
    asked_to_replace = 0;
    timer = SetTimer(NULL, 0, 30, answer_files);
    result = is_save ? dialog_GetSaveFileNameA(&wanted) : dialog_GetOpenFileNameA(&wanted);
    KillTimer(NULL, timer);
    return result;
}

static int page_keys[8], page_key;

static VOID CALLBACK press_on_page(HWND unused, UINT message, UINT_PTR timer, DWORD time)
{
    HWND page = own_window("gpm2x settings");

    if (page != NULL && page_keys[page_key] != 0) {
        page_was_modal = !IsWindowEnabled(view_main_window());
        PostMessageA(page, WM_KEYDOWN, page_keys[page_key++], 0);
    }
}

static void check_dialogs(void)
{
    WNDCLASSA description = {0};
    char kept[MAX_PATH], folder[MAX_PATH], path[MAX_PATH], other[MAX_PATH], title[60];
    HWND window;
    HANDLE file;
    UINT_PTR timer;
    int scale;

    DeleteFileA(settings_file());
    load_options();
    description.lpfnWndProc = DefWindowProcA;
    description.lpszClassName = "dialogs test";
    description.hInstance = GetModuleHandleA(NULL);
    RegisterClassA(&description);
    window = CreateWindowExA(0, "dialogs test", "", WS_POPUP | WS_VISIBLE, 0, 0, 640, 460, NULL, NULL, description.hInstance, NULL);
    view_open(window, 0, 640, 460);
    SetForegroundWindow(window);
    GetCurrentDirectoryA(MAX_PATH, kept);
    CreateDirectoryA("dialogs_test", NULL);
    SetCurrentDirectoryA("dialogs_test");
    GetCurrentDirectoryA(MAX_PATH, folder);
    DeleteFileA("Monza.gps");
    file = CreateFileA("notes.txt", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    CloseHandle(file);

    strcpy(path, "*.gps");
    check(choose(window, 1, "Monza.GPS", 0, path, title) && dialog_was_drawn, "the list of files gives a name to save");
    snprintf(other, sizeof(other), "%s\\Monza.gps", folder);
    check(lstrcmpiA(path, other) == 0 && strcmp(title, "Monza.gps") == 0, "with its folder and one extension");
    check(IsWindowEnabled(window) && files_listed == 0, "other files are not in the list, and the game goes on");
    file = CreateFileA("Monza.gps", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    CloseHandle(file);
    strcpy(path, "*.gps");
    check(!choose(window, 1, "monza", 2, path, title) && asked_to_replace == 1 && strcmp(path, "*.gps") == 0,
          "a file is not replaced when the player says no");
    check(choose(window, 1, "monza", 1, path, title) && asked_to_replace == 1, "and replaced after a yes");
    strcpy(path, "*.gps");
    check(!choose(window, 1, "..\\monza", 2, path, title) && asked_to_replace == 1, "a name with a folder in it is refused");
    /* Older files on both sides of it in the alphabet */
    for (scale = 0; scale < 2; scale++) {
        FILETIME old = {0, 0x01B00000 + scale};

        file = CreateFileA(scale == 0 ? "Adelaide.gps" : "Suzuka.gps", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
        SetFileTime(file, NULL, NULL, &old);
        CloseHandle(file);
    }
    strcpy(path, "*.gps");
    check(choose(window, 0, "", 0, path, title) && files_listed == 3 && lstrcmpiA(path, other) == 0, "the list opens the newest file");
    DeleteFileA("Monza.gps");
    DeleteFileA("Adelaide.gps");
    DeleteFileA("Suzuka.gps");
    DeleteFileA("notes.txt");
    SetCurrentDirectoryA(kept);
    RemoveDirectoryA(folder);

    /* The options as a page of the game */
    check(settings_next_value(OPTION_MODERN_MESSAGES, 1) == 0 && settings_next_value(OPTION_MODERN_MESSAGES, -1) == 0,
          "a switch goes to its other side");
    scale = option_choices(OPTION_SCALE)[0].value;
    set_option(OPTION_SCALE, scale);
    check(settings_next_value(OPTION_SCALE, -1) == scale && settings_next_value(OPTION_SCALE, 1) == option_choices(OPTION_SCALE)[1].value,
          "a row of choices ends at its first");
    page_keys[0] = VK_RIGHT;
    page_keys[1] = VK_LEFT;
    page_keys[2] = VK_RIGHT;
    page_keys[3] = VK_ESCAPE;
    timer = SetTimer(NULL, 0, 30, press_on_page);
    check(show_settings_page(window) && page_was_modal, "the page of options opens, and the game waits");
    KillTimer(NULL, timer);
    check(IsWindowEnabled(window) && chosen_option(OPTION_SCALE) == option_choices(OPTION_SCALE)[1].value, "its keys change an option");
    set_option(OPTION_MODERN_MESSAGES, 0);
    check(!show_settings_page(window), "with the option off, the page of Windows stays");
    SetWindowLongA(window, GWL_WNDPROC, (LONG)(LONG_PTR)view_main_proc);
    DestroyWindow(window);
    DeleteFileA(settings_file());
}

static void check_messages(void)
{
    WNDCLASSA description = {0};
    HWND window;
    char text[20];
    int i, count;

    DeleteFileA(settings_file());
    load_options();
    check(message_notice("Too early", "FIA") == 0, "without a window of the game, a message is shown as in the original");
    description.lpfnWndProc = DefWindowProcA;
    description.lpszClassName = "messages test";
    description.hInstance = GetModuleHandleA(NULL);
    RegisterClassA(&description);
    window = CreateWindowExA(0, "messages test", "", WS_POPUP | WS_VISIBLE, 0, 0, 640, 460, NULL, NULL, description.hInstance, NULL);
    view_open(window, 0, 640, 460);
    SetForegroundWindow(window);

    set_option(OPTION_MODERN_MESSAGES, 0);
    check(message_notice("Off", "FIA") == 0 && !message_is_drawn(NULL, MB_YESNO), "the option turns the new messages off");
    set_option(OPTION_MODERN_MESSAGES, 1);
    check(!message_is_drawn(NULL, MB_ABORTRETRYIGNORE), "a question with other buttons is left to Windows");

    check(message_notice("Save Successful!", "Save") && message_notice("Save Successful!", "Save")
              && message_test_notices(&count) == 1 && count == 0, "the same message twice is one notice");
    check(IsWindowEnabled(window) && GetActiveWindow() == window, "a notice leaves the game its keys and its mouse");
    for (i = 0; i < 5; i++) {
        snprintf(text, sizeof(text), "Message %d", i);
        message_notice(text, "FIA");
    }
    check(message_test_notices(&count) == 4 && count == 2, "four notices are shown, and the others wait");
    message_test_pass_time(message_reading_time("Save Successful!"));
    message_test_pass_time(1);
    check(message_test_notices(&count) == 2 && count == 0, "when they go, the others come");
    message_test_pass_time(message_reading_time("Message 4"));
    check(message_test_notices(&count) == 0, "in the end none is left");
    check(message_reading_time("No.") >= 4000
              && message_reading_time("A much longer message, which takes more time to read than the others.")
                     > message_reading_time("No."), "a longer text stays longer");

    check(ask(MB_YESNO, VK_RETURN, 0) == IDYES && question_was_modal, "Enter takes the first answer; the game waits");
    check(IsWindowEnabled(window) && own_window("gpm2x question") == NULL, "after the answer the game goes on");
    check(ask(MB_YESNO, VK_ESCAPE, 0) == IDNO, "Escape means No");
    check(ask(MB_OKCANCEL | MB_ICONEXCLAMATION, VK_ESCAPE, 0) == IDCANCEL, "Escape means Cancel");
    check(ask(MB_YESNO, 'N', 0) == IDNO, "the first letter of an answer chooses it");
    check(ask(MB_OKCANCEL, VK_TAB, VK_RETURN) == IDCANCEL, "Tab goes to the other answer");
    check(ask(MB_YESNO | MB_DEFBUTTON2, VK_RETURN, 0) == IDNO, "the game can choose the second answer first");
    check(ask(MB_RETRYCANCEL, VK_RETURN, 0) == IDRETRY && ask(MB_OK, VK_ESCAPE, 0) == IDOK, "the other kinds of question");
    message_notice("Behind a closing window", "FIA");
    SetWindowLongA(window, GWL_WNDPROC, (LONG)(LONG_PTR)view_main_proc);
    DestroyWindow(window);
    message_test_pass_time(1);
    check(message_test_notices(&count) == 0, "notices go with the window of the game");
    DeleteFileA(settings_file());
}

int main(int count, char **arguments)
{
    struct { BITMAPINFOHEADER header; RGBQUAD colours[256]; } info = {0};
    RGBQUAD colour = {30, 20, 10, 0};
    unsigned char *bits = NULL;
    HBITMAP bitmap;
    HDC dc;

    if (count > 1) { /* a test of its own in CMakeLists.txt, because it takes long */
        DeleteFileA(settings_file());
        load_options();
        check_small_pictures(strcmp(arguments[1], "smooth") == 0);
        DeleteFileA(settings_file());
        return failures != 0;
    }
    check_options();
    check_folder();
    check_view();
    check_hud();
    check_hud_parts();
    check_text_size();
    check_shadow_origin();
    check_caret();
    check_icons();
    check_messages();
    check_dialogs();
    check_overlay();
    check_mixer();
    check_paint();
    check_pace();
    check_image_files();
    check_mods();
    check_network();
    check_sort();
    check_colours();
    check(block_checksum(9, 0, (const unsigned char *)"123456789") == 0x31C3, "the packet check is the one of XMODEM");
    check(block_checksum(0, 0x1234, NULL) == 0x1234, "no data leaves the packet check alone");

    check(WinGRecommendDIBFormat((BITMAPINFO *)&info) && info.header.biBitCount == 8, "pictures have 256 colours");
    info.header.biWidth = 640;
    info.header.biHeight = -480;
    dc = WinGCreateDC();
    bitmap = WinGCreateBitmap(dc, (BITMAPINFO *)&info, (void **)&bits);
    check(bitmap != NULL && bits != NULL, "a picture has memory that the game can draw into");
    if (bitmap == NULL || bits == NULL) {
        return 1;
    }
    check(WinGGetDIBPointer(bitmap, NULL) == bits, "that memory is found again from the picture");
    SelectObject(dc, bitmap);
    check(WinGSetDIBColorTable(dc, 7, 1, &colour) == 1, "a colour can be changed");
    bits[640 * 2 + 5] = 7;
    GdiFlush();
    check(GetPixel(dc, 5, 2) == RGB(10, 20, 30), "a byte in memory is a pixel of that colour, counted from the top");
    DeleteFileA(settings_file());
    return failures != 0;
}
