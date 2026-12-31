/* One line for each option: its label and a list of its choices. The table is in options.c. A choice counts
 * at once, except for the options marked with a star. */
#include <stdio.h>
#include <windows.h>

#include "audio.h"
#include "options.h"
#include "options_page.h"
#include "view.h"

#define FIRST_LIST 100
#define BUTTON_CLOSE IDCANCEL
#define ROWS ((OPTION_COUNT + 1) / 2)

void (*options_window)(void);

static int is_open;
static HFONT font;

static HWND add(HWND page, const char *kind, const char *text, DWORD style, int x, int y, int width, int height, int id)
{
    HWND part = CreateWindowExA(0, kind, text, WS_CHILD | WS_VISIBLE | style, x, y, width, height, page, (HMENU)(INT_PTR)id,
                                GetModuleHandleA(NULL), NULL);

    SendMessageA(part, WM_SETFONT, (WPARAM)font, TRUE);
    return part;
}

/* Everything is measured in the height of a letter, so the page fits any DPI. Returns the size of the inside. */
static SIZE fill_page(HWND page, int unit)
{
    int row = unit * 2, label = unit * 14, list = unit * 9, column = label + list + unit * 2;
    const struct option_choice *choice;
    char text[80];
    SIZE size;
    HWND part;
    int i, x, y;

    for (i = 0; i < OPTION_COUNT; i++) {
        x = unit + i / ROWS * column;
        y = unit + i % ROWS * row;
        snprintf(text, sizeof(text), "%s%s", option_label(i), option_needs_restart(i) ? " *" : "");
        add(page, "STATIC", text, SS_LEFTNOWORDWRAP, x, y + unit / 4, label, row, 0);
        part = add(page, "COMBOBOX", "", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL, x + label, y, list, unit * 14, FIRST_LIST + i);
        for (choice = option_choices(i); choice->label != NULL; choice++) {
            SendMessageA(part, CB_SETITEMDATA, SendMessageA(part, CB_ADDSTRING, 0, (LPARAM)choice->label), choice->value);
            if (choice->value == chosen_option(i)) {
                SendMessageA(part, CB_SETCURSEL, choice - option_choices(i), 0);
            }
        }
    }
    y = unit + ROWS * row + unit / 2;
    add(page, "STATIC", "* counts from the next start. All of this is kept in gpm2x.ini.", SS_LEFTNOWORDWRAP,
        unit, y + unit / 2, column + label, row, 0);
    size.cx = unit + 2 * column;
    add(page, "BUTTON", "Close", BS_DEFPUSHBUTTON | WS_TABSTOP, size.cx - unit * 10, y, unit * 8, row, BUTTON_CLOSE);
    size.cy = y + row + unit;
    return size;
}

void apply_option(enum option which)
{
    if (which == OPTION_SCALE) {
        view_set_scale(option(OPTION_SCALE));
    } else if (which < OPTION_SKIP_QUIT_QUESTION) {
        view_options_changed();
    }
    audio_options_changed();
}

static LRESULT CALLBACK page_message(HWND page, UINT message, WPARAM wparam, LPARAM lparam)
{
    int i = LOWORD(wparam) - FIRST_LIST;

    switch (message) {
    case WM_COMMAND:
        if (LOWORD(wparam) == BUTTON_CLOSE) {
            DestroyWindow(page);
        } else if (HIWORD(wparam) == CBN_SELCHANGE && i >= 0 && i < OPTION_COUNT) {
            set_option(i, (int)SendMessageA((HWND)lparam, CB_GETITEMDATA, SendMessageA((HWND)lparam, CB_GETCURSEL, 0, 0), 0));
            if (option_needs_restart(i)) {
                return 0;
            }
            apply_option(i);
            SetForegroundWindow(page);
        }
        return 0;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wparam, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    case WM_CLOSE:
        DestroyWindow(page);
        return 0;
    case WM_DESTROY:
        is_open = 0;
        return 0;
    }
    return DefWindowProcA(page, message, wparam, lparam);
}

void show_options_page(int owner)
{
    static const char kind[] = "gpm2x options";
    WNDCLASSA description = {0};
    NONCLIENTMETRICSA metrics = {sizeof(metrics)};
    RECT area, around;
    HWND page;
    SIZE size;
    MSG message;

    if (!is_open && options_window != NULL && option(OPTION_MODERN_UI)) {
        options_window();
        return;
    }
    if (is_open || show_settings_page((HWND)owner)) {
        return;
    }
    description.lpfnWndProc = page_message;
    description.lpszClassName = kind;
    description.hInstance = GetModuleHandleA(NULL);
    description.hCursor = LoadCursorA(NULL, (LPCSTR)IDC_ARROW);
    description.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassA(&description);
    SystemParametersInfoA(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
    font = CreateFontIndirectA(&metrics.lfMessageFont);
    page = CreateWindowExA(WS_EX_CONTROLPARENT, kind, "gpm2x options", WS_POPUP | WS_CAPTION | WS_SYSMENU, 0, 0, 100, 100,
                           (HWND)owner, NULL, description.hInstance, NULL);
    if (page == NULL) {
        DeleteObject(font);
        return;
    }
    is_open = 1;
    size = fill_page(page, max(abs(metrics.lfMessageFont.lfHeight), 11));
    SetRect(&area, 0, 0, size.cx, size.cy);
    AdjustWindowRectEx(&area, WS_POPUP | WS_CAPTION | WS_SYSMENU, FALSE, WS_EX_CONTROLPARENT);
    GetWindowRect((HWND)owner, &around);
    SetWindowPos(page, NULL, max(0, (around.left + around.right - (area.right - area.left)) / 2),
                 max(0, (around.top + around.bottom - (area.bottom - area.top)) / 2), area.right - area.left,
                 area.bottom - area.top, SWP_NOZORDER);
    EnableWindow((HWND)owner, FALSE);
    ShowWindow(page, SW_SHOW);
    SetFocus(GetDlgItem(page, FIRST_LIST));
    while (is_open && GetMessageA(&message, NULL, 0, 0) > 0) {
        if (!IsDialogMessageA(page, &message)) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
    }
    if (is_open) { /* the program ends */
        PostQuitMessage((int)message.wParam);
    }
    EnableWindow((HWND)owner, TRUE);
    SetForegroundWindow((HWND)owner);
    DeleteObject(font);
}
