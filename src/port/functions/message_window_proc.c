/* Replaces src/game/functions/message_window_proc.c.
 *
 * Changed: letters, button and distances grow with the option message_scale. 100 percent is the size of the original. The
 * window is made as high as text and button need. The original counted on the thin frame of Windows 95; with that of today
 * the button covers the text.
 */
#include "rect.h"
#include "text.h"
#include "message_window.h"
#include "text_metrics.h"
#include "../../platform/options.h"

extern struct rect message_text;
extern int message_letter_width;
extern int message_text_width;
extern int dialog_units;
extern int message_window_old_mode;
extern int message_window_old_font;
extern int message_window_button;
extern int message_button_width;
extern int message_window_dc;
extern char message_window_paint[];
extern int message_text_height;
extern int message_letter_height;
extern int message_window_font;
extern struct rect message_first_rectangle;
extern struct rect message_button;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int message_font_height;
extern int message_font_name;
extern int centre_window();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateFontA(int, int, int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall DrawTextA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDialogBaseUnits(void);
__declspec(dllimport) int __stdcall GetTextExtentPoint32A(int, int, int, int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
__declspec(dllimport) int __stdcall SetBkMode(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall AdjustWindowRect(int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();
extern int strlen();

extern int view_scale(void);
static int button_font;

/* A measure of the original in the size that the player wants. */
static int scaled(int measure)
{
    int percent = option(OPTION_MESSAGE_SCALE) != 0 ? option(OPTION_MESSAGE_SCALE) : view_scale();

    return measure * (percent < 100 ? 100 : percent) / 100;
}

/* The size of the whole window for this text. */
static void fit_window(int handle)
{
    struct rect frame = {0, 0, 0, 0};
    int needed = scaled(10) + message_text_height + scaled(10) + scaled(message_window_metrics.height + 0xa) + scaled(5);

    AdjustWindowRect((int)&frame, GetWindowLongA(handle, -16), 0);
    SetWindowPos(handle, 0, 0, 0, message_text.right + scaled(0x14) + frame.right - frame.left,
        needed + frame.bottom - frame.top, 6);
}

int __stdcall message_window_proc(int handle, int message, int wparam, int lparam)
{
    int this_text_height;
    int the_high_word;
    int low_word_2;
    int dc_2;
    struct { int width; int height; } text_size_8;
    int result;
    char text[52];

    switch ((unsigned int)message) {
    case 0x100:
        switch (wparam) {
        case 0xd:
        case 0x1b:
        case 0x20:
            SetFocus(message_window_button);
            DestroyWindow(message_window_button);
            DestroyWindow(handle);
            return 0;
        default:
            break;
        }
        break;
    case 0x84:
        result = DefWindowProcA(handle, message, wparam, lparam);
        switch (result) {
        case 0xa:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
            return 0;
        }
        break;
    case 0xf:
        dialog_units = GetDialogBaseUnits();
        message_window_dc = BeginPaint(handle, (int)message_window_paint);
        message_window_font = CreateFontA(scaled(message_font_height), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, message_font_name);
        message_window_old_font = SelectObject(message_window_dc, message_window_font);
        GetTextExtentPoint32A(message_window_dc, "O", 1, (int)&text_size_8);
        message_letter_width = text_size_8.width;
        message_letter_height = text_size_8.height;
        message_first_rectangle.left = 0;
        message_first_rectangle.top = 0;
        message_first_rectangle.right = scaled(0x190);
        message_first_rectangle.bottom = scaled(0xc8);
        memcpy((int)&message_text, (int)&message_first_rectangle, 0x10);
        message_text_height = DrawTextA(message_window_dc, (int)message_window.text, strlen((int)message_window.text), (int)&message_first_rectangle, 0x410);
        message_text.bottom = 0;
        message_text.bottom += message_letter_height * 3;
        message_text.bottom += message_text_height / message_letter_height * message_letter_height;
        message_text.bottom += message_letter_height * 3;
        message_text.bottom += message_button.bottom - message_button.top;
        if (message_letter_height == message_text_height) {
            GetTextExtentPoint32A(message_window_dc, (int)message_window.text, strlen((int)message_window.text), (int)&text_size_8);
            message_text_width = text_size_8.width;
            message_text.left = 0;
            message_text.top = 0;
            message_text.right = (message_letter_width << 3) + message_text_width < scaled(0x190) ? (message_letter_width << 3) + message_text_width : scaled(0x190);
            message_text.right = message_text.right > message_button_width * 3 ? message_text.right : message_button_width * 3;
            fit_window(handle);
            centre_window(handle, main_window);
        }
        message_window_old_mode = SetBkMode(message_window_dc, 1);
        if (message_letter_height == message_text_height) {
            message_text.top += scaled(0xa);
            DrawTextA(message_window_dc, (int)message_window.text, strlen((int)message_window.text), (int)&message_text, 0x101);
        }
        else {
            fit_window(handle);
            centre_window(handle, main_window);
            message_text.top += scaled(0xa);
            message_text.left += scaled(0xa);
            DrawTextA(message_window_dc, (int)message_window.text, strlen((int)message_window.text), (int)&message_text, 0x110);
        }
        SetBkMode(message_window_dc, message_window_old_mode);
        DeleteObject(SelectObject(message_window_dc, message_window_old_font));
        ShowWindow(message_window_button, 5);
        SetFocus(handle);
        EndPaint(handle, (int)message_window_paint);
        return 0;
    case 0x111:
        DestroyWindow(handle);
        return 0;
    case 2:
        message_window.window = 0;
        break;
    case 1:
        centre_window(handle, main_window);
        strcpy((int)text, load_text(0x12f0));
        message_window_button = CreateWindowExA(0, "button", (int)text, 0x40000001, 0, 0, scaled(0x4b), scaled(0x14), handle, 0, GetWindowLongA(main_window, -6), 0);
        if (scaled(100) != 100) {
            DeleteObject(button_font);
            button_font = CreateFontA(scaled(13), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, message_font_name);
            SendMessageA(message_window_button, 0x30, button_font, 0);
        }
        GetWindowRect(message_window_button, (int)&message_button);
        message_button_width = message_button.right - message_button.left;
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            dc_2 = GetDC(handle);
            GetTextMetricsA(dc_2, (int)&message_window_metrics);
            low_word_2 = lparam & 0xffff;
            the_high_word = (unsigned int)lparam >> 0x10 & 0xffff;
            sprintf((int)text, load_text(0x12f0));
            GetTextExtentPoint32A(dc_2, (int)text, strlen((int)text), (int)&text_size_8);
            this_text_height = text_size_8.width * 2 + 0x14;
            this_text_height = scaled(this_text_height + 0xa);
            SetWindowPos(message_window_button, 0, (low_word_2 - this_text_height) / 2,
                the_high_word - scaled(message_window_metrics.height + 0xf), this_text_height,
                scaled(message_window_metrics.height + 0xa), 4);
            ReleaseDC(handle, dc_2);
            return 0;
        }
        break;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
