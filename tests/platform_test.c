/* The platform layer without the game: the packet check, drawing through WinG, options, window sizes, the mixer, and how
 * many steps the race makes.
 */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "../src/port/race_pace.h"
#include "audio.h"
#include "options.h"
#include "view.h"

int __fastcall block_checksum(int count, int start, const unsigned char *data);
HDC WINAPI WinGCreateDC(void);
BOOL WINAPI WinGRecommendDIBFormat(BITMAPINFO *info);
HBITMAP WINAPI WinGCreateBitmap(HDC dc, const BITMAPINFO *info, void **bits);
void *WINAPI WinGGetDIBPointer(HBITMAP bitmap, BITMAPINFO *info);
UINT WINAPI WinGSetDIBColorTable(HDC dc, UINT start, UINT count, const RGBQUAD *colours);

void __cdecl qsort(void *start, size_t count, size_t width, int(__cdecl *compare)(const void *, const void *));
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

    check(option(OPTION_SMOOTH_RACE) == 0 && option(OPTION_SCALE) == 100 && option(OPTION_AUTOSAVE) == 0,
          "before the options are read, everything is as in the original");
    GetTempPathA(sizeof(name) - 20, name);
    strcat(name, "gpm2x_test.ini");
    DeleteFileA(name);
    SetEnvironmentVariableA("GPM2X_INI", name);
    load_options();
    check(strcmp(settings_file(), name) == 0, "GPM2X_INI names the file");
    check(option(OPTION_SMOOTH_RACE) == 1 && option(OPTION_AUTOSAVE) == 3, "without the file, the options have their defaults");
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
    set_option(OPTION_ORIGINAL, 1);
    check(option(OPTION_SCALE) == 100 && option(OPTION_MIXER) == 0 && option(OPTION_NETWORK) == 0
              && option(OPTION_ORIGINAL) == 1, "original=1 turns everything off");
    set_option(OPTION_ORIGINAL, 0);
    set_option(OPTION_MUSIC_VOLUME, 100);
    DeleteFileA(name);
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

static void check_pace(void)
{
    static const int times[] = {25, 16, 31, 100, 47, 0, 15, 16};
    int rest = 0, steps = 0, milliseconds = 0, i;

    for (i = 0; i < 8000; i++) {
        steps += race_steps_due(times[i % 8], 13, &rest);
        milliseconds += times[i % 8];
    }
    check(steps == milliseconds * 13 / 100, "however often the timer rings, the race makes the same steps in the same time");
    rest = 0;
    check(race_steps_due(60000, 13, &rest) == 13, "a race that stood still does not catch up");
    check((race_speed_for(1) - 3) >> 1 == 1 && (race_speed_for(33) - 3) >> 1 == 33 && race_speed_for(1000) <= 255,
          "race_step gets the wanted steps from its one byte");
}

int main(void)
{
    struct { BITMAPINFOHEADER header; RGBQUAD colours[256]; } info = {0};
    RGBQUAD colour = {30, 20, 10, 0};
    unsigned char *bits = NULL;
    HBITMAP bitmap;
    HDC dc;

    check_options();
    check_view();
    check_mixer();
    check_pace();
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
