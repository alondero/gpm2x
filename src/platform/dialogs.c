/* The dialogs of the game in the look of its notices and questions.
 *
 * The parts of a dialog stay those of Windows, so the game's own handlers work as they did: they fill lists, read texts and
 * get the same messages. Only the painting changes. A dialog is measured anew in the size of the window, gets a title of its
 * own in place of the title bar, and draws its buttons and fields itself.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card.h"
#include "dialogs.h"
#include "messages.h"
#include "options.h"
#include "view.h"

#define TITLE_HEIGHT 26 /* in the size of the original, like all measures here */
#define TEXT_SIZE 11
#define UNIT_X 7 / 4 /* pixels of a dialog unit; Windows has 6 / 4 and 13 / 8 */
#define UNIT_Y 14 / 8
#define SKIN "gpm2x skin"
#define OLD_PROCEDURE "gpm2x old"

struct skin {
    WNDPROC old;
    int percent;
    HFONT font;
    HBRUSH card, field;
};

struct pending { /* a dialog between its call and its first WM_INITDIALOG */
    DLGPROC handler;
    struct pending *outer;
};

static struct pending *pending;

static struct skin *skin_of(HWND dialog)
{
    return dialog != NULL ? (struct skin *)GetPropA(dialog, SKIN) : NULL;
}

int dialog_is_drawn(HWND dialog)
{
    return skin_of(dialog) != NULL;
}

static int is_kind(HWND part, const char *kind)
{
    char name[32] = "";

    GetClassNameA(part, name, sizeof(name));
    return lstrcmpiA(name, kind) == 0;
}

/* Parts ----------------------------------------------------------------------------------------------------------- */

static void draw_label(HDC dc, HWND part, const struct skin *skin, RECT area, DWORD colour, UINT flags)
{
    char text[256];
    HGDIOBJ old = SelectObject(dc, skin->font);

    GetWindowTextA(part, text, sizeof(text));
    SetTextColor(dc, card_gdi_colour(IsWindowEnabled(part) ? colour : EDGE_COLOUR));
    if ((SendMessageA(part, WM_QUERYUISTATE, 0, 0) & UISF_HIDEACCEL) != 0) {
        flags |= DT_HIDEPREFIX;
    }
    DrawTextA(dc, text, -1, &area, flags | DT_SINGLELINE | DT_VCENTER);
    SelectObject(dc, old);
}

static void draw_button(HWND part, const struct skin *skin, struct picture *picture)
{
    LONG style = GetWindowLongA(part, GWL_STYLE);
    int kind = style & BS_TYPEMASK, percent = skin->percent, line = max(1, percent / 100);
    int state = (int)SendMessageA(part, BM_GETSTATE, 0, 0);
    RECT all = {0, 0, picture->width, picture->height}, mark = all, text = all;

    if (kind == BS_PUSHBUTTON || kind == BS_DEFPUSHBUTTON) {
        int is_first = kind == BS_DEFPUSHBUTTON;
        DWORD colour = !IsWindowEnabled(part) ? CARD_COLOUR : is_first ? GOLD : BUTTON_COLOUR;

        if ((state & BST_PUSHED) != 0) {
            colour = card_blend(colour, 0, 40);
        }
        card_fill_framed(picture, &all, card_scaled(4, percent), line, colour, is_first ? colour : EDGE_COLOUR);
        draw_label(picture->dc, part, skin, all, is_first ? DARK : WHITE, DT_CENTER);
        return;
    }
    mark.bottom = min(all.bottom, card_scaled(12, percent)); /* a box or a circle, and its text beside it */
    OffsetRect(&mark, 0, (all.bottom - mark.bottom) / 2);
    if ((style & BS_LEFTTEXT) != 0) {
        mark.left = mark.right - (mark.bottom - mark.top);
        text.right = mark.left - card_scaled(5, percent);
    } else {
        mark.right = mark.left + mark.bottom - mark.top;
        text.left = mark.right + card_scaled(5, percent);
    }
    {
        int is_round = kind == BS_RADIOBUTTON || kind == BS_AUTORADIOBUTTON;
        double radius = is_round ? (mark.bottom - mark.top) / 2.0 : card_scaled(2, percent);

        card_fill_framed(picture, &mark, radius, line, FIELD_COLOUR, (state & BST_FOCUS) != 0 ? GOLD : GREY);
        if ((state & (BST_CHECKED | BST_INDETERMINATE)) != 0) {
            InflateRect(&mark, -card_scaled(3, percent), -card_scaled(3, percent));
            card_fill_round(picture, &mark, is_round ? (mark.bottom - mark.top) / 2.0 : 1, 0,
                            (state & BST_CHECKED) != 0 ? GOLD : GREY, 256);
        }
    }
    draw_label(picture->dc, part, skin, text, WHITE, DT_LEFT);
}

static int is_group(HWND part)
{
    return is_kind(part, "Button") && (GetWindowLongA(part, GWL_STYLE) & BS_TYPEMASK) == BS_GROUPBOX;
}

/* The rows of a list. What follows a tab is grey and stands at the right. */
static void draw_list(HWND part, const struct skin *skin, struct picture *picture)
{
    int count = (int)SendMessageA(part, LB_GETCOUNT, 0, 0), i = (int)SendMessageA(part, LB_GETTOPINDEX, 0, 0), percent = skin->percent;
    HGDIOBJ old = SelectObject(picture->dc, skin->font);
    char text[400], *tab;
    RECT row;

    for (; i < count && SendMessageA(part, LB_GETITEMRECT, i, (LPARAM)&row) != LB_ERR && row.top < picture->height; i++) {
        int is_chosen = SendMessageA(part, LB_GETSEL, i, 0) > 0;

        if (SendMessageA(part, LB_GETTEXTLEN, i, 0) >= (int)sizeof(text)) {
            continue;
        }
        SendMessageA(part, LB_GETTEXT, i, (LPARAM)text);
        if (is_chosen) {
            card_fill_round(picture, &row, card_scaled(2, percent), 0, GOLD, 256);
        }
        row.left += card_scaled(4, percent);
        if ((tab = strchr(text, '\t')) != NULL) {
            RECT rest = row;

            *tab = 0;
            rest.right -= card_scaled(4, percent);
            row.right = rest.left + (rest.right - rest.left) * 3 / 5;
            SetTextColor(picture->dc, card_gdi_colour(is_chosen ? DARK : GREY));
            DrawTextA(picture->dc, tab + 1, -1, &rest, DT_RIGHT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        }
        SetTextColor(picture->dc, card_gdi_colour(is_chosen ? DARK : WHITE));
        DrawTextA(picture->dc, text, -1, &row, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
        GdiFlush();
    }
    SelectObject(picture->dc, old);
}

/* A field with the choice, and the arrow that opens the list. */
static void draw_combo(HWND part, const struct skin *skin, struct picture *picture)
{
    RECT all = {0, 0, picture->width, picture->height}, text = all;
    int percent = skin->percent, size = card_scaled(3, percent), x, y;

    card_fill_framed(picture, &all, card_scaled(3, percent), max(1, percent / 100), FIELD_COLOUR,
                     GetFocus() == part ? GOLD : EDGE_COLOUR);
    text.left += card_scaled(6, percent);
    text.right -= card_scaled(18, percent);
    draw_label(picture->dc, part, skin, text, WHITE, DT_LEFT | DT_NOPREFIX | DT_END_ELLIPSIS);
    GdiFlush();
    for (y = 0; y <= size; y++) {
        for (x = -(size - y); x <= size - y; x++) {
            int px = all.right - card_scaled(10, percent) + x, py = (all.bottom - size) / 2 + y;

            if (px >= 0 && px < picture->width && py >= 0 && py < picture->height) {
                picture->pixels[py * picture->width + px] = GOLD;
            }
        }
    }
}

static void paint_part(HWND part, const struct skin *skin)
{
    struct picture picture;
    PAINTSTRUCT paint;
    RECT area;
    int i, is_list = is_kind(part, "ListBox");

    BeginPaint(part, &paint);
    GetClientRect(part, &area);
    if (!IsRectEmpty(&area) && card_make_picture(&picture, area.right, area.bottom)) {
        for (i = 0; i < picture.width * picture.height; i++) {
            picture.pixels[i] = is_list ? FIELD_COLOUR : CARD_COLOUR;
        }
        if (is_kind(part, "Button")) {
            draw_button(part, skin, &picture);
        } else if (is_list) {
            draw_list(part, skin, &picture);
        } else {
            draw_combo(part, skin, &picture);
        }
        GdiFlush();
        BitBlt(paint.hdc, 0, 0, picture.width, picture.height, picture.dc, 0, 0, SRCCOPY);
        card_free_picture(&picture);
    }
    EndPaint(part, &paint);
}

static LRESULT CALLBACK part_message(HWND part, UINT message, WPARAM wparam, LPARAM lparam)
{
    WNDPROC old = (WNDPROC)GetPropA(part, OLD_PROCEDURE);
    const struct skin *skin = skin_of(GetParent(part));
    LRESULT result;

    if (message == WM_NCDESTROY) {
        RemovePropA(part, OLD_PROCEDURE);
        SetWindowLongA(part, GWL_WNDPROC, (LONG)(LONG_PTR)old);
    } else if (skin != NULL) {
        if (message == WM_PAINT) {
            paint_part(part, skin);
            return 0;
        }
        if (message == WM_ERASEBKGND) {
            return 1;
        }
    }
    result = CallWindowProcA(old, part, message, wparam, lparam);
    switch (message) { /* Windows draws the part at once after these, without WM_PAINT */
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
    case WM_ENABLE:
    case WM_SETTEXT:
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_LBUTTONDBLCLK:
    case WM_CAPTURECHANGED:
    case WM_UPDATEUISTATE:
    case WM_MOUSEWHEEL:
    case WM_COMMAND:
    case BM_SETSTATE:
    case BM_SETCHECK:
    case BM_SETSTYLE:
    case CB_SETCURSEL:
    case CB_SELECTSTRING:
    case CB_RESETCONTENT:
    case LB_SETCURSEL:
    case LB_SETSEL:
    case LB_SELECTSTRING:
    case LB_SETTOPINDEX:
    case LB_ADDSTRING:
    case LB_INSERTSTRING:
    case LB_DELETESTRING:
    case LB_RESETCONTENT:
    case WM_VSCROLL:
    case WM_TIMER: /* scrolls while the mouse is held outside */
        InvalidateRect(part, NULL, FALSE);
        break;
    case WM_MOUSEMOVE:
        if (GetCapture() == part) {
            InvalidateRect(part, NULL, FALSE);
        }
        break;
    }
    return result;
}

/* Dialogs --------------------------------------------------------------------------------------------------------- */

static int has_field(HWND part)
{
    return is_kind(part, "Edit") || is_kind(part, "ListBox");
}

static void paint_dialog(HWND dialog, HDC dc, const struct skin *skin)
{
    int percent = skin->percent, line = max(1, percent / 100);
    struct picture picture;
    char title[200] = "";
    RECT area, place;
    HWND part;

    GetClientRect(dialog, &area);
    if (IsRectEmpty(&area) || !card_make_picture(&picture, area.right, area.bottom)) {
        return;
    }
    card_fill_framed(&picture, &area, 0, line, CARD_COLOUR, EDGE_COLOUR);
    SetRect(&place, card_scaled(10, percent), card_scaled(6, percent), area.right - card_scaled(10, percent),
            card_scaled(TITLE_HEIGHT, percent));
    GetWindowTextA(dialog, title, sizeof(title));
    card_draw_line(picture.dc, title, &place, card_scaled(13, percent), FW_BOLD, TITLE_COLOUR, DT_LEFT);
    for (part = GetWindow(dialog, GW_CHILD); part != NULL; part = GetWindow(part, GW_HWNDNEXT)) {
        if (has_field(part) && (GetWindowLongA(part, GWL_STYLE) & WS_VISIBLE) != 0) {
            GetWindowRect(part, &place);
            MapWindowPoints(NULL, dialog, (POINT *)&place, 2);
            InflateRect(&place, card_scaled(4, percent), card_scaled(3, percent));
            card_fill_framed(&picture, &place, card_scaled(3, percent), line, FIELD_COLOUR,
                             GetFocus() == part ? GOLD : EDGE_COLOUR);
        } else if (is_group(part)) { /* only its heading: the frame would lie above the parts inside */
            GetWindowRect(part, &place);
            MapWindowPoints(NULL, dialog, (POINT *)&place, 2);
            place.bottom = place.top + card_scaled(16, percent);
            draw_label(picture.dc, part, skin, place, GOLD, DT_LEFT);
        }
    }
    GdiFlush();
    BitBlt(dc, 0, 0, picture.width, picture.height, picture.dc, 0, 0, SRCCOPY);
    card_free_picture(&picture);
}

int dialog_draw_text(HWND dialog, HDC dc, const char *text)
{
    const struct skin *skin = skin_of(dialog);
    RECT area;

    if (skin == NULL) {
        return 0;
    }
    GetClientRect(dialog, &area);
    SetBkMode(dc, TRANSPARENT);
    card_lay_out_text(dc, text, card_scaled(12, skin->percent), card_scaled(TITLE_HEIGHT + 6, skin->percent),
                      area.right - card_scaled(24, skin->percent), skin->percent, 12, 1);
    return 1;
}

static LRESULT CALLBACK dialog_message(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    struct skin *skin = skin_of(dialog);
    WNDPROC old;
    LRESULT result;
    POINT place;

    if (skin == NULL) {
        return DefDlgProcA(dialog, message, wparam, lparam);
    }
    old = skin->old;
    switch (message) {
    case WM_ERASEBKGND:
        paint_dialog(dialog, (HDC)wparam, skin);
        return 1;
    case WM_CTLCOLORSTATIC: /* also from an edit field that takes no text */
    case WM_CTLCOLORBTN:
        SetTextColor((HDC)wparam, card_gdi_colour(WHITE));
        SetBkColor((HDC)wparam, card_gdi_colour(has_field((HWND)lparam) ? FIELD_COLOUR : CARD_COLOUR));
        return (LRESULT)(has_field((HWND)lparam) ? skin->field : skin->card);
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
        SetTextColor((HDC)wparam, card_gdi_colour(WHITE));
        SetBkColor((HDC)wparam, card_gdi_colour(FIELD_COLOUR));
        return (LRESULT)skin->field;
    case WM_NCHITTEST: /* the title moves the dialog */
        place.x = (short)LOWORD(lparam);
        place.y = (short)HIWORD(lparam);
        ScreenToClient(dialog, &place);
        return place.y < card_scaled(TITLE_HEIGHT, skin->percent) ? HTCAPTION : HTCLIENT;
    case WM_COMMAND: /* the frame of a field shows where the keys go */
        if (lparam != 0 && has_field((HWND)lparam)
            && (HIWORD(wparam) == EN_SETFOCUS || HIWORD(wparam) == EN_KILLFOCUS || HIWORD(wparam) == LBN_SETFOCUS
                || HIWORD(wparam) == LBN_KILLFOCUS)) {
            InvalidateRect(dialog, NULL, TRUE);
        }
        break;
    case WM_SETTEXT:
        InvalidateRect(dialog, NULL, TRUE);
        break;
    case WM_NCDESTROY:
        RemovePropA(dialog, SKIN);
        SetWindowLongA(dialog, GWL_WNDPROC, (LONG)(LONG_PTR)old);
        result = CallWindowProcA(old, dialog, message, wparam, lparam);
        DeleteObject(skin->font);
        DeleteObject(skin->card);
        DeleteObject(skin->field);
        free(skin);
        return result;
    }
    return CallWindowProcA(old, dialog, message, wparam, lparam);
}

/* From the pixels that Windows chose for a dialog to units and from there to ours, below the title. */
static void measure(HWND dialog, RECT *area, int percent)
{
    RECT unit = {0, 0, 400, 800};

    MapDialogRect(dialog, &unit);
    area->left = card_scaled(MulDiv(area->left, 400, unit.right) * UNIT_X, percent);
    area->right = card_scaled(MulDiv(area->right, 400, unit.right) * UNIT_X, percent);
    area->top = card_scaled(MulDiv(area->top, 800, unit.bottom) * UNIT_Y, percent);
    area->bottom = card_scaled(MulDiv(area->bottom, 800, unit.bottom) * UNIT_Y, percent);
}

static void measure_part(HWND dialog, HWND part, const struct skin *skin)
{
    int percent = skin->percent, is_list = is_kind(part, "ComboBox");
    LONG style = GetWindowLongA(part, GWL_STYLE);
    RECT area;

    GetWindowRect(part, &area);
    if (is_list) { /* its height is that with the list open */
        SendMessageA(part, CB_GETDROPPEDCONTROLRECT, 0, (LPARAM)&area);
    }
    MapWindowPoints(NULL, dialog, (POINT *)&area, 2);
    measure(dialog, &area, percent);
    OffsetRect(&area, 0, card_scaled(TITLE_HEIGHT, percent));
    if (has_field(part)) { /* the dialog draws the frame around it */
        SetWindowLongA(part, GWL_STYLE, style & ~WS_BORDER);
        SetWindowLongA(part, GWL_EXSTYLE, GetWindowLongA(part, GWL_EXSTYLE) & ~(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE));
        InflateRect(&area, -card_scaled(4, percent), -card_scaled(3, percent));
        if (is_kind(part, "Edit") && (style & ES_MULTILINE) == 0) {
            area.bottom = max(area.bottom, area.top + card_scaled(TEXT_SIZE + 4, percent));
        }
    }
    SendMessageA(part, WM_SETFONT, (WPARAM)skin->font, FALSE);
    SetWindowPos(part, NULL, area.left, area.top, area.right - area.left, area.bottom - area.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    if (is_group(part)) {
        ShowWindow(part, SW_HIDE); /* the dialog draws its heading */
        return;
    }
    if (is_kind(part, "Button") || is_kind(part, "ListBox") || (is_list && (style & 3) == CBS_DROPDOWNLIST)) {
        SetPropA(part, OLD_PROCEDURE, (HANDLE)(LONG_PTR)GetWindowLongA(part, GWL_WNDPROC));
        SetWindowLongA(part, GWL_WNDPROC, (LONG)(LONG_PTR)part_message);
    }
}

static void centre_on_game(HWND dialog)
{
    RECT game, area;

    view_main_area(&game);
    GetWindowRect(dialog, &area);
    SetWindowPos(dialog, NULL, (game.left + game.right - (area.right - area.left)) / 2,
                 max(0, (game.top + game.bottom - (area.bottom - area.top)) / 2), 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void give_skin(HWND dialog)
{
    struct skin *skin = calloc(1, sizeof(*skin));
    RECT client, size, game;
    HWND part;

    if (skin == NULL) {
        return;
    }
    view_main_area(&game);
    GetClientRect(dialog, &client);
    /* Smaller where the window has no room, but never so small that nobody can read it. */
    for (skin->percent = card_percent();; skin->percent = max(100, skin->percent * 9 / 10)) {
        size = client;
        measure(dialog, &size, skin->percent);
        size.bottom += card_scaled(TITLE_HEIGHT, skin->percent);
        if (skin->percent <= 100 || (size.right <= game.right - game.left && size.bottom <= game.bottom - game.top)) {
            break;
        }
    }
    skin->font = card_make_font(card_scaled(TEXT_SIZE, skin->percent), FW_NORMAL);
    skin->card = CreateSolidBrush(card_gdi_colour(CARD_COLOUR));
    skin->field = CreateSolidBrush(card_gdi_colour(FIELD_COLOUR));
    for (part = GetWindow(dialog, GW_CHILD); part != NULL; part = GetWindow(part, GW_HWNDNEXT)) {
        measure_part(dialog, part, skin);
    }
    SetWindowLongA(dialog, GWL_STYLE,
                   (GetWindowLongA(dialog, GWL_STYLE) & ~(WS_CAPTION | WS_SYSMENU | WS_THICKFRAME)) | WS_POPUP | WS_CLIPCHILDREN);
    SetWindowLongA(dialog, GWL_EXSTYLE, GetWindowLongA(dialog, GWL_EXSTYLE)
                                            & ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE));
    SetWindowPos(dialog, NULL, 0, 0, size.right, size.bottom, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    skin->old = (WNDPROC)(LONG_PTR)GetWindowLongA(dialog, GWL_WNDPROC);
    SetPropA(dialog, SKIN, (HANDLE)skin);
    SetWindowLongA(dialog, GWL_WNDPROC, (LONG)(LONG_PTR)dialog_message);
}

/* Stands in for the handler of the game until the dialog has its parts. */
static INT_PTR CALLBACK first_messages(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    struct pending *mine = pending;
    INT_PTR result;

    if (mine == NULL) {
        return 0;
    }
    if (message != WM_INITDIALOG) {
        return mine->handler(dialog, message, wparam, lparam);
    }
    pending = mine->outer;
    SetWindowLongA(dialog, DWL_DLGPROC, (LONG)(LONG_PTR)mine->handler);
    give_skin(dialog);
    result = mine->handler(dialog, message, wparam, lparam);
    if (IsWindow(dialog)) {
        centre_on_game(dialog); /* the handler knows only the old title bar */
    }
    return result;
}

static LRESULT CALLBACK shade_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    const struct picture *page = (const struct picture *)(LONG_PTR)GetWindowLongA(window, GWL_USERDATA);
    PAINTSTRUCT paint;

    if (message == WM_PAINT && page != NULL) {
        BeginPaint(window, &paint);
        BitBlt(paint.hdc, 0, 0, page->width, page->height, page->dc, 0, 0, SRCCOPY);
        EndPaint(window, &paint);
        return 0;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

/* The darkened page behind a dialog that has to be answered. */
static HWND open_shade(struct picture *page)
{
    static const char kind[] = "gpm2x shade";
    HWND game = view_main_window(), shade;
    POINT corner = {0, 0};
    RECT area;

    GetClientRect(game, &area);
    ClientToScreen(game, &corner);
    OffsetRect(&area, corner.x, corner.y);
    if (!card_take_page(page, &area)) {
        return NULL;
    }
    card_register_class(kind, shade_message, (LPCSTR)IDC_ARROW);
    shade = CreateWindowExA(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, kind, "", WS_POPUP | WS_DISABLED, area.left, area.top,
                            page->width, page->height, game, NULL, GetModuleHandleA(NULL), NULL);
    if (shade != NULL) {
        SetWindowLongA(shade, GWL_USERDATA, (LONG)(LONG_PTR)page);
        ShowWindow(shade, SW_SHOWNOACTIVATE);
        UpdateWindow(shade);
    }
    return shade;
}

static int is_wanted(HWND owner)
{
    return option(OPTION_MODERN_MESSAGES) && card_game_is_shown()
           && (owner == NULL || card_belongs_to_us(owner));
}

/* The dialog comes from the program's resources or, for our own, from a template in memory. */
static INT_PTR run(HINSTANCE resources, LPCSTR name, const DLGTEMPLATE *template, HWND owner, DLGPROC handler, LPARAM parameter)
{
    struct pending mine = {handler, pending};
    struct picture page = {0};
    HWND shade = owner == view_main_window() ? open_shade(&page) : NULL;
    INT_PTR result;

    if (shade != NULL) { /* as its owner the shade always lies below the dialog */
        EnableWindow(owner, FALSE);
        owner = shade;
    }

    pending = &mine;
    result = template != NULL ? DialogBoxIndirectParamA(resources, template, owner, first_messages, parameter)
                              : DialogBoxParamA(resources, name, owner, first_messages, parameter);
    if (pending == &mine) { /* the dialog never came */
        pending = mine.outer;
    }
    if (shade != NULL) {
        HWND game = view_main_window();

        EnableWindow(game, TRUE); /* first, or Windows brings another program to the front */
        SetForegroundWindow(game);
        DestroyWindow(shade);
        RedrawWindow(game, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
    card_free_picture(&page);
    return result;
}

INT_PTR dialog_box(HINSTANCE resources, LPCSTR name, HWND owner, DLGPROC handler, LPARAM parameter)
{
    return is_wanted(owner) ? run(resources, name, NULL, owner, handler, parameter)
                            : DialogBoxParamA(resources, name, owner, handler, parameter);
}

HWND dialog_create(HINSTANCE resources, LPCSTR name, HWND owner, DLGPROC handler, LPARAM parameter)
{
    struct pending mine = {handler, pending};
    HWND dialog;

    if (!is_wanted(owner)) {
        return CreateDialogParamA(resources, name, owner, handler, parameter);
    }
    pending = &mine;
    dialog = CreateDialogParamA(resources, name, owner, first_messages, parameter);
    if (pending == &mine) {
        pending = mine.outer;
    }
    return dialog;
}

/* Files ----------------------------------------------------------------------------------------------------------- */

struct file_choice {
    OPENFILENAMEA *wanted;
    int is_save, wants_other_folder;
    char extension[16]; /* without the point */
    char folder[MAX_PATH], path[MAX_PATH + 32];
};

struct found_file {
    char name[MAX_PATH];
    FILETIME written;
};

/* The names without their extension, the newest file first. They are sorted here and not with qsort, because that of
 * runtime.c and the one <stdlib.h> declares do not link together with Visual C++. */
static void list_files(HWND list, const struct file_choice *choice)
{
    char pattern[MAX_PATH + 20], line[MAX_PATH + 60], day[40], hour[20];
    struct found_file *files = NULL;
    WIN32_FIND_DATAA found;
    HANDLE search;
    int count = 0, i;

    snprintf(pattern, sizeof(pattern), "%s\\*.%s", choice->folder, choice->extension);
    search = FindFirstFileA(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        struct found_file *more;
        char *end = strrchr(found.cFileName, '.');

        /* "*.gps" also finds "a.gpsx" through its short name */
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 || end == NULL || lstrcmpiA(end + 1, choice->extension) != 0
            || (more = realloc(files, (count + 1) * sizeof(*files))) == NULL) {
            continue;
        }
        files = more;
        *end = 0;
        for (i = count++; i > 0 && CompareFileTime(&files[i - 1].written, &found.ftLastWriteTime) < 0; i--) {
            files[i] = files[i - 1];
        }
        snprintf(files[i].name, sizeof(files[i].name), "%s", found.cFileName);
        files[i].written = found.ftLastWriteTime;
    } while (FindNextFileA(search, &found));
    FindClose(search);
    for (i = 0; i < count; i++) {
        FILETIME local;
        SYSTEMTIME time;

        FileTimeToLocalFileTime(&files[i].written, &local);
        FileTimeToSystemTime(&local, &time);
        GetDateFormatA(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &time, NULL, day, sizeof(day));
        GetTimeFormatA(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &time, NULL, hour, sizeof(hour));
        snprintf(line, sizeof(line), "%s\t%s  %s", files[i].name, day, hour);
        SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)line);
    }
    free(files);
}

static int chosen_name(HWND dialog, char *name, int size)
{
    HWND list = GetDlgItem(dialog, FILE_LIST);
    int row = (int)SendMessageA(list, LB_GETCURSEL, 0, 0);
    char line[MAX_PATH + 60];

    if (row < 0 || SendMessageA(list, LB_GETTEXTLEN, row, 0) >= (int)sizeof(line)) {
        return 0;
    }
    SendMessageA(list, LB_GETTEXT, row, (LPARAM)line);
    line[strcspn(line, "\t")] = 0;
    snprintf(name, size, "%s", line);
    return 1;
}

/* Returns 1 when the name can be taken and the player agrees to it. */
static int accept_file(HWND dialog, struct file_choice *choice)
{
    char name[MAX_PATH] = "", question[MAX_PATH + 80], *end;
    int length;

    if (choice->is_save) {
        GetDlgItemTextA(dialog, FILE_NAME, name, sizeof(name));
    } else if (!chosen_name(dialog, name, sizeof(name))) {
        return 0;
    }
    for (length = (int)strlen(name); length > 0 && (name[length - 1] == ' ' || name[length - 1] == '.'); length--) {
        name[length - 1] = 0;
    }
    end = strrchr(name, '.');
    if (choice->is_save && end != NULL && lstrcmpiA(end + 1, choice->extension) == 0) {
        *end = 0; /* typed with the extension */
    }
    if (name[strspn(name, " ")] == 0) {
        return 0;
    }
    if (choice->is_save && strpbrk(name, "\\/:*?\"<>|") != NULL) {
        message_MessageBoxA(dialog, "A name cannot contain any of these: \\ / : * ? \" < > |", "Save", MB_OK);
        return 0;
    }
    if (snprintf(choice->path, sizeof(choice->path), "%s\\%s.%s", choice->folder, name, choice->extension)
            >= (int)min(choice->wanted->nMaxFile, sizeof(choice->path))) {
        message_MessageBoxA(dialog, "This name is too long.", "Save", MB_OK);
        return 0;
    }
    if (choice->is_save && GetFileAttributesA(choice->path) != INVALID_FILE_ATTRIBUTES) {
        snprintf(question, sizeof(question), "\"%s\" is there already. Do you want to replace it?", name);
        return message_MessageBoxA(dialog, question, "Save", MB_YESNO) == IDYES;
    }
    return 1;
}

static INT_PTR CALLBACK file_message(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam)
{
    struct file_choice *choice = (struct file_choice *)(LONG_PTR)GetWindowLongA(dialog, DWL_USER);
    HWND list = GetDlgItem(dialog, FILE_LIST);
    char name[MAX_PATH], *end;

    switch (message) {
    case WM_INITDIALOG:
        choice = (struct file_choice *)lparam;
        SetWindowLongA(dialog, DWL_USER, (LONG)lparam);
        list_files(list, choice);
        if (choice->is_save) {
            /* The name of the last save, unless the game offers only a pattern. */
            end = strrchr(choice->wanted->lpstrFile, '\\');
            snprintf(name, sizeof(name), "%s", end != NULL ? end + 1 : choice->wanted->lpstrFile);
            end = strrchr(name, '.');
            if (end != NULL && lstrcmpiA(end + 1, choice->extension) == 0) {
                *end = 0;
            }
            SetDlgItemTextA(dialog, FILE_NAME, strchr(name, '*') != NULL || strcmp(name, "none") == 0 ? "" : name);
            SendDlgItemMessageA(dialog, FILE_NAME, EM_SETSEL, 0, -1);
            SetFocus(GetDlgItem(dialog, FILE_NAME));
        } else {
            SendMessageA(list, LB_SETCURSEL, 0, 0);
            EnableWindow(GetDlgItem(dialog, IDOK), SendMessageA(list, LB_GETCOUNT, 0, 0) > 0);
            SetFocus(list);
        }
        return FALSE;
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case FILE_LIST:
            if (HIWORD(wparam) == LBN_SELCHANGE && choice->is_save && chosen_name(dialog, name, sizeof(name))) {
                SetDlgItemTextA(dialog, FILE_NAME, name);
            }
            if (HIWORD(wparam) != LBN_DBLCLK) {
                return TRUE;
            }
            /* a double click chooses */
        case IDOK:
            if (accept_file(dialog, choice)) {
                EndDialog(dialog, 1);
            }
            return TRUE;
        case FILE_OTHER:
            choice->wants_other_folder = 1;
            EndDialog(dialog, 0);
            return TRUE;
        case IDCANCEL:
            EndDialog(dialog, 0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* A dialog in memory: words, with every part on a border of four bytes. */
static WORD *add_words(WORD *to, const char *text)
{
    do {
        *to++ = (unsigned char)*text;
    } while (*text++ != 0);
    return to;
}

static WORD *add_part(DLGTEMPLATE *template, WORD *to, WORD kind, const char *text, DWORD style, int x, int y, int width,
                      int height, int id)
{
    DLGITEMTEMPLATE *part = (DLGITEMTEMPLATE *)(((ULONG_PTR)to + 3) & ~(ULONG_PTR)3);

    part->style = WS_CHILD | WS_VISIBLE | style;
    part->dwExtendedStyle = 0;
    part->x = (short)x;
    part->y = (short)y;
    part->cx = (short)width;
    part->cy = (short)height;
    part->id = (WORD)id;
    to = (WORD *)(part + 1);
    *to++ = 0xFFFF;
    *to++ = kind;
    to = add_words(to, text);
    *to++ = 0;
    template->cdit++;
    return to;
}

static int choose_in_list(struct file_choice *choice)
{
    static DWORD memory[256];
    DLGTEMPLATE *template = (DLGTEMPLATE *)memory;
    const char *title = choice->wanted->lpstrTitle;
    int is_save = choice->is_save, y = is_save ? 124 : 108;
    WORD *to = (WORD *)(template + 1);

    memset(memory, 0, sizeof(memory));
    template->style = WS_POPUP | WS_CAPTION | DS_SETFONT;
    template->cx = 230;
    template->cy = (short)(y + 22);
    *to++ = 0; /* no menu, the usual class */
    *to++ = 0;
    to = add_words(to, title != NULL && title[0] != 0 && strlen(title) < 60 ? title : is_save ? "Save" : "Open");
    *to++ = 8;
    to = add_words(to, "MS Sans Serif");
    if (is_save) {
        to = add_part(template, to, 0x82, "Name", SS_LEFT, 8, 6, 24, 9, 0xFFFF);
        to = add_part(template, to, 0x81, "", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL, 36, 3, 186, 13, FILE_NAME);
    }
    to = add_part(template, to, 0x83, "", WS_BORDER | WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                  8, is_save ? 21 : 3, 214, 98, FILE_LIST);
    to = add_part(template, to, 0x80, "&Other folder...", WS_TABSTOP | BS_PUSHBUTTON, 8, y, 62, 15, FILE_OTHER);
    to = add_part(template, to, 0x80, "Cancel", WS_TABSTOP | BS_PUSHBUTTON, 122, y, 47, 15, IDCANCEL);
    add_part(template, to, 0x80, is_save ? "Save" : "Open", WS_TABSTOP | BS_DEFPUSHBUTTON, 175, y, 47, 15, IDOK);
    return (int)run(GetModuleHandleA(NULL), NULL, template, choice->wanted->hwndOwner, file_message, (LPARAM)choice) == 1;
}

/* The folder where the dialog of Windows would begin. */
static void find_folder(const OPENFILENAMEA *wanted, char *folder)
{
    char *end;

    GetCurrentDirectoryA(MAX_PATH, folder);
    if (strchr(wanted->lpstrFile, '\\') != NULL && strlen(wanted->lpstrFile) < MAX_PATH) {
        char named[MAX_PATH];
        DWORD attributes;

        strcpy(named, wanted->lpstrFile);
        end = strrchr(named, '\\');
        *end = 0;
        attributes = GetFileAttributesA(named);
        if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            GetFullPathNameA(named, MAX_PATH, folder, NULL);
        }
    }
    if ((end = strrchr(folder, '\\')) != NULL && end[1] == 0) {
        *end = 0; /* the top of a drive */
    }
}

static BOOL choose_file_name(OPENFILENAMEA *wanted, int is_save)
{
    struct file_choice choice = {0};
    const char *name;

    if (is_wanted(wanted->hwndOwner) && wanted->hwndOwner != NULL && wanted->lpstrFile != NULL && wanted->lpstrDefExt != NULL) {
        choice.wanted = wanted;
        choice.is_save = is_save;
        /* The game gives "*.gps" and spaces behind it. */
        name = strrchr(wanted->lpstrDefExt, '.');
        snprintf(choice.extension, sizeof(choice.extension), "%s", name != NULL ? name + 1 : wanted->lpstrDefExt);
        choice.extension[strcspn(choice.extension, " ")] = 0;
        find_folder(wanted, choice.folder);
        if (choose_in_list(&choice)) {
            strcpy(wanted->lpstrFile, choice.path);
            name = strrchr(wanted->lpstrFile, '\\') + 1;
            wanted->nFileOffset = (WORD)(name - wanted->lpstrFile);
            wanted->nFileExtension = (WORD)(strrchr(name, '.') + 1 - wanted->lpstrFile);
            if (wanted->lpstrFileTitle != NULL && strlen(name) < wanted->nMaxFileTitle) {
                strcpy(wanted->lpstrFileTitle, name);
            }
            if ((wanted->Flags & OFN_NOCHANGEDIR) == 0) {
                SetCurrentDirectoryA(choice.folder[strlen(choice.folder) - 1] == ':' ? "\\" : choice.folder);
            }
            return TRUE;
        }
        if (!choice.wants_other_folder) {
            return FALSE;
        }
    }
    return is_save ? GetSaveFileNameA(wanted) : GetOpenFileNameA(wanted);
}

BOOL WINAPI dialog_GetSaveFileNameA(LPOPENFILENAMEA wanted)
{
    return choose_file_name(wanted, 1);
}

BOOL WINAPI dialog_GetOpenFileNameA(LPOPENFILENAMEA wanted)
{
    return choose_file_name(wanted, 0);
}
