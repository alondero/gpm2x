/* The game with nobody at the mouse: it goes to the pages that a script names and saves a picture of each one, so that
 * a look at the pictures shows what a change of the modern interface did. tools/ui_tour.py starts it.
 *
 * One command on a line; # starts a comment:
 *   size W H          the inside of the window, in pixels
 *   wait MS
 *   shot NAME         NAME.png in the output folder; also complains about texts that did not fit
 *   press N           the button with this place on the page or panel
 *   ok                the button that Enter stands for
 *   value N           the one that stands for this
 *   front             leave the logos and the film for the front page
 *   go N              what icon_bar_choice does with it; 0 is the main page
 *   click X Y         in units of the design
 *   move X Y
 *   wheel LINES
 *   key N             a Windows key number, to the window in front
 *   set NAME VALUE    a number of the game: race_index, race_speed, cash
 *   film KIND CAR     what the television would show of a car in the race (coverage.h)
 *   until PAGE MS     wait until a page is open whose screen has this title, at most so long
 *   print             the pages and buttons that the game has open
 *   quit
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "../src/platform/folder.h"
#include "../src/platform/mods.h"
#include "../src/platform/options.h"
#include "../src/platform/original.h"
#include "../src/platform/view.h"
#include "../src/ui/game.h"
#include "coverage.h"
#include "../src/ui/stage.h"
#include "png_writer.h"

int WINAPI game_main(HINSTANCE instance, HINSTANCE previous_instance, LPSTR text, int show_command);
extern char game_settings[], game_settings_end[], game_settings_at_start[];
extern char currency_choice[], currency_choice_end[], currency_choice_at_start[];
extern unsigned char tag_player_picture[1280];
extern int main_window, page_draw, panel_draw, coverage_queue_length;
void show_tv_report_panel(void);
void show_main_page(void);
void show_career_options_page(void);
void cancel_delayed_call(void);

static FILE *script;
static const char *output;
static DWORD next_step, wait_until;
static char wanted[80];
static int problems;

static void save_picture(const char *name)
{
    char path[MAX_PATH];
    int width, height, i;
    const DWORD *bits;
    unsigned char *rgba;

    InvalidateRect((HWND)main_window, NULL, FALSE);
    UpdateWindow((HWND)main_window);
    bits = view_test_present_bits((HWND)main_window, &width, &height);
    if (bits == NULL || (rgba = malloc(width * height * 4)) == NULL) {
        printf("%s: no picture\n", name);
        return;
    }
    for (i = 0; i < width * height; i++) {
        rgba[4 * i] = (unsigned char)(bits[i] >> 16);
        rgba[4 * i + 1] = (unsigned char)(bits[i] >> 8);
        rgba[4 * i + 2] = (unsigned char)bits[i];
        rgba[4 * i + 3] = 255;
    }
    snprintf(path, sizeof(path), "%s\\%s.png", output, name);
    write_png_rgba(path, width, height, rgba);
    free(rgba);
    printf("%s %dx%d", name, width, height);
    for (i = 0; i < canvas_cut_texts(); i++) {
        printf("%s\"%s\"", i == 0 ? ", cut: " : ", ", canvas_cut_text(i));
        problems++;
    }
    printf("\n");
}

static void set_size(int width, int height)
{
    RECT client, frame;

    GetClientRect((HWND)main_window, &client);
    GetWindowRect((HWND)main_window, &frame);
    SetWindowPos((HWND)main_window, NULL, 0, 0, width + frame.right - frame.left - client.right,
                 height + frame.bottom - frame.top - client.bottom, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void send_mouse(UINT message, float x, float y)
{
    float scale = canvas_scale();

    SendMessageA((HWND)main_window, message, message == WM_LBUTTONDOWN ? MK_LBUTTON : 0,
                 MAKELPARAM((int)(x * scale), (int)(y * scale)));
}

static void show_film(int which)
{
    tv_events[0].kind = which / 100;
    tv_events[0].car = which % 100;
    tv_events[0].other_car = which / 100 == 6 ? 4 : -1;
    coverage_queue_length = 1;
    show_tv_report_panel();
}

static void open_place(int icon)
{
    if (icon == -2) {
        cancel_delayed_call(); /* of the logos */
        show_career_options_page();
    } else if (icon == 0) {
        show_main_page();
    } else {
        icon_bar_choice(icon);
    }
}

static void print_page(void)
{
    const struct screen *screen = stage_screen();
    unsigned int i;

    printf("page %p panel %p mode %d screen %s context %d, %u controls\n", (void *)page_draw, (void *)panel_draw, ui_mode,
           screen == NULL ? "none" : screen->title ? screen->title : "-", page_context, control_count);
    for (i = 0; i < control_count; i++) {
        const struct control *control = &page_controls[i];

        printf("  %u: type %d value %d at %d,%d to %d,%d flags %x key %x\n", i, control->type, control->value, control->left,
               control->top, control->right, control->bottom, control->flags, control->key);
    }
}

static int set_number(const char *name, int value)
{
    if (strcmp(name, "race_index") == 0) {
        race_index = (short)value;
    } else if (strcmp(name, "race_speed") == 0) {
        race_speed = (unsigned char)value;
    } else if (strcmp(name, "cash") == 0) {
        teams[player_team].cash = value;
    } else {
        return 0;
    }
    return 1;
}

static void CALLBACK step(HWND window, UINT message, UINT_PTR id, DWORD now)
{
    char line[200], word[80] = "", text[100] = "";
    float x = 0, y = 0;

    (void)window, (void)message, (void)id;
    if (main_window == 0) {
        return;
    }
    if (wanted[0] != 0) {
        const struct screen *screen = stage_screen();

        if (screen != NULL && screen->title != NULL && strcmp(screen->title, wanted) == 0) {
            next_step = now + 300;
        } else if (now < wait_until) {
            return;
        } else {
            printf("%s did not open\n", wanted);
            problems++;
        }
        wanted[0] = 0;
    }
    if ((int)(now - next_step) < 0) {
        return;
    }
    if (fgets(line, sizeof(line), script) == NULL) {
        strcpy(line, "quit");
    }
    line[strcspn(line, "#\r\n")] = 0;
    sscanf(line, "%79s %f %f", word, &x, &y);
    sscanf(line, "%*s %99[^\n]", text);
    next_step = now + 120;
    if (strcmp(word, "size") == 0) {
        set_size((int)x, (int)y);
    } else if (strcmp(word, "wait") == 0) {
        next_step = now + (DWORD)x;
    } else if (strcmp(word, "shot") == 0) {
        save_picture(text);
    } else if (strcmp(word, "press") == 0) {
        stage_press((int)x);
    } else if (strcmp(word, "ok") == 0) {
        const struct control *all = ui_mode == 10 ? panel_controls : page_controls;
        int i;

        for (i = 0; i < 60 && (all[i].key & 0xff) != 13; i++) {
        }
        stage_press(i);
    } else if (strcmp(word, "value") == 0) {
        if (stage_control((int)x) < 0) {
            printf("no button stands for %d\n", (int)x);
        }
        stage_press_value((int)x);
    } else if (strcmp(word, "go") == 0) {
        stage_call(open_place, (int)x);
    } else if (strcmp(word, "film") == 0) {
        stage_call(show_film, (int)x * 100 + (int)y);
    } else if (strcmp(word, "front") == 0) {
        stage_call(open_place, -2);
    } else if (strcmp(word, "move") == 0) {
        send_mouse(WM_MOUSEMOVE, x, y);
    } else if (strcmp(word, "click") == 0) {
        send_mouse(WM_LBUTTONDOWN, x, y);
        send_mouse(WM_LBUTTONUP, x, y);
    } else if (strcmp(word, "wheel") == 0) {
        SendMessageA((HWND)main_window, WM_MOUSEWHEEL, (WPARAM)MAKELONG(0, (short)(x * 120)), 0);
    } else if (strcmp(word, "key") == 0) {
        HWND front = GetActiveWindow() ? GetActiveWindow() : (HWND)main_window;

        PostMessageA(front, WM_KEYDOWN, (WPARAM)x, 1);
        PostMessageA(front, WM_KEYUP, (WPARAM)x, 0xC0000001);
    } else if (strcmp(word, "set") == 0) {
        sscanf(line, "%*s %99s %f", text, &x);
        if (!set_number(text, (int)x)) {
            printf("no number %s\n", text);
        }
    } else if (strcmp(word, "until") == 0) {
        char *last = strrchr(text, ' ');

        wait_until = now + (last ? atoi(last) : 5000);
        if (last) {
            *last = 0;
        }
        snprintf(wanted, sizeof(wanted), "%s", text);
    } else if (strcmp(word, "print") == 0) {
        print_page();
    } else if (strcmp(word, "quit") == 0) {
        printf("done, %d problems\n", problems);
        ExitProcess(0);
    } else if (word[0] != 0) {
        printf("unknown: %s\n", word);
    } else {
        next_step = now;
    }
}

/* Where it crashed: addresses that look like calls, for tools/ui_tour.py to name. */
static LONG WINAPI crashed(EXCEPTION_POINTERS *what)
{
    const DWORD *stack = (const DWORD *)what->ContextRecord->Esp;
    DWORD base = (DWORD)GetModuleHandleA(NULL);
    int i, count = 0;

    printf("CRASH %08lx at %08lx\n", what->ExceptionRecord->ExceptionCode, what->ContextRecord->Eip);
    printf("  0x%08lx\n", what->ContextRecord->Eip);
    for (i = 0; i < 3000 && count < 25 && !IsBadReadPtr(stack + i, 4); i++) {
        if (stack[i] > base + 0x1000 && stack[i] < base + 0x400000 && ((BYTE *)stack[i])[-5] == 0xE8) {
            printf("  0x%08lx\n", stack[i]);
            count++;
        }
    }
    ExitProcess(3);
}

int main(int count, char **arguments)
{
    static char folder[MAX_PATH], script_path[MAX_PATH], output_path[MAX_PATH];
    const char *problem = "no game folder";

    setvbuf(stdout, NULL, _IONBF, 0);
    SetUnhandledExceptionFilter(crashed);
    if (count != 3) {
        printf("usage: ui_tour SCRIPT OUTPUT-FOLDER\n");
        return 2;
    }
    GetFullPathNameA(arguments[1], sizeof(script_path), script_path, NULL);
    GetFullPathNameA(arguments[2], sizeof(output_path), output_path, NULL);
    output = output_path;
    script = fopen(script_path, "r");
    load_options();
    if (script == NULL || GetEnvironmentVariableA("GPM2_FOLDER", folder, sizeof(folder)) == 0
        || !SetCurrentDirectoryA(folder) || !open_original(&problem)) {
        printf("%s\n", script == NULL ? "no script" : problem);
        return 1;
    }
    find_mods();
    CreateDirectoryA("SaveGame", NULL);
    memcpy(game_settings, game_settings_at_start, game_settings_end - game_settings);
    memcpy(currency_choice, currency_choice_at_start, currency_choice_end - currency_choice);
    stage_start();
    read_original(0x00719A20, tag_player_picture, 1280);
    SetTimer(NULL, 0, 30, step);
    return game_main(GetModuleHandleA(NULL), NULL, "", SW_SHOW);
}
