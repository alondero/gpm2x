/* High-resolution vector HUD, modern scalable fonts, reactive top bar, and vectorised UI compositor.
 * See hud.h for overview and entry points.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hud.h"
#include "icons.h"
#include "options.h"

#define HUD_WINDOWS 8
#define HUD_MAX_ITEMS 1024
#define HUD_SAVE_DEPTH 4
#define FONT_CACHE_SIZE 64
#define MAX_MENU_ROWS 16
#define ICON_CACHE_SIZE 128 /* more than any page shows at once */
#define PAGE_WIDTH 640
#define PAGE_HEIGHT 460
#define ON_BOXES 1 /* the game drew this pixel after the box or panel there */
#define ON_ICONS 2 /* and after the icon there as well */
#define FIRST_OVERLAY 4 /* this bit and those above it: a pixel of the HUD_ITEM_OVERLAY that has the bit */
#define LAST_OVERLAY 128
#define FIELD_ONLY_TEXT 8 /* hud_item.a of a text field whose box the game draws */

enum hud_item_kind {
    HUD_ITEM_TEXT = 1,
    HUD_ITEM_PITBOARD,
    HUD_ITEM_GLASS_BUTTON,
    HUD_ITEM_TOGGLE_BUTTON,
    HUD_ITEM_SMALL_BUTTON,
    HUD_ITEM_DROPDOWN_BUTTON,
    HUD_ITEM_CAR_STRIP,
    HUD_ITEM_PICTURE_FRAME,
    HUD_ITEM_PANEL_BOX,
    HUD_ITEM_SHADED_BOX,
    HUD_ITEM_BEVEL,
    HUD_ITEM_TEXT_FIELD,
    HUD_ITEM_STAT_BAR,
    HUD_ITEM_TOOLTIP,
    HUD_ITEM_MENU_ROW,
    HUD_ITEM_ICON,
    HUD_ITEM_COVER, /* the game drew over a part of an icon: the page is seen there again */
    HUD_ITEM_OVERLAY /* the game drew a picture with holes: the page is seen again at the pixels that have the bit `a` */
};

struct hud_item {
    enum hud_item_kind kind;
    int x, y, w, h;
    int a, b, c, d;
    int e, f;
    COLORREF rgb1, rgb2;
    char text[256];
};

struct hud_dropdown_row {
    int is_separator;
    int game_row; /* index in GPM2 menu_lines[], or -1 for separator */
    int underline_index;
    RECT game_rect; /* populated by draw_menu */
    char text[64];
};

struct hud_topbar_state {
    int mode; /* enum hud_topbar_mode */
    char titles[3][32];
    int title_underline[3];
    char center_text[128];
    char cash_text[48];
    int hover_title; /* 0 = none, 1..3 = File/Options/Help */
    int open_menu;   /* 0 = closed, 1..3 = open menu */
    int highlighted_row; /* game row index (0..14), or -1 */
    int row_count;
    struct hud_dropdown_row rows[MAX_MENU_ROWS];
    RECT dropdown_rect; /* last computed client rect */
    RECT dropdown_row_rects[MAX_MENU_ROWS];
};

struct hud_snapshot {
    int valid;
    int count;
    int capacity;
    struct hud_item *items;
    unsigned char *on_top; /* for each pixel of the page ON_... and overlay bits; NULL while all are 0 */
    struct hud_topbar_state topbar;
};

struct hud_surface {
    HWND window;
    int count;
    int capacity;
    struct hud_item *items;
    unsigned char *on_top; /* for each pixel of the page ON_... and overlay bits; NULL while all are 0 */
    struct hud_topbar_state topbar;
    struct hud_snapshot saved_screen;
    int area_depth;
    struct hud_snapshot saved_areas[HUD_SAVE_DEPTH];
    int hover_game_x;
    int hover_game_y;
    int has_hover;
    struct hud_snapshot shown; /* what the window shows, for hud_changed_parts */
    int shown_hover_x;
    int shown_hover_y;
    int shown_has_hover;
    int shown_options;
    double scale_x, scale_y; /* window pixels for one of the page, at the last hud_render_part */
    RECT on_top_changed; /* part of the page where on_top may differ from what the window shows */
};

struct font_entry {
    int style;
    int height;
    int weight;
    int italic;
    int width;
    HFONT handle;
};

/* Drawing an icon takes a while, so each size of it is drawn once. */
struct icon_image {
    int icon, width, height;
    unsigned used; /* when, for the choice of the one that makes room */
    unsigned *pixels;
};

static struct icon_image icon_images[ICON_CACHE_SIZE];
static unsigned icon_clock;
static struct hud_surface surfaces[HUD_WINDOWS];
static COLORREF palette_rgb[256];
static int palette_ready;
static struct font_entry font_cache[FONT_CACHE_SIZE];
static int font_cache_count;
static char ui_font_face[64];
static char display_font_face[64];
static char letter_font_face[64];
static int fonts_probed;
static RECT drawn_part; /* hud_render_part changes no pixel outside */

/* Utility --------------------------------------------------------------------------------------------------------- */

static int clamp_int(int value, int lo, int hi)
{
    return value < lo ? lo : value > hi ? hi : value;
}

static int round_i(double v)
{
    return (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
}

static void copy_str(char *dst, size_t dst_size, const char *src)
{
    if (dst_size == 0) {
        return;
    }
    if (src == NULL) {
        dst[0] = '\0';
        return;
    }
    strncpy(dst, src, dst_size - 1);
    dst[dst_size - 1] = '\0';
}

/* Strip "\&" or "&" hotkey markers from a string, returning the index of the underlined character (or -1). */
static int strip_mnemonic(const char *src, char *dst, size_t dst_size)
{
    int underline = -1;
    size_t out = 0;

    if (src == NULL || dst_size == 0) {
        if (dst_size > 0) {
            dst[0] = '\0';
        }
        return -1;
    }
    while (*src && out + 1 < dst_size) {
        if (src[0] == '\\' && src[1] == '&') {
            underline = (int)out;
            src += 2;
            continue;
        }
        if (src[0] == '&') {
            underline = (int)out;
            src++;
            continue;
        }
        dst[out++] = *src++;
    }
    dst[out] = '\0';
    return underline;
}

int hud_any_modern_option(void)
{
    return option(OPTION_MODERN_HUD) || option(OPTION_MODERN_FONTS) || option(OPTION_VECTOR_UI);
}

/* Palette --------------------------------------------------------------------------------------------------------- */

static void ensure_default_palette(void)
{
    int i;

    if (palette_ready) {
        return;
    }
    for (i = 0; i < 256; i++) {
        palette_rgb[i] = RGB(200, 205, 212);
    }
    palette_rgb[0] = RGB(0, 0, 0);
    palette_rgb[10] = RGB(12, 14, 18);
    palette_rgb[11] = RGB(248, 250, 252);
    palette_rgb[14] = RGB(28, 34, 44);
    palette_rgb[0x14] = RGB(190, 198, 210);
    palette_rgb[0x64] = RGB(130, 195, 255);
    palette_rgb[0xca] = RGB(210, 216, 224);
    palette_rgb[0xdc] = RGB(255, 222, 60);
    palette_rgb[0xe0] = RGB(230, 48, 42);
    palette_ready = 1;
}

void hud_set_palette(UINT start, UINT entries, const RGBQUAD *colors)
{
    UINT i;

    ensure_default_palette();
    if (colors == NULL) {
        return;
    }
    for (i = 0; i < entries && start + i < 256; i++) {
        palette_rgb[start + i] = RGB(colors[i].rgbRed, colors[i].rgbGreen, colors[i].rgbBlue);
    }
}

COLORREF hud_palette_rgb(int index)
{
    ensure_default_palette();
    if (index < 0 || index >= 256) {
        return RGB(248, 250, 252);
    }
    return palette_rgb[index];
}

/* Font probing & cache -------------------------------------------------------------------------------------------- */

static int CALLBACK font_exists_cb(const LOGFONTA *lf, const TEXTMETRICA *tm, DWORD type, LPARAM param)
{
    (void)lf;
    (void)tm;
    (void)type;
    *(int *)param = 1;
    return 0;
}

static int font_installed(HDC dc, const char *face)
{
    LOGFONTA lf;
    int found = 0;

    memset(&lf, 0, sizeof(lf));
    lf.lfCharSet = DEFAULT_CHARSET;
    copy_str(lf.lfFaceName, sizeof(lf.lfFaceName), face);
    EnumFontFamiliesExA(dc, &lf, font_exists_cb, (LPARAM)&found, 0);
    return found;
}

static void probe_fonts(void)
{
    HDC dc;

    if (fonts_probed) {
        return;
    }
    fonts_probed = 1;
    dc = GetDC(NULL);
    if (dc != NULL) {
        if (font_installed(dc, "Bahnschrift")) {
            copy_str(ui_font_face, sizeof(ui_font_face), "Bahnschrift");
        } else if (font_installed(dc, "Segoe UI")) {
            copy_str(ui_font_face, sizeof(ui_font_face), "Segoe UI");
        } else {
            copy_str(ui_font_face, sizeof(ui_font_face), "Arial");
        }

        if (font_installed(dc, "Bahnschrift")) {
            copy_str(display_font_face, sizeof(display_font_face), "Bahnschrift");
        } else if (font_installed(dc, "Arial Black")) {
            copy_str(display_font_face, sizeof(display_font_face), "Arial Black");
        } else {
            copy_str(display_font_face, sizeof(display_font_face), "Arial");
        }

        if (font_installed(dc, "Segoe UI")) {
            copy_str(letter_font_face, sizeof(letter_font_face), "Segoe UI");
        } else if (font_installed(dc, "Georgia")) {
            copy_str(letter_font_face, sizeof(letter_font_face), "Georgia");
        } else {
            copy_str(letter_font_face, sizeof(letter_font_face), "Arial");
        }
        ReleaseDC(NULL, dc);
    } else {
        copy_str(ui_font_face, sizeof(ui_font_face), "Arial");
        copy_str(display_font_face, sizeof(display_font_face), "Arial");
        copy_str(letter_font_face, sizeof(letter_font_face), "Arial");
    }
}

const char *hud_font_face(void)
{
    probe_fonts();
    return ui_font_face;
}

static HFONT get_cached_font(int style, int height, int weight, int italic, int width)
{
    int i;
    const char *face;
    HFONT handle;

    probe_fonts();
    if (height < 8) {
        height = 8;
    }
    for (i = 0; i < font_cache_count; i++) {
        if (font_cache[i].style == style && font_cache[i].height == height && font_cache[i].weight == weight
            && font_cache[i].italic == italic && font_cache[i].width == width) {
            return font_cache[i].handle;
        }
    }
    if (style == HUD_FONT_DISPLAY_MONO || style == HUD_FONT_DISPLAY_COLOR) {
        face = display_font_face;
    } else if (style == HUD_FONT_LETTER || style == HUD_FONT_LETTER_SMALL) {
        face = letter_font_face;
    } else {
        face = ui_font_face;
    }
    handle = CreateFontA(-height, width, 0, 0, weight, italic ? TRUE : FALSE, FALSE, FALSE, ANSI_CHARSET,
                         OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, face);
    if (handle == NULL) {
        return (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    }
    if (font_cache_count >= FONT_CACHE_SIZE) {
        DeleteObject(font_cache[0].handle);
        memmove(&font_cache[0], &font_cache[1], (FONT_CACHE_SIZE - 1) * sizeof(font_cache[0]));
        font_cache_count--;
    }
    font_cache[font_cache_count].style = style;
    font_cache[font_cache_count].height = height;
    font_cache[font_cache_count].weight = weight;
    font_cache[font_cache_count].italic = italic;
    font_cache[font_cache_count].width = width;
    font_cache[font_cache_count].handle = handle;
    font_cache_count++;
    return handle;
}

/* Surfaces -------------------------------------------------------------------------------------------------------- */

static struct hud_surface *find_surface(HWND window, int create)
{
    int i, empty = -1;

    if (window == NULL) {
        return NULL;
    }
    for (i = 0; i < HUD_WINDOWS; i++) {
        if (surfaces[i].window == window) {
            return &surfaces[i];
        }
        if (empty < 0 && surfaces[i].window == NULL) {
            empty = i;
        }
    }
    if (create && empty >= 0) {
        memset(&surfaces[empty], 0, sizeof(surfaces[empty]));
        surfaces[empty].window = window;
        surfaces[empty].topbar.highlighted_row = -1;
        return &surfaces[empty];
    }
    return NULL;
}

static int ensure_items(struct hud_item **items, int *capacity, int needed)
{
    int next_cap;
    struct hud_item *grown;

    if (needed <= *capacity) {
        return 1;
    }
    if (needed > HUD_MAX_ITEMS) {
        needed = HUD_MAX_ITEMS;
    }
    next_cap = *capacity > 0 ? *capacity : 64;
    while (next_cap < needed) {
        next_cap *= 2;
    }
    if (next_cap > HUD_MAX_ITEMS) {
        next_cap = HUD_MAX_ITEMS;
    }
    grown = (struct hud_item *)realloc(*items, (size_t)next_cap * sizeof(struct hud_item));
    if (grown == NULL) {
        return 0;
    }
    *items = grown;
    *capacity = next_cap;
    return 1;
}

/* Pixels of the page on top of boxes ------------------------------------------------------------------------------ */

static int clip_to_page(int *x, int *y, int *right, int *bottom)
{
    *x = clamp_int(*x, 0, PAGE_WIDTH);
    *y = clamp_int(*y, 0, PAGE_HEIGHT);
    *right = clamp_int(*right, 0, PAGE_WIDTH);
    *bottom = clamp_int(*bottom, 0, PAGE_HEIGHT);
    return *x < *right && *y < *bottom;
}

/* Without `from` there are no marks. */
static void copy_all_on_top(unsigned char **to, const unsigned char *from)
{
    if (from == NULL) {
        free(*to);
        *to = NULL;
        return;
    }
    if (*to == NULL) {
        *to = (unsigned char *)malloc(PAGE_WIDTH * PAGE_HEIGHT);
    }
    if (*to != NULL) {
        memcpy(*to, from, PAGE_WIDTH * PAGE_HEIGHT);
    }
}

static void on_top_has_changed(struct hud_surface *s, int left, int top, int right, int bottom)
{
    RECT part, both;

    SetRect(&part, left, top, right, bottom);
    UnionRect(&both, &s->on_top_changed, &part);
    s->on_top_changed = both;
}

/* Makes the marks of the whole page those of `from`. */
static void replace_on_top(struct hud_surface *s, const unsigned char *from)
{
    if (s->on_top != NULL || from != NULL) {
        copy_all_on_top(&s->on_top, from);
        on_top_has_changed(s, 0, 0, PAGE_WIDTH, PAGE_HEIGHT);
    }
}

/* Takes bits off the marks of a rectangle. */
static void clear_part_bits(struct hud_surface *s, int bits, int x, int y, int width, int height)
{
    int column, right = x + width, bottom = y + height;

    if (s->on_top == NULL || !clip_to_page(&x, &y, &right, &bottom)) {
        return;
    }
    for (; y < bottom; y++) {
        for (column = x; column < right; column++) {
            if ((s->on_top[y * PAGE_WIDTH + column] & bits) != 0) {
                s->on_top[y * PAGE_WIDTH + column] &= (unsigned char)~bits;
                on_top_has_changed(s, column, y, column + 1, y + 1);
            }
        }
    }
}

/* Makes the marks of a rectangle those of `from`; without `from` there are none. */
static void replace_part_on_top(struct hud_surface *s, const unsigned char *from, int x, int y, int width, int height)
{
    static const unsigned char none[PAGE_WIDTH];
    int right = x + width, bottom = y + height;

    if ((s->on_top == NULL && from == NULL) || !clip_to_page(&x, &y, &right, &bottom)) {
        return;
    }
    if (s->on_top == NULL) {
        s->on_top = (unsigned char *)calloc(PAGE_WIDTH, PAGE_HEIGHT);
        if (s->on_top == NULL) {
            return;
        }
    }
    for (; y < bottom; y++) {
        unsigned char *row = s->on_top + y * PAGE_WIDTH + x;
        const unsigned char *source = from != NULL ? from + y * PAGE_WIDTH + x : none;
        if (memcmp(row, source, (size_t)(right - x)) != 0) {
            memcpy(row, source, (size_t)(right - x));
            on_top_has_changed(s, x, y, right, y + 1);
        }
    }
}

/* An icon comes over what the game drew there. Boxes stay below both, since an icon has see-through pixels. */
static void lower_part_on_top(struct hud_surface *s, int x, int y, int width, int height)
{
    int column, right = x + width, bottom = y + height;

    if (s->on_top == NULL || !clip_to_page(&x, &y, &right, &bottom)) {
        return;
    }
    for (; y < bottom; y++) {
        for (column = x; column < right; column++) {
            if ((s->on_top[y * PAGE_WIDTH + column] & ON_ICONS) != 0) {
                s->on_top[y * PAGE_WIDTH + column] ^= ON_ICONS | ON_BOXES;
                on_top_has_changed(s, column, y, column + 1, y + 1);
            }
        }
    }
}

static void hud_clear_marks(HWND window, int x, int y, int width, int height)
{
    struct hud_surface *s = find_surface(window, 0);

    if (s != NULL) {
        clear_part_bits(s, ON_BOXES | ON_ICONS, x, y, width, height); /* an overlay goes on hiding what lies under it */
    }
}

static void free_snapshot(struct hud_snapshot *snap)
{
    free(snap->on_top);
    free(snap->items);
    memset(snap, 0, sizeof(*snap));
}

void hud_close_window(HWND window)
{
    struct hud_surface *s = find_surface(window, 0);
    int i;

    if (s != NULL) {
        free(s->items);
        free(s->on_top);
        free_snapshot(&s->saved_screen);
        free_snapshot(&s->shown);
        for (i = 0; i < HUD_SAVE_DEPTH; i++) {
            free_snapshot(&s->saved_areas[i]);
        }
        memset(s, 0, sizeof(*s));
    }
}

void hud_clear(HWND window)
{
    struct hud_surface *s;

    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 1);
    if (s == NULL) {
        return;
    }
    s->count = 0;
    replace_on_top(s, NULL);
    s->topbar.mode = HUD_TOPBAR_NONE;
    s->topbar.open_menu = 0;
    s->topbar.highlighted_row = -1;
    s->topbar.row_count = 0;
}

static int item_covered_by_rect(const struct hud_item *it, int rx, int ry, int rw, int rh)
{
    int cx, cy;
    int rx2 = rx + rw, ry2 = ry + rh;

    if (rw <= 0 || rh <= 0) {
        return 0;
    }
    if (it->kind == HUD_ITEM_ICON) {
        return it->x >= rx && it->y >= ry && it->x + it->w <= rx2 && it->y + it->h <= ry2; /* else see cover_icons */
    }
    if (it->kind == HUD_ITEM_TEXT || it->kind == HUD_ITEM_PITBOARD) {
        cx = it->x + it->w / 2;
        cy = it->y + it->h / 2;
        return cx >= rx && cx < rx2 && cy >= ry && cy < ry2;
    }
    /* For rectangular primitives, prune if center is inside rect and size isn't much larger than the cleared rect. */
    cx = it->x + it->w / 2;
    cy = it->y + it->h / 2;
    if (cx >= rx && cx < rx2 && cy >= ry && cy < ry2) {
        if (it->w <= rw + 12 && it->h <= rh + 12) {
            return 1;
        }
    }
    /* Or exact/near-exact rect match. */
    if (abs(it->x - rx) <= 4 && abs(it->y - ry) <= 4 && abs(it->w - rw) <= 8 && abs(it->h - rh) <= 8) {
        return 1;
    }
    return 0;
}

/* Takes away the items that a new one replaces, but those of kept_kind. What the game drew into its page there stays. */
static void remove_items_but(HWND window, int x, int y, int width, int height, int kept_kind)
{
    struct hud_surface *s;
    int i, out = 0;

    if (!hud_any_modern_option() || width <= 0 || height <= 0) {
        return;
    }
    s = find_surface(window, 0);
    if (s == NULL) {
        return;
    }
    if (x <= 0 && y <= 0 && width >= 640 && height >= 459) {
        hud_clear(window);
        return;
    }
    if (x <= 0 && y <= 20 && width >= 640 && height >= 430) {
        /* Full page backdrop loaded below top bar: clear page items, preserve top bar state if y >= 20. */
        if (y == 0) {
            s->topbar.mode = HUD_TOPBAR_NONE;
            s->topbar.open_menu = 0;
        }
        s->count = 0;
        replace_on_top(s, NULL);
        return;
    }
    for (i = 0; i < s->count; i++) {
        if ((int)s->items[i].kind == kept_kind || !item_covered_by_rect(&s->items[i], x, y, width, height)) {
            if (out != i) {
                s->items[out] = s->items[i];
            }
            out++;
        }
    }
    s->count = out;
}

static void remove_items(HWND window, int x, int y, int width, int height)
{
    remove_items_but(window, x, y, width, height, 0);
}

static struct hud_item *append_item(HWND window, enum hud_item_kind kind);

/* Call when the game has drawn over this rectangle. An icon that lies only partly under it is still there and must not
 * show through. When the game brings back the saved page instead (restored), icons of that page may. The answer is 1 if
 * something had to be covered.
 */
static int cover_icons(HWND window, int x, int y, int width, int height, int restored)
{
    struct hud_surface *s = find_surface(window, 0);
    int i, k;

    for (i = 0; s != NULL && i < s->count; i++) {
        const struct hud_item *it = &s->items[i];
        if (it->kind == HUD_ITEM_ICON && it->x < x + width && it->x + it->w > x && it->y < y + height
            && it->y + it->h > y) {
            struct hud_item *cover;
            for (k = 0; restored && s->saved_screen.valid && k < s->saved_screen.count; k++) {
                const struct hud_item *saved = &s->saved_screen.items[k];
                if (saved->kind == HUD_ITEM_ICON && saved->x == it->x && saved->y == it->y && saved->b == it->b) {
                    break;
                }
            }
            if (restored && s->saved_screen.valid && k < s->saved_screen.count) {
                continue;
            }
            cover = append_item(window, HUD_ITEM_COVER);
            if (cover != NULL) {
                cover->x = x;
                cover->y = y;
                cover->w = width;
                cover->h = height;
            }
            return cover != NULL;
        }
    }
    return 0;
}

/* The icons of the saved page that lie partly in this rectangle come back over the cover. */
static void raise_saved_icons(struct hud_surface *s, int x, int y, int width, int height)
{
    int i, k, left = s->count;

    for (i = 0; left > 0; left--) {
        struct hud_item it = s->items[i];
        int found = 0;
        if (it.kind == HUD_ITEM_ICON && it.x < x + width && it.x + it.w > x && it.y < y + height && it.y + it.h > y) {
            for (k = 0; k < s->saved_screen.count && !found; k++) {
                const struct hud_item *saved = &s->saved_screen.items[k];
                found = saved->kind == HUD_ITEM_ICON && saved->x == it.x && saved->y == it.y && saved->b == it.b;
            }
        }
        if (found) {
            memmove(&s->items[i], &s->items[i + 1], (size_t)(s->count - 1 - i) * sizeof(it));
            s->items[s->count - 1] = it;
        } else {
            i++;
        }
    }
}

void hud_clear_rect(HWND window, int x, int y, int width, int height)
{
    struct hud_surface *s = find_surface(window, 0);

    remove_items(window, x, y, width, height);
    if (s != NULL) {
        clear_part_bits(s, ON_BOXES | ON_ICONS, x, y, width, height); /* an overlay goes on hiding what lies under it */
    }
    if (width > 0 && height > 0) {
        cover_icons(window, x, y, width, height, 0);
    }
}

void hud_save_screen(HWND window)
{
    struct hud_surface *s;

    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 1);
    if (s == NULL) {
        return;
    }
    if (s->count > 0 && !ensure_items(&s->saved_screen.items, &s->saved_screen.capacity, s->count)) {
        return;
    }
    s->saved_screen.valid = 1;
    s->saved_screen.count = s->count;
    if (s->count > 0) {
        memcpy(s->saved_screen.items, s->items, (size_t)s->count * sizeof(s->items[0]));
    }
    copy_all_on_top(&s->saved_screen.on_top, s->on_top);
    s->saved_screen.topbar = s->topbar;
}

void hud_restore_screen(HWND window)
{
    struct hud_surface *s;

    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 0);
    if (s == NULL || !s->saved_screen.valid) {
        return;
    }
    if (s->saved_screen.count > 0 && !ensure_items(&s->items, &s->capacity, s->saved_screen.count)) {
        return;
    }
    s->count = s->saved_screen.count;
    if (s->count > 0) {
        memcpy(s->items, s->saved_screen.items, (size_t)s->count * sizeof(s->items[0]));
    }
    replace_on_top(s, s->saved_screen.on_top);
    s->topbar = s->saved_screen.topbar;
    s->topbar.open_menu = 0;
    s->topbar.highlighted_row = -1;
}

void hud_restore_area(HWND window, int x, int y, int width, int height)
{
    struct hud_surface *s;
    int i, covered;

    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 0);
    if (s == NULL) {
        return;
    }
    remove_items(window, x, y, width + 1, height + 1);
    covered = cover_icons(window, x, y, width + 1, height + 1, 1);
    if (!s->saved_screen.valid) {
        return;
    }
    replace_part_on_top(s, s->saved_screen.on_top, x, y, width + 1, height + 1);
    if (covered) {
        raise_saved_icons(s, x, y, width + 1, height + 1);
    }
    for (i = 0; i < s->saved_screen.count && s->count < HUD_MAX_ITEMS; i++) {
        if (item_covered_by_rect(&s->saved_screen.items[i], x, y, width + 1, height + 1)) {
            if (!ensure_items(&s->items, &s->capacity, s->count + 1)) {
                break;
            }
            s->items[s->count++] = s->saved_screen.items[i];
        }
    }
}

void hud_save_area(HWND window, int x, int y, int width, int height)
{
    struct hud_surface *s;
    struct hud_snapshot *slot;

    (void)x;
    (void)y;
    (void)width;
    (void)height;
    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 1);
    if (s == NULL) {
        return;
    }
    if (s->area_depth >= HUD_SAVE_DEPTH) {
        free_snapshot(&s->saved_areas[0]);
        memmove(&s->saved_areas[0], &s->saved_areas[1], (HUD_SAVE_DEPTH - 1) * sizeof(s->saved_areas[0]));
        memset(&s->saved_areas[HUD_SAVE_DEPTH - 1], 0, sizeof(s->saved_areas[0]));
        s->area_depth = HUD_SAVE_DEPTH - 1;
    }
    slot = &s->saved_areas[s->area_depth];
    if (s->count > 0 && !ensure_items(&slot->items, &slot->capacity, s->count)) {
        return;
    }
    s->area_depth++;
    slot->valid = 1;
    slot->count = s->count;
    if (s->count > 0) {
        memcpy(slot->items, s->items, (size_t)s->count * sizeof(s->items[0]));
    }
    copy_all_on_top(&slot->on_top, s->on_top);
    slot->topbar = s->topbar;
}

void hud_restore_saved_area(HWND window)
{
    struct hud_surface *s;
    struct hud_snapshot *slot;

    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 0);
    if (s == NULL || s->area_depth <= 0) {
        return;
    }
    slot = &s->saved_areas[--s->area_depth];
    if (!slot->valid) {
        return;
    }
    if (slot->count > 0 && !ensure_items(&s->items, &s->capacity, slot->count)) {
        return;
    }
    s->count = slot->count;
    if (s->count > 0) {
        memcpy(s->items, slot->items, (size_t)s->count * sizeof(s->items[0]));
    }
    replace_on_top(s, slot->on_top);
    s->topbar.mode = slot->topbar.mode;
    s->topbar.open_menu = 0;
    s->topbar.highlighted_row = -1;
}

void hud_discard_saved_area(HWND window)
{
    struct hud_surface *s;

    if (!hud_any_modern_option()) {
        return;
    }
    s = find_surface(window, 0);
    if (s != NULL && s->area_depth > 0) {
        s->area_depth--;
    }
}

static struct hud_item *append_item(HWND window, enum hud_item_kind kind)
{
    struct hud_surface *s = find_surface(window, 1);
    struct hud_item *it;

    if (s == NULL) {
        return NULL;
    }
    if (s->count >= HUD_MAX_ITEMS) {
        memmove(&s->items[0], &s->items[1], (HUD_MAX_ITEMS - 1) * sizeof(s->items[0]));
        s->count = HUD_MAX_ITEMS - 1;
    } else if (!ensure_items(&s->items, &s->capacity, s->count + 1)) {
        return NULL;
    }
    it = &s->items[s->count++];
    memset(it, 0, sizeof(*it));
    it->kind = kind;
    return it;
}

/* Top bar & dropdown menu state ----------------------------------------------------------------------------------- */

void hud_topbar_reset(HWND window)
{
    struct hud_surface *s = find_surface(window, 1);

    if (s == NULL) {
        return;
    }
    s->topbar.mode = HUD_TOPBAR_NONE;
    s->topbar.center_text[0] = '\0';
    s->topbar.cash_text[0] = '\0';
    s->topbar.open_menu = 0;
    s->topbar.highlighted_row = -1;
    s->topbar.row_count = 0;
}

void hud_topbar_set_strip(HWND window)
{
    struct hud_surface *s = find_surface(window, 1);

    if (s == NULL) {
        return;
    }
    if (s->topbar.mode == HUD_TOPBAR_NONE) {
        s->topbar.mode = HUD_TOPBAR_TITLE;
    }
    s->topbar.center_text[0] = '\0';
    s->topbar.cash_text[0] = '\0';
}

void hud_topbar_set_menu_titles(HWND window, const char *file_label, const char *options_label, const char *help_label)
{
    struct hud_surface *s = find_surface(window, 1);

    if (s == NULL) {
        return;
    }
    s->topbar.mode = HUD_TOPBAR_MENU;
    s->topbar.title_underline[0] = strip_mnemonic(file_label ? file_label : "File", s->topbar.titles[0], sizeof(s->topbar.titles[0]));
    s->topbar.title_underline[1] = strip_mnemonic(options_label ? options_label : "Options", s->topbar.titles[1], sizeof(s->topbar.titles[1]));
    s->topbar.title_underline[2] = strip_mnemonic(help_label ? help_label : "Help", s->topbar.titles[2], sizeof(s->topbar.titles[2]));
    if (s->topbar.title_underline[0] < 0) s->topbar.title_underline[0] = 0;
    if (s->topbar.title_underline[1] < 0) s->topbar.title_underline[1] = 0;
    if (s->topbar.title_underline[2] < 0) s->topbar.title_underline[2] = 0;
}

void hud_topbar_set_title(HWND window, const char *title)
{
    struct hud_surface *s = find_surface(window, 1);

    if (s == NULL) {
        return;
    }
    s->topbar.mode = HUD_TOPBAR_TITLE;
    copy_str(s->topbar.center_text, sizeof(s->topbar.center_text), title);
    s->topbar.cash_text[0] = '\0';
}

void hud_topbar_set_next_race(HWND window, const char *prefix, const char *track_name)
{
    struct hud_surface *s = find_surface(window, 1);

    if (s == NULL) {
        return;
    }
    if (s->topbar.mode == HUD_TOPBAR_NONE) {
        s->topbar.mode = HUD_TOPBAR_MENU;
    }
    snprintf(s->topbar.center_text, sizeof(s->topbar.center_text), "%s %s",
             prefix ? prefix : "", track_name ? track_name : "");
}

void hud_topbar_set_cash(HWND window, const char *cash_text)
{
    struct hud_surface *s = find_surface(window, 1);

    if (s == NULL) {
        return;
    }
    copy_str(s->topbar.cash_text, sizeof(s->topbar.cash_text), cash_text);
}

void hud_dropdown_open(HWND window, int menu_number, const char *joined_lines)
{
    struct hud_surface *s = find_surface(window, 1);
    const char *p = joined_lines;
    int game_row = 0;

    if (s == NULL || joined_lines == NULL) {
        return;
    }
    s->topbar.open_menu = menu_number;
    s->topbar.highlighted_row = -1;
    s->topbar.row_count = 0;
    while (*p != '@' && s->topbar.row_count < MAX_MENU_ROWS) {
        if (*p == '~') {
            struct hud_dropdown_row *r = &s->topbar.rows[s->topbar.row_count++];
            memset(r, 0, sizeof(*r));
            r->is_separator = 1;
            r->game_row = -1;
            r->underline_index = -1;
            p += 2;
        } else if (*p != '\0') {
            struct hud_dropdown_row *r = &s->topbar.rows[s->topbar.row_count++];
            memset(r, 0, sizeof(*r));
            r->is_separator = 0;
            r->game_row = game_row++;
            r->underline_index = strip_mnemonic(p, r->text, sizeof(r->text));
            p += strlen(p) + 1;
        } else {
            p++;
        }
    }
}

void hud_dropdown_set_row_rect(HWND window, int row, int left, int top, int right, int bottom)
{
    struct hud_surface *s = find_surface(window, 0);
    int i;

    if (s == NULL) {
        return;
    }
    for (i = 0; i < s->topbar.row_count; i++) {
        if (!s->topbar.rows[i].is_separator && s->topbar.rows[i].game_row == row) {
            SetRect(&s->topbar.rows[i].game_rect, left, top, right, bottom);
            return;
        }
    }
}

void hud_dropdown_set_highlight(HWND window, int row)
{
    struct hud_surface *s = find_surface(window, 0);

    if (s != NULL) {
        s->topbar.highlighted_row = (row >= 0 && row < MAX_MENU_ROWS) ? row : -1;
    }
}

void hud_dropdown_close(HWND window)
{
    struct hud_surface *s = find_surface(window, 0);

    if (s != NULL) {
        s->topbar.open_menu = 0;
        s->topbar.highlighted_row = -1;
        s->topbar.row_count = 0;
    }
}

int hud_dropdown_is_open(HWND window)
{
    struct hud_surface *s = find_surface(window, 0);

    return s != NULL && s->topbar.open_menu > 0 && s->topbar.row_count > 0;
}

/* Boxes and panels that the game draws on ------------------------------------------------------------------------- */

static int is_shown_icon(const struct hud_item *it)
{
    return it->kind == HUD_ITEM_ICON && option(OPTION_VECTOR_UI) && (it->c == ICON_PLATE_TEXT || option(OPTION_MODERN_ICONS));
}

static int is_box(const struct hud_item *it)
{
    return it->kind == HUD_ITEM_PANEL_BOX || it->kind == HUD_ITEM_SHADED_BOX;
}

void hud_drawn_on_page(HWND window, int x, int y, int width, int height, const unsigned char *pixels, int pitch, int step)
{
    struct hud_surface *s;
    int left = x, top = y, right = x + width, bottom = y + height;
    int i, column, row, k;

    if (!option(OPTION_VECTOR_UI) || !clip_to_page(&left, &top, &right, &bottom)) {
        return;
    }
    s = find_surface(window, 0);
    if (s == NULL) {
        return;
    }
    for (i = 0; i < s->count; i++) {
        const struct hud_item *it = &s->items[i];
        if (((is_box(it) && option(OPTION_MODERN_FONTS)) || is_shown_icon(it)) && left < it->x + it->w && right > it->x && top < it->y + it->h && bottom > it->y) {
            break;
        }
    }
    if (i == s->count) {
        return; /* nothing there to be on top of, as for the cars of the race */
    }
    if (s->on_top == NULL) {
        s->on_top = (unsigned char *)calloc(PAGE_WIDTH, PAGE_HEIGHT);
        if (s->on_top == NULL) {
            return;
        }
    }
    for (row = top; row < bottom; row++) {
        for (column = left; column < right; column++) {
            int drawn = pixels == NULL;
            for (k = 0; k < step && !drawn; k++) {
                drawn = pixels[(row - y) * pitch + (column - x) * step + k] != 0;
            }
            if (drawn && (s->on_top[row * PAGE_WIDTH + column] & ON_ICONS) == 0) {
                s->on_top[row * PAGE_WIDTH + column] &= ~ON_BOXES;
                s->on_top[row * PAGE_WIDTH + column] |= ON_ICONS;
                on_top_has_changed(s, column, row, column + 1, row + 1);
            }
        }
    }
}

/* Is the item nowhere to be seen under the picture of hud_add_overlay? */
static int is_hidden(const struct hud_surface *s, const struct hud_item *it, int x, int y, int width, int height,
                     const unsigned char *pixels, int pitch)
{
    int left = it->x, top = it->y, right = it->x + it->w, bottom = it->y + it->h, column, row;

    if (!clip_to_page(&left, &top, &right, &bottom)) {
        return 0;
    }
    for (row = top; row < bottom; row++) {
        for (column = left; column < right; column++) {
            if (it->kind == HUD_ITEM_OVERLAY && (s->on_top == NULL || (s->on_top[row * PAGE_WIDTH + column] & it->a) == 0)) {
                continue;
            }
            if (column < x || column >= x + width || row < y || row >= y + height
                || pixels[(row - y) * pitch + column - x] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

/* Does a solid pixel of the picture lie on the item? */
static int is_touched(const struct hud_item *it, int x, int y, int width, int height, const unsigned char *pixels, int pitch)
{
    int left = max(it->x, x), top = max(it->y, y), right = min(it->x + it->w, x + width);
    int bottom = min(it->y + it->h, y + height), column, row;

    if (!clip_to_page(&left, &top, &right, &bottom)) {
        return 0;
    }
    for (row = top; row < bottom; row++) {
        for (column = left; column < right; column++) {
            if (pixels[(row - y) * pitch + column - x] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

static int overlay_bits(const struct hud_item *items, int count)
{
    int i, bits = 0;

    for (i = 0; i < count; i++) {
        bits |= items[i].kind == HUD_ITEM_OVERLAY ? items[i].a : 0;
    }
    return bits;
}

void hud_add_overlay(HWND window, int x, int y, int width, int height, const unsigned char *pixels, int pitch)
{
    struct hud_surface *s;
    struct hud_item *it;
    int left = x, top = y, right = x + width, bottom = y + height;
    int i, column, row, bit, used, out = 0, opaque = 0;

    if (!hud_any_modern_option() || !clip_to_page(&left, &top, &right, &bottom)) {
        return;
    }
    for (row = top; row < bottom; row++) {
        for (column = left; column < right; column++) {
            opaque += pixels[(row - y) * pitch + column - x] != 0;
        }
    }
    if (opaque * 100 >= (right - left) * (bottom - top) * 95) {
        hud_clear_rect(window, x, y, width, height); /* a page or a photograph with a few black specks */
        return;
    }
    s = find_surface(window, 0);
    if (s == NULL) {
        return;
    }
    for (i = 0; i < s->count; i++) {
        if (!is_hidden(s, &s->items[i], x, y, width, height, pixels, pitch)) {
            s->items[out++] = s->items[i];
        }
    }
    s->count = out;
    if (opaque == 0 || out == 0) {
        return; /* nothing to hide, as for the strip below the track */
    }
    if (s->on_top == NULL) {
        s->on_top = (unsigned char *)calloc(PAGE_WIDTH, PAGE_HEIGHT);
        if (s->on_top == NULL) {
            return;
        }
    }
    used = overlay_bits(s->items, s->count) | overlay_bits(s->saved_screen.items, s->saved_screen.count);
    for (bit = FIRST_OVERLAY; bit < LAST_OVERLAY && (used & bit) != 0; bit <<= 1) {
    }
    if ((used & bit) != 0) {
        /* No bit is free, and to share one would hide what came between two overlays. What lies partly under this picture
         * goes as a whole instead. The game never has so many on a page. */
        for (i = 0, out = 0; i < s->count; i++) {
            if (s->items[i].kind == HUD_ITEM_OVERLAY || !is_touched(&s->items[i], x, y, width, height, pixels, pitch)) {
                s->items[out++] = s->items[i];
            }
        }
        s->count = out;
        return;
    }
    clear_part_bits(s, bit, 0, 0, PAGE_WIDTH, PAGE_HEIGHT); /* left by an overlay that is gone */
    it = append_item(window, HUD_ITEM_OVERLAY);
    if (it == NULL) {
        return;
    }
    it->x = left;
    it->y = top;
    it->w = right - left;
    it->h = bottom - top;
    it->a = bit;
    for (row = top; row < bottom; row++) {
        for (column = left; column < right; column++) {
            if (pixels[(row - y) * pitch + column - x] != 0) {
                s->on_top[row * PAGE_WIDTH + column] |= (unsigned char)bit;
            }
        }
    }
    on_top_has_changed(s, left, top, right, bottom);
}

/* Primitive recorders --------------------------------------------------------------------------------------------- */

void hud_add_text(HWND window, const char *text, int x, int y, int orig_width, int font, int palette_colour,
                  int underline_index)
{
    struct hud_item *it;

    if (text == NULL || text[0] == '\0') {
        return;
    }
    it = append_item(window, HUD_ITEM_TEXT);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = orig_width > 0 ? orig_width : 8;
    it->h = (font == HUD_FONT_DISPLAY_MONO || font == HUD_FONT_DISPLAY_COLOR) ? 26
          : (font == HUD_FONT_HEADING || font == HUD_FONT_HEADING_BOLD || font == HUD_FONT_HEADING_SHADOW
             || font == HUD_FONT_TITLE_ALT) ? 18 : 15;
    it->a = font;
    it->b = underline_index;
    it->rgb1 = hud_palette_rgb(palette_colour);
    copy_str(it->text, sizeof(it->text), text);
}

void hud_add_pitboard_text(HWND window, const char *text, int x, int y, int width, int height)
{
    struct hud_item *it;

    if (text == NULL || text[0] == '\0') {
        return;
    }
    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_PITBOARD);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    copy_str(it->text, sizeof(it->text), text);
}

void hud_add_glass_button(HWND window, int x, int y, int width, int height, int pressed, int focused, int dimmed,
                          const char *label, int text_x, int text_y, int font, int underline_x, int underline_w,
                          int centered)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_GLASS_BUTTON);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = (pressed ? 1 : 0) | (focused ? 2 : 0) | (dimmed ? 4 : 0) | (centered ? 8 : 0);
    it->b = font;
    it->c = text_x;
    it->d = text_y;
    it->e = underline_x;
    it->f = underline_w;
    copy_str(it->text, sizeof(it->text), label);
}

void hud_add_toggle_button(HWND window, int x, int y, int width, int height, int checked, int dimmed,
                           const char *label, int text_x, int text_y, int underline_x, int underline_w)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_TOGGLE_BUTTON);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = (checked ? 1 : 0) | (dimmed ? 2 : 0);
    it->c = text_x;
    it->d = text_y;
    it->e = underline_x;
    it->f = underline_w;
    copy_str(it->text, sizeof(it->text), label);
}

void hud_add_small_button(HWND window, int x, int y, int width, int height, int icon_kind, int pressed)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_SMALL_BUTTON);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = icon_kind;
    it->b = pressed ? 1 : 0;
}

void hud_add_dropdown_button(HWND window, int x, int y, int width, int height, const char *label)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_DROPDOWN_BUTTON);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    copy_str(it->text, sizeof(it->text), label);
}

void hud_add_car_strip(HWND window, int x, int y, int width, int height)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_CAR_STRIP);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
}

void hud_add_picture_frame(HWND window, int x, int y, int width, int height, int pressed, int focused, int dimmed)
{
    struct hud_item *it;

    remove_items_but(window, x, y, width, height, HUD_ITEM_ICON); /* the icon inside came first */
    it = append_item(window, HUD_ITEM_PICTURE_FRAME);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = (pressed ? 1 : 0) | (focused ? 2 : 0) | (dimmed ? 4 : 0);
}

/* Like the picture of the original, an icon covers icons that were there. */
static void drop_icons(HWND window, int x, int y, int width, int height)
{
    struct hud_surface *s = find_surface(window, 0);
    int i, out = 0;

    if (s != NULL) {
        for (i = 0; i < s->count; i++) {
            const struct hud_item *old = &s->items[i];
            if (old->kind != HUD_ITEM_ICON || old->x < x || old->y < y || old->x + old->w > x + width
                || old->y + old->h > y + height) {
                if (out != i) {
                    s->items[out] = s->items[i];
                }
                out++;
            }
        }
        s->count = out;
    }
}

void hud_add_star(HWND window, int letter, int x, int y)
{
    drop_icons(window, x, y, 16, 16);
    hud_add_known_icon(window, ICON_STAR + letter - 0x80, ICON_PLATE_TEXT, "", x, y, 16, 16, 0);
}

/* A picture of the game is about to be drawn. If gpm2x has an icon for it, the icon takes its place and the answer is 1. */
int hud_add_icon(HWND window, const unsigned char *pixels, int x, int y, int width, int height, int lit)
{
    const struct icon_picture *picture;

    if (!option(OPTION_VECTOR_UI)) {
        return 0;
    }
    drop_icons(window, x, y, width, height);
    picture = option(OPTION_MODERN_ICONS) ? icon_find(pixels, width, height) : NULL;
    if (picture == NULL) {
        return 0; /* what it draws over a part of an icon, hud_drawn_on_page keeps on top */
    }
    if (picture->plate == ICON_PLATE_BUTTON) {
        hud_clear_marks(window, x, y, width, height); /* the page is seen through the plate, not what was drawn there */
    }
    return hud_add_known_icon(window, picture->icon, picture->plate, picture->label, x, y, width, height,
                                                 (picture->pressed ? 1 : 0) | (lit ? 2 : 0));
}

int hud_add_known_icon(HWND window, int icon, int plate, const char *label, int x, int y, int width, int height, int state)
{
    struct hud_item *it = append_item(window, HUD_ITEM_ICON);

    if (it == NULL) {
        return 0;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = state;
    it->b = icon;
    it->c = plate;
    lower_part_on_top(find_surface(window, 0), x, y, width, height);
    copy_str(it->text, sizeof(it->text), label);
    return 1;
}

void hud_add_page_icons(HWND window, const unsigned char *page, int x, int y, int width, int height)
{
    int count, i;
    const struct icon_place *place = icon_places(&count);

    if (!option(OPTION_VECTOR_UI)) {
        return;
    }
    for (i = 0; i < count; i++, place++) {
        if (place->x >= x && place->y >= y && place->x + place->width <= x + width && place->y + place->height <= y + height
            && icon_is_at(place, page)
            && hud_add_known_icon(window, place->icon, ICON_PLATE_PAGE, "", place->x, place->y, place->width, place->height, 0)) {
            struct hud_surface *s = find_surface(window, 0);
            s->items[s->count - 1].d = place->aside;
            s->items[s->count - 1].e = place->rows;
        }
    }
}

void hud_add_panel_box(HWND window, int x, int y, int width, int height, const char *title)
{
    struct hud_item *it;

    hud_clear_rect(window, x, y, width, height); /* with icons partly under it */
    it = append_item(window, HUD_ITEM_PANEL_BOX);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    copy_str(it->text, sizeof(it->text), title);
}

void hud_add_shaded_box(HWND window, int x, int y, int width, int height, int shade, int has_border,
                        int border_light_colour, int border_dark_colour)
{
    struct hud_item *it;

    hud_clear_rect(window, x, y, width, height); /* with icons partly under it */
    it = append_item(window, HUD_ITEM_SHADED_BOX);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = shade;
    it->b = has_border ? 1 : 0;
    it->rgb1 = hud_palette_rgb(border_light_colour);
    it->rgb2 = hud_palette_rgb(border_dark_colour);
}

void hud_add_bevel(HWND window, int left, int top, int right, int bottom, int dark_colour, int light_colour, int inset)
{
    struct hud_item *it;

    if (right <= left || bottom <= top) {
        return;
    }
    it = append_item(window, HUD_ITEM_BEVEL);
    if (it == NULL) {
        return;
    }
    it->x = left;
    it->y = top;
    it->w = right - left;
    it->h = bottom - top;
    it->a = inset ? 1 : 0;
    it->rgb1 = hud_palette_rgb(light_colour);
    it->rgb2 = hud_palette_rgb(dark_colour);
}

void hud_add_text_field(HWND window, int left, int top, int right, int bottom, int inset, int has_border, int has_bg,
                        const char *text, int text_x, int text_y, int cursor)
{
    struct hud_item *it;

    remove_items(window, left, top, right - left + 1, bottom - top + 1);
    it = append_item(window, HUD_ITEM_TEXT_FIELD);
    if (it == NULL) {
        return;
    }
    it->x = left;
    it->y = top;
    it->w = right - left;
    it->h = bottom - top;
    it->a = (inset ? 1 : 0) | (has_border ? 2 : 0) | (has_bg ? 4 : 0);
    it->c = text_x;
    it->d = text_y;
    it->e = cursor;
    copy_str(it->text, sizeof(it->text), text);
}

void hud_add_field_text(HWND window, int left, int top, int right, int bottom, const char *text, int text_x, int text_y,
                        int cursor)
{
    struct hud_surface *s;

    hud_add_text_field(window, left, top, right, bottom, 0, 0, 0, text, text_x, text_y, cursor);
    s = find_surface(window, 0);
    if (s != NULL && s->count > 0 && s->items[s->count - 1].kind == HUD_ITEM_TEXT_FIELD) {
        s->items[s->count - 1].a = FIELD_ONLY_TEXT;
    }
}

void hud_add_stat_bar(HWND window, int x, int y, int width, int height, int fill_milli, int right_to_left, int style,
                      int colour1, int colour2, int has_frame, const char *label, int label_x, int label_y)
{
    struct hud_item *it;

    remove_items(window, x - 2, y - 2, width + 4, height + 4);
    it = append_item(window, HUD_ITEM_STAT_BAR);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = clamp_int(fill_milli, 0, 1000);
    it->b = (right_to_left ? 1 : 0) | ((style & 3) << 1) | (has_frame ? 8 : 0);
    it->c = label_x;
    it->d = label_y;
    if (style == HUD_BAR_GRADIENT) {
        it->rgb1 = hud_palette_rgb(0x17);
        it->rgb2 = hud_palette_rgb(0x21);
    } else {
        it->rgb1 = hud_palette_rgb(colour1);
        it->rgb2 = hud_palette_rgb(colour2);
    }
    copy_str(it->text, sizeof(it->text), label);
}

void hud_add_tooltip(HWND window, int x, int y, int width, int height, const char *text)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_TOOLTIP);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    copy_str(it->text, sizeof(it->text), text);
}

void hud_add_menu_row(HWND window, int x, int y, int width, int height, int selected)
{
    struct hud_item *it;

    remove_items(window, x, y, width, height);
    it = append_item(window, HUD_ITEM_MENU_ROW);
    if (it == NULL) {
        return;
    }
    it->x = x;
    it->y = y;
    it->w = width;
    it->h = height;
    it->a = selected ? 1 : 0;
}

/* Reactive Top Bar Layout ----------------------------------------------------------------------------------------- */

static int approx_label_width(const char *text, int font_h)
{
    int len;

    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    len = (int)strlen(text);
    return max(font_h, (len * font_h * 56 + 50) / 100);
}

void hud_topbar_compute_layout(const RECT *client, const RECT *shown, int mode, const char *titles[3],
                               const char *center_text, const char *cash_text, struct hud_topbar_layout *out)
{
    int client_w, shown_h, bar_h, pad_x, item_pad, margin, x, i;
    int left_end = 0, cash_w = 0, center_w = 0, center_x, avail_left, avail_right;

    memset(out, 0, sizeof(*out));
    if (mode == HUD_TOPBAR_NONE || client == NULL || shown == NULL) {
        return;
    }
    client_w = client->right - client->left;
    shown_h = shown->bottom - shown->top;
    if (client_w <= 0 || shown_h <= 0) {
        return;
    }

    /* Flush vertically with GPM2's 21px top strip (y=0..20) so it never covers the icon bar at y=21. */
    bar_h = MulDiv(21, shown_h, 460);
    if (bar_h < 21) {
        bar_h = 21;
    }
    out->visible = 1;
    SetRect(&out->bar, client->left, shown->top, client->right, shown->top + bar_h);

    /* Balanced font height inside the reactive bar (scales comfortably from 1x up to 4K displays). */
    out->font_height = clamp_int((bar_h * 60) / 100, 12, 56);
    margin = clamp_int(client_w / 90, 6, 28);
    item_pad = clamp_int(out->font_height * 55 / 100, 6, 26);
    pad_x = clamp_int(out->font_height / 4, 2, 12);

    x = out->bar.left + margin;
    if (mode == HUD_TOPBAR_MENU) {
        out->show_menus = 1;
        for (i = 0; i < 3; i++) {
            const char *lbl = (titles && titles[i] && titles[i][0]) ? titles[i]
                            : (i == 0 ? "File" : i == 1 ? "Options" : "Help");
            int w = approx_label_width(lbl, out->font_height) + item_pad * 2;
            SetRect(&out->menu_rect[i], x, out->bar.top + 2, x + w, out->bar.bottom - 2);
            x += w + pad_x;
        }
        left_end = x + margin / 2;
    } else {
        left_end = out->bar.left + margin;
    }

    if (cash_text != NULL && cash_text[0] != '\0') {
        cash_w = approx_label_width(cash_text, out->font_height) + item_pad * 2;
        if (cash_w > client_w / 3) {
            cash_w = client_w / 3;
        }
        SetRect(&out->cash_rect, out->bar.right - margin - cash_w, out->bar.top + 2,
                out->bar.right - margin, out->bar.bottom - 2);
        out->show_cash = 1;
    }

    avail_left = left_end;
    avail_right = out->show_cash ? (out->cash_rect.left - margin) : (out->bar.right - margin);
    if (center_text != NULL && center_text[0] != '\0' && avail_right > avail_left + 24) {
        center_w = approx_label_width(center_text, out->font_height) + item_pad;
        /* Prefer true window center, then shift gently if narrow so it never collides with menus or cash. */
        center_x = out->bar.left + (client_w - center_w) / 2;
        if (center_x < avail_left) {
            center_x = avail_left;
        }
        if (center_x + center_w > avail_right) {
            center_x = max(avail_left, avail_right - center_w);
        }
        SetRect(&out->center_rect, center_x, out->bar.top, min(avail_right, center_x + center_w), out->bar.bottom);
        out->show_center = 1;
    }
}

static void compute_dropdown_rects(struct hud_topbar_state *tb, const struct hud_topbar_layout *lo, const RECT *client)
{
    int i, row_h, sep_h, max_w, total_h, left, top, y, pad_x;

    SetRectEmpty(&tb->dropdown_rect);
    if (tb->open_menu < 1 || tb->open_menu > 3 || tb->row_count <= 0 || !lo->visible) {
        return;
    }
    row_h = max(20, (lo->font_height * 165) / 100);
    sep_h = max(7, row_h / 3);
    pad_x = max(12, lo->font_height);
    max_w = max(130, (lo->font_height * 10));
    total_h = 8;
    for (i = 0; i < tb->row_count; i++) {
        if (tb->rows[i].is_separator) {
            total_h += sep_h;
        } else {
            int w = approx_label_width(tb->rows[i].text, lo->font_height) + pad_x * 2 + 12;
            if (w > max_w) {
                max_w = w;
            }
            total_h += row_h;
        }
    }
    left = lo->menu_rect[tb->open_menu - 1].left;
    top = lo->bar.bottom;
    if (left + max_w > client->right - 4) {
        left = max(client->left + 4, client->right - 4 - max_w);
    }
    SetRect(&tb->dropdown_rect, left, top, left + max_w, top + total_h);
    y = top + 4;
    for (i = 0; i < tb->row_count; i++) {
        if (tb->rows[i].is_separator) {
            SetRect(&tb->dropdown_row_rects[i], left + 4, y, left + max_w - 4, y + sep_h);
            y += sep_h;
        } else {
            SetRect(&tb->dropdown_row_rects[i], left + 3, y, left + max_w - 3, y + row_h);
            y += row_h;
        }
    }
}

/* Hover & Hit Testing --------------------------------------------------------------------------------------------- */

static int game_title_x(int menu_index)
{
    return menu_index == 1 ? 20 : menu_index == 2 ? 70 : 140;
}

int hud_set_hover_pos(HWND window, int client_x, int client_y, const RECT *client, const RECT *shown,
                      int game_width, int game_height)
{
    struct hud_surface *s = find_surface(window, 0);
    struct hud_topbar_layout lo;
    const char *titles[3];
    int old_title, new_title = 0, i, changed = 0;
    int old_hover_item = -1, new_hover_item = -1;
    int gx = -1, gy = -1;

    if (s == NULL) {
        return 0;
    }
    if (option(OPTION_MODERN_HUD) && s->topbar.mode == HUD_TOPBAR_MENU) {
        titles[0] = s->topbar.titles[0];
        titles[1] = s->topbar.titles[1];
        titles[2] = s->topbar.titles[2];
        hud_topbar_compute_layout(client, shown, s->topbar.mode, titles, s->topbar.center_text, s->topbar.cash_text, &lo);
        if (lo.visible && lo.show_menus && client_y >= lo.bar.top && client_y < lo.bar.bottom) {
            for (i = 0; i < 3; i++) {
                if (client_x >= lo.menu_rect[i].left && client_x < lo.menu_rect[i].right) {
                    new_title = i + 1;
                    break;
                }
            }
        }
        old_title = s->topbar.hover_title;
        if (old_title != new_title) {
            s->topbar.hover_title = new_title;
            changed = 1;
        }
    }
    if (option(OPTION_VECTOR_UI) && shown != NULL && shown->right > shown->left && shown->bottom > shown->top) {
        if (client_x >= shown->left && client_x < shown->right && client_y >= shown->top && client_y < shown->bottom) {
            gx = (int)((long long)(client_x - shown->left) * game_width / (shown->right - shown->left));
            gy = (int)((long long)(client_y - shown->top) * game_height / (shown->bottom - shown->top));
        }
        for (i = s->count - 1; i >= 0; i--) {
            struct hud_item *it = &s->items[i];
            if (it->kind == HUD_ITEM_GLASS_BUTTON || it->kind == HUD_ITEM_TOGGLE_BUTTON
                || it->kind == HUD_ITEM_SMALL_BUTTON || it->kind == HUD_ITEM_DROPDOWN_BUTTON
                || it->kind == HUD_ITEM_PICTURE_FRAME || it->kind == HUD_ITEM_ICON) {
                if (s->has_hover && old_hover_item < 0 && s->hover_game_x >= it->x && s->hover_game_x < it->x + it->w
                    && s->hover_game_y >= it->y && s->hover_game_y < it->y + it->h) {
                    old_hover_item = i;
                }
                if (gx >= 0 && new_hover_item < 0 && gx >= it->x && gx < it->x + it->w
                    && gy >= it->y && gy < it->y + it->h) {
                    new_hover_item = i;
                }
            }
        }
        s->hover_game_x = gx;
        s->hover_game_y = gy;
        s->has_hover = (gx >= 0);
        if (old_hover_item != new_hover_item) {
            changed = 1;
        }
    }
    return changed;
}

int hud_clear_hover(HWND window)
{
    struct hud_surface *s = find_surface(window, 0);
    int changed = 0;

    if (s == NULL) {
        return 0;
    }
    if (s->topbar.hover_title != 0) {
        s->topbar.hover_title = 0;
        changed = 1;
    }
    if (s->has_hover) {
        s->has_hover = 0;
        changed = 1;
    }
    return changed;
}

int hud_hit_test(HWND window, int client_x, int client_y, const RECT *client, const RECT *shown,
                 struct hud_hit_result *out)
{
    struct hud_surface *s = find_surface(window, 0);
    struct hud_topbar_layout lo;
    const char *titles[3];
    int i;

    memset(out, 0, sizeof(*out));
    if (s == NULL || !option(OPTION_MODERN_HUD) || s->topbar.mode == HUD_TOPBAR_NONE) {
        return 0;
    }
    titles[0] = s->topbar.titles[0];
    titles[1] = s->topbar.titles[1];
    titles[2] = s->topbar.titles[2];
    hud_topbar_compute_layout(client, shown, s->topbar.mode, titles, s->topbar.center_text, s->topbar.cash_text, &lo);
    if (!lo.visible) {
        return 0;
    }
    if (lo.show_menus && client_y >= lo.bar.top && client_y < lo.bar.bottom) {
        for (i = 0; i < 3; i++) {
            if (client_x >= lo.menu_rect[i].left && client_x < lo.menu_rect[i].right) {
                out->kind = HUD_HIT_MENU_TITLE;
                out->index = i + 1;
                out->game_x = game_title_x(i + 1);
                out->game_y = 10;
                return 1;
            }
        }
        out->kind = HUD_HIT_BAR_EMPTY;
        out->game_x = 320;
        out->game_y = 10;
        return 1;
    }
    if (s->topbar.open_menu > 0 && s->topbar.row_count > 0) {
        compute_dropdown_rects(&s->topbar, &lo, client);
        if (client_x >= s->topbar.dropdown_rect.left && client_x < s->topbar.dropdown_rect.right
            && client_y >= s->topbar.dropdown_rect.top && client_y < s->topbar.dropdown_rect.bottom) {
            for (i = 0; i < s->topbar.row_count; i++) {
                const RECT *r = &s->topbar.dropdown_row_rects[i];
                if (!s->topbar.rows[i].is_separator && client_y >= r->top && client_y < r->bottom) {
                    out->kind = HUD_HIT_MENU_ROW;
                    out->index = s->topbar.rows[i].game_row;
                    out->game_x = (s->topbar.rows[i].game_rect.left + s->topbar.rows[i].game_rect.right) / 2;
                    out->game_y = (s->topbar.rows[i].game_rect.top + s->topbar.rows[i].game_rect.bottom) / 2;
                    return 1;
                }
            }
            out->kind = HUD_HIT_BAR_EMPTY;
            out->game_x = 639;
            out->game_y = 459;
            return 1;
        }
        out->kind = HUD_HIT_MENU_OUTSIDE;
        out->game_x = 639;
        out->game_y = 459;
        return 1;
    }
    return 0;
}

/* Direct 32-bit BGRA Pixel Blending Helpers ----------------------------------------------------------------------- */

static void blend_pixel(DWORD *px, int w, int h, int x, int y, int r, int g, int b, int a)
{
    DWORD dst;
    int dr, dg, db, ia;

    (void)h;
    if (x < drawn_part.left || y < drawn_part.top || x >= drawn_part.right || y >= drawn_part.bottom || a <= 0) {
        return;
    }
    if (a >= 255) {
        px[y * w + x] = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
        return;
    }
    dst = px[y * w + x];
    dr = (dst >> 16) & 0xFF;
    dg = (dst >> 8) & 0xFF;
    db = dst & 0xFF;
    ia = 255 - a;
    px[y * w + x] = ((DWORD)((r * a + dr * ia + 127) / 255) << 16)
                  | ((DWORD)((g * a + dg * ia + 127) / 255) << 8)
                  | (DWORD)((b * a + db * ia + 127) / 255);
}

static void blend_rect(DWORD *px, int w, int h, int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    int x, y, ia = 255 - a;
    DWORD solid;

    if (a <= 0) {
        return;
    }
    (void)h;
    x0 = clamp_int(x0, drawn_part.left, drawn_part.right);
    y0 = clamp_int(y0, drawn_part.top, drawn_part.bottom);
    x1 = clamp_int(x1, drawn_part.left, drawn_part.right);
    y1 = clamp_int(y1, drawn_part.top, drawn_part.bottom);
    if (x0 >= x1 || y0 >= y1) {
        return;
    }
    if (a >= 255) {
        solid = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
        for (y = y0; y < y1; y++) {
            DWORD *row = px + y * w + x0;
            for (x = x0; x < x1; x++) {
                *row++ = solid;
            }
        }
        return;
    }
    for (y = y0; y < y1; y++) {
        DWORD *row = px + y * w + x0;
        for (x = x0; x < x1; x++) {
            DWORD dst = *row;
            int dr = (dst >> 16) & 0xFF;
            int dg = (dst >> 8) & 0xFF;
            int db = dst & 0xFF;
            *row++ = ((DWORD)((r * a + dr * ia + 127) / 255) << 16)
                   | ((DWORD)((g * a + dg * ia + 127) / 255) << 8)
                   | (DWORD)((b * a + db * ia + 127) / 255);
        }
    }
}

static void blend_vgrad(DWORD *px, int w, int h, int x0, int y0, int x1, int y1,
                        int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1)
{
    int y, cy0, cy1, span = y1 - y0;

    if (span <= 0) {
        return;
    }
    cy0 = clamp_int(y0, drawn_part.top, drawn_part.bottom);
    cy1 = clamp_int(y1, drawn_part.top, drawn_part.bottom);
    for (y = cy0; y < cy1; y++) {
        int t = (y - y0) * 256 / span;
        int r = r0 + ((r1 - r0) * t) / 256;
        int g = g0 + ((g1 - g0) * t) / 256;
        int b = b0 + ((b1 - b0) * t) / 256;
        int a = a0 + ((a1 - a0) * t) / 256;
        blend_rect(px, w, h, x0, y, x1, y + 1, r, g, b, a);
    }
}

static void blend_hgrad(DWORD *px, int w, int h, int x0, int y0, int x1, int y1,
                        int r0, int g0, int b0, int r1, int g1, int b1, int a)
{
    int x, cx0, cx1, span = x1 - x0;

    if (span <= 0) {
        return;
    }
    cx0 = clamp_int(x0, drawn_part.left, drawn_part.right);
    cx1 = clamp_int(x1, drawn_part.left, drawn_part.right);
    for (x = cx0; x < cx1; x++) {
        int t = (x - x0) * 256 / span;
        int r = r0 + ((r1 - r0) * t) / 256;
        int g = g0 + ((g1 - g0) * t) / 256;
        int b = b0 + ((b1 - b0) * t) / 256;
        blend_rect(px, w, h, x, y0, x + 1, y1, r, g, b, a);
    }
}

static void blend_frame(DWORD *px, int w, int h, int x0, int y0, int x1, int y1, int t,
                        int lr, int lg, int lb, int la, int dr, int dg, int db, int da)
{
    if (t < 1) t = 1;
    blend_rect(px, w, h, x0, y0, x1, y0 + t, lr, lg, lb, la);
    blend_rect(px, w, h, x0, y0 + t, x0 + t, y1 - t, lr, lg, lb, la);
    blend_rect(px, w, h, x0, y1 - t, x1, y1, dr, dg, db, da);
    blend_rect(px, w, h, x1 - t, y0 + t, x1, y1 - t, dr, dg, db, da);
}

static void blend_shadow(DWORD *px, int w, int h, int x0, int y0, int x1, int y1, int spread, int max_alpha)
{
    int i;

    for (i = 1; i <= spread; i++) {
        int a = (max_alpha * (spread + 1 - i)) / (spread + 1);
        blend_rect(px, w, h, x0 + i, y1 + i - 1, x1 + i, y1 + i, 4, 6, 10, a);
        blend_rect(px, w, h, x1 + i - 1, y0 + i, x1 + i, y1 + i - 1, 4, 6, 10, a);
    }
}

static void blend_disc(DWORD *px, int w, int h, double cx, double cy, double radius, int r, int g, int b, int a)
{
    int x0 = (int)floor(cx - radius - 1.0), x1 = (int)ceil(cx + radius + 1.0);
    int y0 = (int)floor(cy - radius - 1.0), y1 = (int)ceil(cy + radius + 1.0);
    int x, y;

    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            double d = sqrt((x + 0.5 - cx) * (x + 0.5 - cx) + (y + 0.5 - cy) * (y + 0.5 - cy));
            if (d <= radius + 0.5) {
                double cov = d < radius - 0.5 ? 1.0 : (radius + 0.5 - d);
                blend_pixel(px, w, h, x, y, r, g, b, (int)(a * cov));
            }
        }
    }
}

static void blend_ring(DWORD *px, int w, int h, double cx, double cy, double outer_r, double inner_r,
                       int r, int g, int b, int a)
{
    int x0 = (int)floor(cx - outer_r - 1.0), x1 = (int)ceil(cx + outer_r + 1.0);
    int y0 = (int)floor(cy - outer_r - 1.0), y1 = (int)ceil(cy + outer_r + 1.0);
    int x, y;

    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            double d = sqrt((x + 0.5 - cx) * (x + 0.5 - cx) + (y + 0.5 - cy) * (y + 0.5 - cy));
            if (d <= outer_r + 0.5 && d >= inner_r - 0.5) {
                double cov_out = d < outer_r - 0.5 ? 1.0 : (outer_r + 0.5 - d);
                double cov_in = d > inner_r + 0.5 ? 1.0 : (d - (inner_r - 0.5));
                double cov = cov_out < cov_in ? cov_out : cov_in;
                if (cov > 0.0) {
                    blend_pixel(px, w, h, x, y, r, g, b, (int)(a * cov));
                }
            }
        }
    }
}

static void blend_triangle_down(DWORD *px, int w, int h, double cx, double y_top, double half_w, double tri_h,
                                int r, int g, int b, int a)
{
    int y0 = (int)floor(y_top), y1 = (int)ceil(y_top + tri_h);
    int x, y;

    if (tri_h <= 0.5) {
        return;
    }
    for (y = y0; y <= y1; y++) {
        double t = (y + 0.5 - y_top) / tri_h;
        double hw;
        int x0, x1;
        if (t < 0.0 || t > 1.0) {
            continue;
        }
        hw = half_w * (1.0 - t);
        x0 = (int)floor(cx - hw - 1.0);
        x1 = (int)ceil(cx + hw + 1.0);
        for (x = x0; x <= x1; x++) {
            double dist = fabs((x + 0.5) - cx);
            if (dist <= hw + 0.5) {
                double cov = dist < hw - 0.5 ? 1.0 : (hw + 0.5 - dist);
                blend_pixel(px, w, h, x, y, r, g, b, (int)(a * cov));
            }
        }
    }
}

/* Text Rendering Helper ------------------------------------------------------------------------------------------- */

#define MAX_LABEL 256 /* as hud_item.text */

static int label_length(const char *text)
{
    return min((int)strlen(text), MAX_LABEL);
}

/* Fills `ends` with where each letter ends in the selected font and returns the width of the text. */
static int measure_letters(HDC dc, const char *text, int len, int ends[MAX_LABEL])
{
    SIZE size;
    int i;

    if (!GetTextExtentExPointA(dc, text, len, 0, NULL, ends, &size)) {
        for (i = 0; i < len; i++) { /* a guess, so that the text can still be read */
            ends[i] = (i + 1) * 8;
        }
    }
    return len > 0 ? ends[len - 1] : 0;
}

/* Selects the font that draw_hd_text uses for a text and returns the one before it. `ends` receives where each letter ends,
 * counted from the start of the text. Whoever has to know where a letter stands takes it from there: the widths of the
 * game's own letters are different ones.
 *
 * All texts of a style have the same height, because texts of different height beside each other look wrong. The letters
 * of 1996 had other proportions, so "Minardi" is too wide for its old place and "Benetton" is not. A text that is too wide
 * for `max_w` first gets its letters closer together, by up to a twentieth of their height, then narrower letters. */
static HFONT select_hd_font(HDC dc, const char *text, int max_w, int font_style, double sx, double sy, int *height,
                            int ends[MAX_LABEL])
{
    int base_h, weight, italic, px_h, closer, text_width, i;
    int room = max_w > 0 ? round_i(max_w * sx) : 0, width = 0;
    int len = label_length(text);
    HFONT old_font;

    weight = FW_NORMAL;
    italic = 0;
    switch (font_style) {
    case HUD_FONT_BOLD:
        base_h = round_i(13.5 * sy);
        weight = FW_BOLD;
        break;
    case HUD_FONT_HEADING:
    case HUD_FONT_TITLE_ALT:
        base_h = round_i(17.0 * sy);
        weight = FW_SEMIBOLD;
        break;
    case HUD_FONT_HEADING_BOLD:
        base_h = round_i(17.5 * sy);
        weight = FW_BOLD;
        break;
    case HUD_FONT_HEADING_SHADOW:
        base_h = round_i(17.0 * sy);
        weight = FW_SEMIBOLD;
        break;
    case HUD_FONT_MENU:
        base_h = round_i(15.0 * sy);
        weight = FW_SEMIBOLD;
        break;
    case HUD_FONT_DISPLAY_MONO:
    case HUD_FONT_DISPLAY_COLOR:
        base_h = round_i(26.5 * sy);
        weight = FW_HEAVY;
        break;
    case HUD_FONT_OUTLINE:
        base_h = round_i(13.8 * sy);
        weight = FW_SEMIBOLD;
        break;
    case HUD_FONT_LETTER:
    case HUD_FONT_LETTER_SMALL:
        base_h = round_i(14.0 * sy);
        weight = FW_NORMAL;
        break;
    case HUD_FONT_CAPTION:
        base_h = round_i(12.2 * sy);
        weight = FW_MEDIUM;
        break;
    case HUD_FONT_SHADOW:
    case HUD_FONT_REGULAR:
    default:
        base_h = round_i(13.5 * sy);
        weight = FW_MEDIUM;
        break;
    }
    px_h = max(10, base_h);
    old_font = (HFONT)SelectObject(dc, get_cached_font(font_style, px_h, weight, italic, 0));
    text_width = measure_letters(dc, text, len, ends);

    closer = len * px_h / 20;
    while (room > 0 && text_width - closer > room && width != 1) {
        if (width == 0) {
            TEXTMETRICA metrics = {0};
            GetTextMetricsA(dc, &metrics);
            width = metrics.tmAveCharWidth;
        }
        /* In proportion, so that few fonts are made on the way to the one that fits. */
        width = max(1, min(width - 1, MulDiv(width, room + closer, text_width)));
        SelectObject(dc, old_font); /* the cache may delete the font that was selected */
        SelectObject(dc, get_cached_font(font_style, px_h, weight, italic, width));
        text_width = measure_letters(dc, text, len, ends);
    }
    closer = room > 0 ? min(closer, max(0, text_width - room)) : 0;
    for (i = 0; i < len; i++) {
        ends[i] = max(ends[i] - MulDiv(closer, i + 1, len), i > 0 ? ends[i - 1] : 0); /* no letter goes back */
    }
    *height = px_h;
    return old_font;
}

static int width_of_letters(const int *ends, int count)
{
    return count > 0 ? ends[count - 1] : 0;
}

/* TextOut with the letters where select_hd_font says. Left to itself, Wine draws small letters closer together than it
 * measures, and carets and underlines would stand beside their letters. */
static void put_text(HDC dc, int x, int y, const char *text, int len, const int *ends)
{
    int widths[MAX_LABEL], i;

    for (i = 0; i < len; i++) {
        widths[i] = ends[i] - width_of_letters(ends, i);
    }
    ExtTextOutA(dc, x, y, 0, NULL, text, len, widths);
}

static void draw_hd_text(HDC dc, const char *text, int x, int y, int max_w, int font_style, COLORREF color,
                         double sx, double sy, int underline_idx, int centered_in_rect, const RECT *box)
{
    int px_h, draw_x, draw_y;
    int ends[MAX_LABEL];
    HFONT old_font;
    SIZE sz;
    int len;

    if (text == NULL || text[0] == '\0') {
        return;
    }
    len = label_length(text);
    old_font = select_hd_font(dc, text, max_w, font_style, sx, sy, &px_h, ends);
    GetTextExtentPoint32A(dc, text, len, &sz);
    sz.cx = width_of_letters(ends, len);

    if (centered_in_rect && box != NULL) {
        draw_x = box->left + (box->right - box->left - sz.cx) / 2;
        draw_y = box->top + (box->bottom - box->top - sz.cy) / 2;
    } else {
        draw_x = x;
        draw_y = y;
    }
    if (font_style == HUD_FONT_SHADOW) {
        /* Font 3 of the game draws its main letters two pixels right and down of the y that it is given, and its
         * callers give it a y two pixels above the label beside them. */
        draw_x += round_i(2.0 * sx);
        draw_y += round_i(2.0 * sy);
    }

    SetBkMode(dc, TRANSPARENT);
    if (font_style == HUD_FONT_OUTLINE) {
        int rad = max(1, round_i(0.95 * sy));
        static const int ox[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
        static const int oy[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int k;
        SetTextColor(dc, RGB(8, 10, 14));
        for (k = 0; k < 8; k++) {
            put_text(dc, draw_x + ox[k] * rad, draw_y + oy[k] * rad, text, len, ends);
        }
    } else if (font_style == HUD_FONT_SHADOW || font_style == HUD_FONT_HEADING_SHADOW) {
        int d = max(1, round_i(1.1 * sy));
        SetTextColor(dc, RGB(8, 10, 14));
        put_text(dc, draw_x + d, draw_y + d, text, len, ends);
    }

    SetTextColor(dc, color);
    put_text(dc, draw_x, draw_y, text, len, ends);

    if (underline_idx >= 0 && underline_idx < len) {
        int left = draw_x + width_of_letters(ends, underline_idx), right = draw_x + ends[underline_idx];
        HPEN pen, old_pen;
        int uy = draw_y + sz.cy - max(1, px_h / 10);
        if (font_style == HUD_FONT_OUTLINE) {
            pen = CreatePen(PS_SOLID, max(1, round_i(sy * 0.9)), RGB(8, 10, 14));
            old_pen = (HPEN)SelectObject(dc, pen);
            MoveToEx(dc, left, uy + 1, NULL);
            LineTo(dc, right, uy + 1);
            SelectObject(dc, old_pen);
            DeleteObject(pen);
        }
        pen = CreatePen(PS_SOLID, max(1, round_i(sy * 0.9)), color);
        old_pen = (HPEN)SelectObject(dc, pen);
        MoveToEx(dc, left, uy, NULL);
        LineTo(dc, right, uy);
        SelectObject(dc, old_pen);
        DeleteObject(pen);
    }

    SelectObject(dc, old_font);
}

/* Text fields: the caret is a line under the letter that comes next, so its place is measured in the font of the text. */

#define FIELD_BASELINE 11 /* from the top of the text, in pixels of the page: the feet of the game's own letters */
#define FIELD_CARET 12    /* where the game draws the caret */
#define FIELD_CARET_AT_END 5 /* its width behind the last letter */

static int field_text_room(int left, int right)
{
    return right - left - 8;
}

/* Draws the text of a field and returns the caret in client pixels, empty if there is none. */
static void draw_field_text(HDC dc, const struct hud_item *it, const RECT *shown, double sx, double sy, RECT *caret)
{
    int x = shown->left + round_i(it->c * sx), top = shown->top + round_i((it->d + FIELD_CARET) * sy);
    int room = field_text_room(it->x, it->x + it->w), length = label_length(it->text), height;
    int ends[MAX_LABEL];
    HFONT old_font = select_hd_font(dc, it->text, room, HUD_FONT_REGULAR, sx, sy, &height, ends);
    TEXTMETRICA metrics;

    GetTextMetricsA(dc, &metrics);
    SetRectEmpty(caret);
    if (it->e >= 0) {
        int at = min(it->e, length), start = x + width_of_letters(ends, at);
        int end = at < length ? x + width_of_letters(ends, at + 1) : start + round_i(FIELD_CARET_AT_END * sx);
        SetRect(caret, start, top, end, top + max(2, round_i(sy)));
    }
    SelectObject(dc, old_font);
    /* On the line where the game's letters stand. Hung from its top, the text would reach down into the caret. */
    draw_hd_text(dc, it->text, x, shown->top + round_i((it->d + FIELD_BASELINE) * sy) - metrics.tmAscent, room,
                 HUD_FONT_REGULAR, RGB(248, 250, 254), sx, sy, -1, 0, NULL);
}

int hud_field_letter_at(HWND window, int left, int right, const char *text, int text_x, int x)
{
    const struct hud_surface *s = find_surface(window, 0);
    double sx = s != NULL && s->scale_x > 0.0 ? s->scale_x : 1.0, sy = s != NULL && s->scale_y > 0.0 ? s->scale_y : 1.0;
    int length = label_length(text), letter = 0, height;
    int ends[MAX_LABEL];
    HFONT old_font;
    HDC dc;

    if (x >= right) {
        return length;
    }
    dc = CreateCompatibleDC(NULL);
    if (dc == NULL) {
        return length;
    }
    old_font = select_hd_font(dc, text, field_text_room(left, right), HUD_FONT_REGULAR, sx, sy, &height, ends);
    while (letter < length && width_of_letters(ends, letter + 1) <= round_i((x - text_x) * sx)) {
        letter++;
    }
    SelectObject(dc, old_font);
    DeleteDC(dc);
    return letter;
}

/* Top Bar & Dropdown Renderer ------------------------------------------------------------------------------------- */

static void render_topbar(struct hud_topbar_state *tb, HDC dc, DWORD *px, int cw, int ch,
                          const RECT *client, const RECT *shown)
{
    struct hud_topbar_layout lo;
    const char *titles[3];
    HFONT font, bold_font, old_font;
    int i, t;

    if (!option(OPTION_MODERN_HUD) || tb->mode == HUD_TOPBAR_NONE) {
        return;
    }
    titles[0] = tb->titles[0];
    titles[1] = tb->titles[1];
    titles[2] = tb->titles[2];
    hud_topbar_compute_layout(client, shown, tb->mode, titles, tb->center_text, tb->cash_text, &lo);
    if (!lo.visible || (tb->open_menu == 0 && (drawn_part.top >= lo.bar.bottom || drawn_part.bottom <= lo.bar.top))) {
        return;
    }
    t = max(1, (lo.bar.bottom - lo.bar.top) / 20);

    /* Brushed metallic silver-slate top bar matching GPM2's iconic MTCSTRIP.PCX aesthetic. */
    blend_vgrad(px, cw, ch, lo.bar.left, lo.bar.top, lo.bar.right, lo.bar.bottom,
                222, 226, 232, 255, 174, 181, 190, 255);
    /* Crisp top specular line and subtle dark motorsport bottom divider. */
    blend_rect(px, cw, ch, lo.bar.left, lo.bar.top, lo.bar.right, lo.bar.top + t, 245, 248, 252, 230);
    blend_rect(px, cw, ch, lo.bar.left, lo.bar.bottom - t, lo.bar.right, lo.bar.bottom, 34, 40, 48, 255);
    /* Subtle 2px motorsport red left accent pip. */
    blend_rect(px, cw, ch, lo.bar.left, lo.bar.top, lo.bar.left + max(3, t * 3), lo.bar.bottom - t, 200, 32, 36, 255);

    /* Menu button hover / active pills. */
    if (lo.show_menus) {
        for (i = 0; i < 3; i++) {
            const RECT *r = &lo.menu_rect[i];
            if (tb->open_menu == i + 1) {
                blend_vgrad(px, cw, ch, r->left, r->top, r->right, r->bottom,
                            38, 60, 92, 255, 24, 40, 66, 255);
                blend_frame(px, cw, ch, r->left, r->top, r->right, r->bottom, 1,
                            72, 108, 156, 220, 14, 24, 40, 220);
            } else if (tb->hover_title == i + 1) {
                blend_rect(px, cw, ch, r->left, r->top, r->right, r->bottom, 255, 255, 255, 85);
                blend_frame(px, cw, ch, r->left, r->top, r->right, r->bottom, 1,
                            255, 255, 255, 140, 120, 128, 138, 140);
            }
        }
    }

    /* Subtle recessed pill behind the cash figure on the right. */
    if (lo.show_cash) {
        const RECT *cr = &lo.cash_rect;
        blend_vgrad(px, cw, ch, cr->left, cr->top, cr->right, cr->bottom,
                    160, 168, 178, 150, 198, 204, 212, 150);
        blend_frame(px, cw, ch, cr->left, cr->top, cr->right, cr->bottom, 1,
                    118, 126, 136, 200, 238, 242, 248, 200);
    }

    GdiFlush();
    font = get_cached_font(HUD_FONT_MENU, lo.font_height, FW_SEMIBOLD, 0, 0);
    bold_font = get_cached_font(HUD_FONT_MENU, lo.font_height, FW_BOLD, 0, 0);
    old_font = (HFONT)SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);

    if (lo.show_menus) {
        for (i = 0; i < 3; i++) {
            const char *lbl = tb->titles[i][0] ? tb->titles[i] : (i == 0 ? "File" : i == 1 ? "Options" : "Help");
            const RECT *r = &lo.menu_rect[i];
            int len = (int)strlen(lbl);
            SIZE sz;
            int tx, ty;
            COLORREF tc = (tb->open_menu == i + 1) ? RGB(248, 250, 252) : RGB(18, 22, 28);
            GetTextExtentPoint32A(dc, lbl, len, &sz);
            tx = r->left + (r->right - r->left - sz.cx) / 2;
            ty = r->top + (r->bottom - r->top - sz.cy) / 2;
            SetTextColor(dc, tc);
            TextOutA(dc, tx, ty, lbl, len);
            if (tb->title_underline[i] >= 0 && tb->title_underline[i] < len) {
                SIZE pre = {0, 0}, chs = {0, 0};
                HPEN pen, op;
                int uy = ty + sz.cy - max(1, lo.font_height / 11);
                if (tb->title_underline[i] > 0) {
                    GetTextExtentPoint32A(dc, lbl, tb->title_underline[i], &pre);
                }
                GetTextExtentPoint32A(dc, lbl + tb->title_underline[i], 1, &chs);
                pen = CreatePen(PS_SOLID, 1, tc);
                op = (HPEN)SelectObject(dc, pen);
                MoveToEx(dc, tx + pre.cx, uy, NULL);
                LineTo(dc, tx + pre.cx + chs.cx, uy);
                SelectObject(dc, op);
                DeleteObject(pen);
            }
        }
    }

    if (lo.show_center) {
        RECT r = lo.center_rect;
        SelectObject(dc, bold_font);
        SetTextColor(dc, RGB(18, 22, 28));
        DrawTextA(dc, tb->center_text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    if (lo.show_cash) {
        RECT r = lo.cash_rect;
        SelectObject(dc, bold_font);
        SetTextColor(dc, RGB(16, 22, 30));
        DrawTextA(dc, tb->cash_text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }

    /* Open dropdown menu. */
    if (tb->open_menu >= 1 && tb->open_menu <= 3 && tb->row_count > 0) {
        compute_dropdown_rects(tb, &lo, client);
        if (!IsRectEmpty(&tb->dropdown_rect)) {
            const RECT *dr = &tb->dropdown_rect;
            int pad_x = max(12, lo.font_height);
            blend_shadow(px, cw, ch, dr->left, dr->top, dr->right, dr->bottom, max(5, lo.font_height / 3), 110);
            blend_vgrad(px, cw, ch, dr->left, dr->top, dr->right, dr->bottom,
                        220, 225, 232, 250, 198, 205, 214, 250);
            blend_frame(px, cw, ch, dr->left, dr->top, dr->right, dr->bottom, 1,
                        245, 248, 252, 255, 54, 62, 74, 255);
            blend_frame(px, cw, ch, dr->left + 1, dr->top + 1, dr->right - 1, dr->bottom - 1, 1,
                        236, 240, 246, 180, 128, 136, 148, 180);

            for (i = 0; i < tb->row_count; i++) {
                const RECT *rr = &tb->dropdown_row_rects[i];
                if (tb->rows[i].is_separator) {
                    int my = (rr->top + rr->bottom) / 2;
                    blend_rect(px, cw, ch, rr->left + 4, my, rr->right - 4, my + 1, 118, 126, 138, 220);
                    blend_rect(px, cw, ch, rr->left + 4, my + 1, rr->right - 4, my + 2, 242, 246, 250, 200);
                } else if (tb->rows[i].game_row == tb->highlighted_row) {
                    blend_vgrad(px, cw, ch, rr->left, rr->top, rr->right, rr->bottom,
                                42, 72, 112, 255, 26, 48, 82, 255);
                }
            }
            GdiFlush();
            SelectObject(dc, font);
            for (i = 0; i < tb->row_count; i++) {
                const RECT *rr = &tb->dropdown_row_rects[i];
                int len, ty;
                SIZE sz;
                COLORREF tc;
                if (tb->rows[i].is_separator) {
                    continue;
                }
                len = (int)strlen(tb->rows[i].text);
                tc = (tb->rows[i].game_row == tb->highlighted_row) ? RGB(248, 250, 255) : RGB(18, 22, 28);
                GetTextExtentPoint32A(dc, tb->rows[i].text, len, &sz);
                ty = rr->top + (rr->bottom - rr->top - sz.cy) / 2;
                SetTextColor(dc, tc);
                TextOutA(dc, rr->left + pad_x, ty, tb->rows[i].text, len);
                if (tb->rows[i].underline_index >= 0 && tb->rows[i].underline_index < len) {
                    SIZE pre = {0, 0}, chs = {0, 0};
                    HPEN pen, op;
                    int uy = ty + sz.cy - max(1, lo.font_height / 11);
                    if (tb->rows[i].underline_index > 0) {
                        GetTextExtentPoint32A(dc, tb->rows[i].text, tb->rows[i].underline_index, &pre);
                    }
                    GetTextExtentPoint32A(dc, tb->rows[i].text + tb->rows[i].underline_index, 1, &chs);
                    pen = CreatePen(PS_SOLID, 1, tc);
                    op = (HPEN)SelectObject(dc, pen);
                    MoveToEx(dc, rr->left + pad_x + pre.cx, uy, NULL);
                    LineTo(dc, rr->left + pad_x + pre.cx + chs.cx, uy);
                    SelectObject(dc, op);
                    DeleteObject(pen);
                }
            }
        }
    }

    SelectObject(dc, old_font);
}

/* Icons ----------------------------------------------------------------------------------------------------------- */

static const unsigned *icon_image(int icon, int width, int height)
{
    struct icon_image *image, *oldest = &icon_images[0];
    unsigned *pixels;
    int i;

    icon_clock++;
    for (i = 0; i < ICON_CACHE_SIZE; i++) {
        image = &icon_images[i];
        if (image->pixels != NULL && image->icon == icon && image->width == width && image->height == height) {
            image->used = icon_clock;
            return image->pixels;
        }
        if (image->used < oldest->used) {
            oldest = image;
        }
    }
    pixels = malloc((size_t)width * height * sizeof(*pixels));
    if (pixels == NULL || !icon_draw((enum icon)icon, width, height, pixels)) {
        free(pixels);
        return NULL;
    }
    free(oldest->pixels);
    oldest->icon = icon;
    oldest->width = width;
    oldest->height = height;
    oldest->used = icon_clock;
    oldest->pixels = pixels;
    return pixels;
}

static void blend_icon(DWORD *px, int w, int icon, int x0, int y0, int x1, int y1)
{
    const unsigned *image;
    int x, y, width = x1 - x0, height = y1 - y0;

    if (icon == ICON_COUNT || width < 4 || height < 4 || (image = icon_image(icon, width, height)) == NULL) {
        return;
    }
    for (y = max(0, drawn_part.top - y0); y < height && y0 + y < drawn_part.bottom; y++) {
        for (x = max(0, drawn_part.left - x0); x < width && x0 + x < drawn_part.right; x++) {
            DWORD from = image[y * width + x], *to = &px[(y0 + y) * w + x0 + x];
            DWORD keep = 255 - (from >> 24), rb, g;
            if (keep == 255) {
                continue;
            }
            rb = (*to & 0xFF00FF) * keep + 0x800080;
            g = (*to & 0x00FF00) * keep + 0x008000;
            rb = ((rb + ((rb >> 8) & 0xFF00FF)) >> 8) & 0xFF00FF;
            g = ((g + ((g >> 8) & 0x00FF00)) >> 8) & 0x00FF00;
            *to = (from & 0xFFFFFF) + (rb | g);
        }
    }
}

static void render_icon(const struct hud_item *it, HDC dc, DWORD *px, int w, int h, int x0, int y0, int x1, int y1,
                        double sx, double sy, int hovered)
{
    int pressed = (it->a & 1) != 0, lit = (it->a & 2) != 0, bt = max(1, round_i(sy * 1.1));
    int shift_x = pressed ? max(1, round_i(sx)) : 0, shift_y = pressed ? max(1, round_i(sy)) : 0;
    double side = 0, above = 0, below = 0; /* free space around the icon, in pixels of the game */

    switch (it->c) {
    case ICON_PLATE_BUTTON:
        if (lit) {
            blend_vgrad(px, w, h, x0, y0, x1, y1, 132, 92, 20, 235, 66, 40, 6, 240);
        } else if (pressed) {
            blend_vgrad(px, w, h, x0, y0, x1, y1, 6, 10, 16, 235, 26, 34, 46, 225);
        } else {
            blend_vgrad(px, w, h, x0, y0, x1, y1, hovered ? 58 : 38, hovered ? 72 : 50, hovered ? 90 : 64, 205,
                        8, 13, 20, 225);
        }
        blend_frame(px, w, h, x0, y0, x1, y1, bt, pressed ? 8 : 150, pressed ? 12 : 164, pressed ? 16 : 180, 235,
                    pressed ? 150 : 10, pressed ? 164 : 14, pressed ? 180 : 18, 245);
        side = above = below = it->w >= 60 ? 5 : 3;
        if (it->text[0] != '\0') {
            above = 3;
            below = 13;
            side = 4;
        }
        break;
    case ICON_PLATE_TOOL:
        if (pressed) {
            blend_vgrad(px, w, h, x0, y0, x1, y1, 150, 158, 170, 255, 196, 203, 212, 255);
        } else {
            blend_vgrad(px, w, h, x0, y0, x1, y1, 250, 252, 254, 255, hovered ? 214 : 188, hovered ? 222 : 196,
                        hovered ? 232 : 208, 255);
        }
        blend_frame(px, w, h, x0, y0, x1, y1, max(1, round_i(sy * 0.6)), pressed ? 70 : 255, pressed ? 78 : 255,
                    pressed ? 90 : 255, 255, pressed ? 240 : 92, pressed ? 244 : 102, pressed ? 248 : 116, 255);
        side = above = below = 2;
        break;
    case ICON_PLATE_SKY:
        blend_vgrad(px, w, h, x0, y0, x1, y1, 48, 104, 178, 255, 142, 190, 232, 255);
        side = above = below = 1;
        break;
    }
    blend_icon(px, w, it->b, x0 + round_i(side * sx) + shift_x, y0 + round_i(above * sy) + shift_y,
               x1 - round_i(side * sx) + shift_x, y1 - round_i(below * sy) + shift_y);
    if (it->text[0] != '\0') {
        RECT word;
        SetRect(&word, x0 + shift_x, y1 - round_i(14.0 * sy) + shift_y, x1 + shift_x, y1 - round_i(1.2 * sy) + shift_y);
        GdiFlush();
        draw_hd_text(dc, it->text, 0, 0, it->w - 5, HUD_FONT_CAPTION, RGB(250, 250, 252), sx, sy, -1, 1, &word);
        GdiFlush();
    }
}

/* Fills the rectangle of a symbol with the page from beside it. page holds drawn_part, which hud_widen_part made large enough. */
static void hide_symbol(const struct hud_item *it, const DWORD *page, DWORD *px, int w, int x0, int y0, int x1, int y1,
                        double sx, double sy)
{
    int aside = round_i(it->d * sx), rows = max(1, round_i(it->e * sy)), page_width = drawn_part.right - drawn_part.left, x, y;

    for (y = max(y0, drawn_part.top); y < y1 && y < drawn_part.bottom; y++) {
        int from = y;
        if (it->d == 0) { /* mirrored at the nearer edge, there and back if the clean rows are few */
            int far_in = y - y0 < y1 - 1 - y ? y - y0 : y1 - 1 - y;
            far_in %= 2 * rows;
            if (far_in >= rows) far_in = 2 * rows - 1 - far_in;
            from = clamp_int(y - y0 < y1 - 1 - y ? y0 - 1 - far_in : y1 + far_in, drawn_part.top, drawn_part.bottom - 1);
        }
        for (x = max(x0, drawn_part.left); x < x1 && x < drawn_part.right; x++) {
            px[y * w + x] = page[(from - drawn_part.top) * page_width
                                 + clamp_int(x + aside, drawn_part.left, drawn_part.right - 1) - drawn_part.left];
        }
    }
}

/* Shows the untouched page again at the pixels of an item whose marks have one of these bits: the game drew them after what
 * the HUD has there. `page` holds drawn_part. */
static void bring_back_page(const DWORD *page, const unsigned char *on_top, int bits, DWORD *px, int w, int x0, int y0,
                            int x1, int y1, const RECT *shown, int game_w, int game_h)
{
    int shown_w = shown->right - shown->left, shown_h = shown->bottom - shown->top;
    int left = max(x0, drawn_part.left), right = min(x1, drawn_part.right);
    int x, y, bottom = min(y1, drawn_part.bottom), width = drawn_part.right - drawn_part.left;

    if (page == NULL || on_top == NULL) {
        return;
    }
    GdiFlush();
    for (y = max(y0, drawn_part.top); y < bottom; y++) {
        int page_y = clamp_int((2 * (y - shown->top) + 1) * game_h / (2 * shown_h), 0, PAGE_HEIGHT - 1);
        for (x = left; x < right; x++) {
            int page_x = clamp_int((2 * (x - shown->left) + 1) * game_w / (2 * shown_w), 0, PAGE_WIDTH - 1);
            if ((on_top[page_y * PAGE_WIDTH + page_x] & bits) != 0) {
                px[y * w + x] = page[(y - drawn_part.top) * width + x - drawn_part.left];
            }
        }
    }
}

/* Main Compositor ------------------------------------------------------------------------------------------------- */

static int is_hovered(const struct hud_item *it, int has_hover, int x, int y)
{
    return has_hover && x >= it->x && x < it->x + it->w && y >= it->y && y < it->y + it->h;
}

static int text_room(const char *text, int letter)
{
    return (int)strlen(text) * letter;
}

/* A rectangle that holds everything hud_render_part draws for an item, in client pixels. Rather too large than too small:
 * shadows and frames reach beyond the item, and so do labels, whose real width only the font knows. */
static void item_extent(const struct hud_item *it, const RECT *shown, double sx, double sy, RECT *extent)
{
    int margin = round_i(12.0 * max(sx, sy)) + 4;
    int left = it->x, top = it->y, right = it->x + it->w, bottom = it->y + it->h;
    int room = 0;

    switch (it->kind) {
    case HUD_ITEM_PITBOARD:
        room = text_room(it->text, max(15, round_i(it->h * 1.1 * sy)));
        break;
    case HUD_ITEM_TOGGLE_BUTTON:
    case HUD_ITEM_DROPDOWN_BUTTON:
        right = max(right, it->x + 32);
        bottom = max(bottom, it->y + 26);
        /* fall through */
    case HUD_ITEM_GLASS_BUTTON:
    case HUD_ITEM_TEXT_FIELD:
    case HUD_ITEM_STAT_BAR:
        if (it->kind != HUD_ITEM_DROPDOWN_BUTTON && (it->text[0] != '\0' || it->kind == HUD_ITEM_TEXT_FIELD)) {
            left = min(left, it->c);
            top = min(top, it->d);
            right = max(right, it->c);
            bottom = max(bottom, it->d + 32);
        }
        /* fall through */
    default:
        /* Labels get as narrow as the width they have (select_hd_font); two kinds do not. */
        room = text_room(it->text, it->kind == HUD_ITEM_TOGGLE_BUTTON || it->kind == HUD_ITEM_STAT_BAR
                                       ? max(12, round_i(17.0 * sy)) : 12);
        break;
    }
    SetRect(extent, shown->left + round_i(left * sx) - margin - room, shown->top + round_i(top * sy) - margin,
            shown->left + round_i(right * sx) + margin + room, shown->top + round_i(bottom * sy) + margin);
}

static int shown_options(void)
{
    return option(OPTION_MODERN_HUD) | option(OPTION_MODERN_FONTS) << 1 | option(OPTION_VECTOR_UI) << 2
           | option(OPTION_MODERN_ICONS) << 3;
}

/* An icon of the page itself, which lies over the page from beside it. */
static int is_page_icon(const struct hud_item *it)
{
    return is_shown_icon(it) && it->c == ICON_PLATE_PAGE;
}

void hud_widen_part(HWND window, const RECT *shown, int game_w, int game_h, RECT *part)
{
    const struct hud_surface *s = find_surface(window, 0);
    double sx = (double)(shown->right - shown->left) / (double)game_w;
    double sy = (double)(shown->bottom - shown->top) / (double)game_h;
    int i;

    for (i = 0; s != NULL && i < s->count; i++) {
        const struct hud_item *it = &s->items[i];
        RECT needed, common, both;
        int aside, rows;

        if (!is_page_icon(it)) {
            continue;
        }
        /* The symbol and what hide_symbol reads for it. */
        aside = round_i(it->d * sx);
        rows = it->d == 0 ? max(1, round_i(it->e * sy)) : 0;
        SetRect(&needed, shown->left + round_i(it->x * sx), shown->top + round_i(it->y * sy) - rows,
                shown->left + round_i((it->x + it->w) * sx), shown->top + round_i((it->y + it->h) * sy) + rows);
        needed.left += min(0, aside);
        needed.right += max(0, aside);
        UnionRect(&both, part, &needed);
        if (IntersectRect(&common, part, &needed) && !EqualRect(&both, part)) {
            *part = both;
            i = -1; /* it may reach another one now */
        }
    }
}

int hud_changed_parts(HWND window, const RECT *shown, int game_w, int game_h, RECT *parts, int most)
{
    struct hud_surface *s = find_surface(window, 0);
    double sx = (double)(shown->right - shown->left) / (double)game_w;
    double sy = (double)(shown->bottom - shown->top) / (double)game_h;
    int first = 0, old_end, new_end, i, count = 0;

    if (s == NULL) {
        return 0;
    }
    if (!s->shown.valid || s->shown_options != shown_options()
        || memcmp(&s->shown.topbar, &s->topbar, sizeof(s->topbar)) != 0) {
        return -1;
    }
    /* Items are drawn in order, so all between the first and the last difference may look different. */
    old_end = s->shown.count;
    new_end = s->count;
    while (first < old_end && first < new_end && memcmp(&s->shown.items[first], &s->items[first], sizeof(s->items[0])) == 0) {
        first++;
    }
    while (old_end > first && new_end > first
           && memcmp(&s->shown.items[old_end - 1], &s->items[new_end - 1], sizeof(s->items[0])) == 0) {
        old_end--;
        new_end--;
    }
    if (old_end - first + new_end - first > most) {
        return -1;
    }
    for (i = first; i < old_end; i++) {
        item_extent(&s->shown.items[i], shown, sx, sy, &parts[count++]);
    }
    for (i = first; i < new_end; i++) {
        item_extent(&s->items[i], shown, sx, sy, &parts[count++]);
    }
    if (s->has_hover != s->shown_has_hover || s->hover_game_x != s->shown_hover_x || s->hover_game_y != s->shown_hover_y) {
        for (i = 0; i < s->count; i++) {
            if (is_hovered(&s->items[i], s->has_hover, s->hover_game_x, s->hover_game_y)
                != is_hovered(&s->items[i], s->shown_has_hover, s->shown_hover_x, s->shown_hover_y)) {
                if (count == most) {
                    return -1;
                }
                item_extent(&s->items[i], shown, sx, sy, &parts[count++]);
            }
        }
    }
    if (!IsRectEmpty(&s->on_top_changed)) {
        const RECT *changed = &s->on_top_changed;
        if (count == most) {
            return -1;
        }
        SetRect(&parts[count++], shown->left + (int)floor(changed->left * sx) - 1,
                shown->top + (int)floor(changed->top * sy) - 1, shown->left + (int)ceil(changed->right * sx) + 1,
                shown->top + (int)ceil(changed->bottom * sy) + 1);
    }
    return count;
}

void hud_mark_shown(HWND window)
{
    struct hud_surface *s = find_surface(window, 0);

    if (s == NULL) {
        return;
    }
    s->shown.valid = 0;
    if (s->count > 0) {
        if (!ensure_items(&s->shown.items, &s->shown.capacity, s->count)) {
            return;
        }
        memcpy(s->shown.items, s->items, (size_t)s->count * sizeof(s->items[0]));
    }
    s->shown.count = s->count;
    s->shown.topbar = s->topbar;
    s->shown_has_hover = s->has_hover;
    s->shown_hover_x = s->hover_game_x;
    s->shown_hover_y = s->hover_game_y;
    s->shown_options = shown_options();
    SetRectEmpty(&s->on_top_changed);
    s->shown.valid = 1;
}

void hud_render(HWND window, HDC present_dc, DWORD *pixels, int client_w, int client_h,
                const RECT *shown, int game_w, int game_h, int is_main)
{
    RECT whole;

    SetRect(&whole, 0, 0, client_w, client_h);
    hud_render_part(window, present_dc, pixels, client_w, client_h, shown, game_w, game_h, is_main, &whole);
}

void hud_render_part(HWND window, HDC present_dc, DWORD *pixels, int client_w, int client_h,
                     const RECT *shown, int game_w, int game_h, int is_main, const RECT *part)
{
    struct hud_surface *s = find_surface(window, 0);
    double sx, sy;
    int i, t, use_fonts, use_vec;
    RECT client, extent, common;
    int page_width;
    DWORD *page = NULL; /* drawn_part of the page without anything on it, for what the game drew on top */

    if (s == NULL || pixels == NULL || shown == NULL || game_w <= 0 || game_h <= 0) {
        return;
    }
    SetRect(&client, 0, 0, client_w, client_h);
    if (!IntersectRect(&drawn_part, part, &client)) {
        return;
    }
    page_width = drawn_part.right - drawn_part.left;
    sx = (double)(shown->right - shown->left) / (double)game_w;
    sy = (double)(shown->bottom - shown->top) / (double)game_h;
    s->scale_x = sx;
    s->scale_y = sy;
    t = max(1, round_i(sy * 1.1));
    use_fonts = option(OPTION_MODERN_FONTS);
    use_vec = option(OPTION_VECTOR_UI);

    GdiFlush();
    for (i = 0; i < s->count && page == NULL; i++) {
        item_extent(&s->items[i], shown, sx, sy, &extent);
        if ((s->items[i].kind == HUD_ITEM_COVER || is_page_icon(&s->items[i])
             || (s->on_top != NULL && (s->items[i].kind == HUD_ITEM_OVERLAY || is_box(&s->items[i]) || is_shown_icon(&s->items[i]))))
            && IntersectRect(&common, &extent, &drawn_part)) {
            int row;
            page = malloc((size_t)page_width * (drawn_part.bottom - drawn_part.top) * sizeof(*page));
            if (page == NULL) {
                break;
            }
            for (row = drawn_part.top; row < drawn_part.bottom; row++) {
                memcpy(page + (row - drawn_part.top) * page_width, pixels + row * client_w + drawn_part.left,
                       (size_t)page_width * sizeof(*page));
            }
        }
    }

    for (i = 0; i < s->count; i++) {
        const struct hud_item *it = &s->items[i];
        int x0 = shown->left + round_i(it->x * sx);
        int y0 = shown->top + round_i(it->y * sy);
        int x1 = shown->left + round_i((it->x + it->w) * sx);
        int y1 = shown->top + round_i((it->y + it->h) * sy);
        int hovered = is_hovered(it, s->has_hover, s->hover_game_x, s->hover_game_y);

        item_extent(it, shown, sx, sy, &extent);
        if (!IntersectRect(&common, &extent, &drawn_part)) {
            continue;
        }
        switch (it->kind) {
        case HUD_ITEM_TEXT:
            if (!use_fonts) {
                break;
            }
            if (is_main && option(OPTION_MODERN_HUD) && s->topbar.mode != HUD_TOPBAR_NONE && it->y < 18) {
                break; /* top bar renders its own reactive typography */
            }
            GdiFlush();
            draw_hd_text(present_dc, it->text, x0, y0, it->w, it->a, it->rgb1, sx, sy, it->b, 0, NULL);
            break;

        case HUD_ITEM_PITBOARD:
            if (!use_fonts) {
                break;
            }
            {
                RECT r;
                HFONT f, of;
                SIZE sz;
                int fh = max(12, round_i((y1 - y0) * 0.88));
                int pad = max(3, round_i(3.0 * sx));
                int tight_x1;
                f = get_cached_font(HUD_FONT_DISPLAY_MONO, fh, FW_HEAVY, 0, 0);
                of = (HFONT)SelectObject(present_dc, f);
                GetTextExtentPoint32A(present_dc, it->text, (int)strlen(it->text), &sz);
                tight_x1 = min(x1, x0 + sz.cx + pad * 2);
                if (tight_x1 < x0 + sz.cx + pad * 2) {
                    tight_x1 = x0 + sz.cx + pad * 2;
                }
                blend_vgrad(pixels, client_w, client_h, x0, y0, tight_x1, y1,
                            215, 28, 30, 255, 168, 16, 20, 255);
                blend_frame(pixels, client_w, client_h, x0, y0, tight_x1, y1, max(1, t),
                            245, 130, 130, 200, 90, 10, 12, 230);
                GdiFlush();
                SetRect(&r, x0 + pad, y0, tight_x1 - pad, y1);
                SetBkMode(present_dc, TRANSPARENT);
                SetTextColor(present_dc, RGB(252, 252, 254));
                DrawTextA(present_dc, it->text, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
                SelectObject(present_dc, of);
            }
            break;

        case HUD_ITEM_PANEL_BOX:
            if (!use_vec || !use_fonts) {
                break;
            }
            {
                int hdr_h = round_i(26.0 * sy);
                int sh = max(4, round_i(5.0 * sy));
                blend_shadow(pixels, client_w, client_h, x0, y0, x1, y1, sh, 125);
                /* Frosted dark motorsport slate glass body. */
                blend_vgrad(pixels, client_w, client_h, x0, y0 + hdr_h, x1, y1,
                            18, 28, 38, 214, 10, 16, 24, 224);
                /* Elevated metallic slate header band. */
                blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y0 + hdr_h,
                            46, 62, 80, 236, 22, 32, 44, 236);
                /* Subtle specular sheen along header top and motorsport divider below header. */
                blend_rect(pixels, client_w, client_h, x0 + t, y0 + t, x1 - t, y0 + t * 2, 210, 224, 240, 110);
                blend_rect(pixels, client_w, client_h, x0 + t, y0 + hdr_h - t, x1 - t, y0 + hdr_h, 190, 42, 42, 200);
                bring_back_page(page, s->on_top, ON_BOXES | ON_ICONS, pixels, client_w, x0, y0, x1, y1, shown, game_w, game_h);
                /* Crisp 3D outer metallic bevel. */
                blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, max(1, t),
                            215, 226, 240, 235, 16, 22, 30, 245);
                blend_frame(pixels, client_w, client_h, x0 + t, y0 + t, x1 - t, y1 - t, 1,
                            140, 158, 178, 120, 4, 8, 14, 160);
                if (it->text[0] != '\0') {
                    RECT hr;
                    SetRect(&hr, x0 + t * 4, y0, x1 - t * 4, y0 + hdr_h);
                    GdiFlush();
                    draw_hd_text(present_dc, it->text, 0, 0, it->w - 16, HUD_FONT_HEADING_SHADOW,
                                 RGB(246, 250, 255), sx, sy, -1, 1, &hr);
                }
            }
            break;

        case HUD_ITEM_GLASS_BUTTON:
            if (!use_vec) {
                break;
            }
            {
                int pressed = (it->a & 1) != 0;
                int focused = (it->a & 2) != 0;
                int dimmed = (it->a & 4) != 0;
                int centered = (it->a & 8) != 0;
                int bt = max(1, round_i(sy * 1.15));
                int mid_y = (y0 + y1) / 2;

                if (!pressed) {
                    blend_shadow(pixels, client_w, client_h, x0, y0, x1, y1, max(2, round_i(2.5 * sy)), 85);
                    /* Translucent dark frosted glass with subtle top sheen. */
                    blend_vgrad(pixels, client_w, client_h, x0, y0, x1, mid_y,
                                hovered ? 52 : 30, hovered ? 68 : 42, hovered ? 86 : 54, dimmed ? 120 : 175,
                                hovered ? 32 : 18, hovered ? 44 : 26, hovered ? 58 : 34, dimmed ? 130 : 185);
                    blend_vgrad(pixels, client_w, client_h, x0, mid_y, x1, y1,
                                hovered ? 22 : 12, hovered ? 32 : 18, hovered ? 44 : 26, dimmed ? 135 : 195,
                                hovered ? 16 : 8, hovered ? 24 : 14, hovered ? 34 : 20, dimmed ? 140 : 205);
                    /* Crisp metallic raised bevel. */
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                hovered ? 246 : 220, hovered ? 250 : 228, hovered ? 255 : 238, dimmed ? 140 : 235,
                                8, 12, 16, 245);
                    blend_frame(pixels, client_w, client_h, x0 + bt, y0 + bt, x1 - bt, y1 - bt, 1,
                                180, 195, 212, hovered ? 120 : 75, 20, 28, 36, 140);
                } else {
                    /* Sunken pressed glass button. */
                    blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                                8, 14, 22, 215, 24, 34, 46, 200);
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                6, 10, 14, 245, 200, 212, 224, 225);
                    blend_frame(pixels, client_w, client_h, x0 + bt, y0 + bt, x1 - bt, y1 - bt, 1,
                                14, 20, 28, 170, 120, 134, 148, 100);
                }
                if (focused) {
                    blend_frame(pixels, client_w, client_h, x0 - bt, y0 - bt, x1 + bt, y1 + bt, max(1, bt),
                                232, 42, 42, 240, 180, 22, 24, 240);
                }
                if (it->text[0] != '\0') {
                    RECT br;
                    int ul = (it->f > 0 && it->e >= 0) ? it->e : -1;
                    int shift = pressed ? max(1, round_i(sy)) : 0;
                    COLORREF tc = dimmed ? RGB(165, 172, 182) : RGB(248, 250, 254);
                    SetRect(&br, x0 + shift, y0 + shift, x1 + shift, y1 + shift);
                    GdiFlush();
                    draw_hd_text(present_dc, it->text,
                                 shown->left + round_i((it->c + (pressed ? 1 : 0)) * sx),
                                 shown->top + round_i((it->d + (pressed ? 1 : 0)) * sy),
                                 it->w - 10, it->b, tc, sx, sy, ul, centered, &br);
                }
            }
            break;

        case HUD_ITEM_TOGGLE_BUTTON:
            if (!use_vec) {
                break;
            }
            {
                int checked = (it->a & 1) != 0;
                int dimmed = (it->a & 2) != 0;
                int bx1 = shown->left + round_i((it->x + 32) * sx);
                int by1 = shown->top + round_i((it->y + 26) * sy);
                int bt = max(1, round_i(sy * 1.1));
                double cx = (x0 + bx1) * 0.5;
                double cy = (y0 + by1) * 0.5;
                double outer_r = (by1 - y0) * 0.30;
                double inner_r = outer_r * 0.58;

                if (!checked) {
                    blend_vgrad(pixels, client_w, client_h, x0, y0, bx1, by1,
                                hovered ? 46 : 26, hovered ? 60 : 38, hovered ? 76 : 50, 185,
                                10, 16, 24, 200);
                    blend_frame(pixels, client_w, client_h, x0, y0, bx1, by1, bt,
                                220, 228, 238, 235, 10, 14, 18, 245);
                    blend_ring(pixels, client_w, client_h, cx + 1.0, cy + 1.0, outer_r, inner_r, 8, 10, 14, 200);
                    blend_ring(pixels, client_w, client_h, cx, cy, outer_r, inner_r, 208, 216, 228, 240);
                } else {
                    blend_vgrad(pixels, client_w, client_h, x0, y0, bx1, by1,
                                12, 20, 30, 215, 28, 42, 58, 205);
                    blend_frame(pixels, client_w, client_h, x0, y0, bx1, by1, bt,
                                8, 12, 16, 245, 205, 216, 228, 230);
                    blend_ring(pixels, client_w, client_h, cx + 1.0, cy + 1.0, outer_r, inner_r, 8, 10, 14, 210);
                    blend_ring(pixels, client_w, client_h, cx, cy, outer_r, inner_r, 245, 210, 62, 255);
                    blend_disc(pixels, client_w, client_h, cx, cy, inner_r * 0.62, 245, 210, 62, 245);
                }
                if (it->text[0] != '\0') {
                    int ul = (it->f > 0 && it->e >= 0) ? it->e : -1;
                    COLORREF tc = dimmed ? RGB(165, 172, 182) : RGB(248, 250, 254);
                    GdiFlush();
                    draw_hd_text(present_dc, it->text, shown->left + round_i(it->c * sx),
                                 shown->top + round_i(it->d * sy), 0, HUD_FONT_OUTLINE, tc, sx, sy, ul, 0, NULL);
                }
            }
            break;

        case HUD_ITEM_SMALL_BUTTON:
            if (!use_vec) {
                break;
            }
            {
                int icon = it->a;
                int pressed = it->b != 0;
                int bt = max(1, round_i(sy * 1.0));
                double cx = (x0 + x1) * 0.5 + (pressed ? sy * 0.6 : 0.0);
                double cy = (y0 + y1) * 0.5 + (pressed ? sy * 0.6 : 0.0);
                double sz = min(x1 - x0, y1 - y0) * 0.28;
                int bar_t = max(2, round_i(sz * 0.42));

                if (!pressed) {
                    blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                                hovered ? 52 : 30, hovered ? 68 : 42, hovered ? 86 : 54, 185,
                                12, 18, 26, 200);
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                220, 228, 238, 235, 10, 14, 18, 245);
                } else {
                    blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                                10, 14, 20, 215, 26, 36, 48, 205);
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                8, 12, 16, 245, 205, 216, 228, 230);
                }
                if (icon == HUD_ICON_PLUS) {
                    int ix = round_i(cx), iy = round_i(cy), hlen = max(3, round_i(sz));
                    /* Drop shadow + brushed silver plus. */
                    blend_rect(pixels, client_w, client_h, ix - hlen + 1, iy - bar_t / 2 + 1,
                               ix + hlen + 1, iy - bar_t / 2 + bar_t + 1, 6, 8, 12, 210);
                    blend_rect(pixels, client_w, client_h, ix - bar_t / 2 + 1, iy - hlen + 1,
                               ix - bar_t / 2 + bar_t + 1, iy + hlen + 1, 6, 8, 12, 210);
                    blend_rect(pixels, client_w, client_h, ix - hlen, iy - bar_t / 2,
                               ix + hlen, iy - bar_t / 2 + bar_t, 220, 228, 238, 250);
                    blend_rect(pixels, client_w, client_h, ix - bar_t / 2, iy - hlen,
                               ix - bar_t / 2 + bar_t, iy + hlen, 220, 228, 238, 250);
                } else if (icon == HUD_ICON_MINUS) {
                    int ix = round_i(cx), iy = round_i(cy), hlen = max(3, round_i(sz));
                    blend_rect(pixels, client_w, client_h, ix - hlen + 1, iy - bar_t / 2 + 1,
                               ix + hlen + 1, iy - bar_t / 2 + bar_t + 1, 6, 8, 12, 210);
                    blend_rect(pixels, client_w, client_h, ix - hlen, iy - bar_t / 2,
                               ix + hlen, iy - bar_t / 2 + bar_t, 220, 228, 238, 250);
                } else {
                    /* Reset / cycle ring icon. */
                    blend_ring(pixels, client_w, client_h, cx + 1.0, cy + 1.0, sz * 1.05, sz * 0.55, 6, 8, 12, 210);
                    blend_ring(pixels, client_w, client_h, cx, cy, sz * 1.05, sz * 0.55, 220, 228, 238, 250);
                    blend_disc(pixels, client_w, client_h, cx + sz * 0.55, cy - sz * 0.55, sz * 0.30, 220, 228, 238, 250);
                }
            }
            break;

        case HUD_ITEM_DROPDOWN_BUTTON:
            if (!use_vec) {
                break;
            }
            {
                int bt = max(1, round_i(sy * 1.1));
                int btn_r = shown->left + round_i((it->x + 32) * sx);
                int by1 = shown->top + round_i((it->y + 26) * sy);
                double cx = (x0 + btn_r) * 0.5;
                double cy = (y0 + by1) * 0.5;
                double hw = (btn_r - x0) * 0.22;
                double th = (by1 - y0) * 0.26;
                int bar_y = round_i(cy + th * 0.75);

                /* Left raised arrow button. */
                blend_vgrad(pixels, client_w, client_h, x0, y0, btn_r, by1,
                            hovered ? 54 : 32, hovered ? 70 : 44, hovered ? 88 : 56, 190,
                            14, 20, 30, 205);
                blend_frame(pixels, client_w, client_h, x0, y0, btn_r, by1, bt,
                            224, 232, 242, 240, 10, 14, 18, 245);
                /* Vector downward triangle + bar chevron (matching PANEL.EDY sprite 22). */
                blend_triangle_down(pixels, client_w, client_h, cx + 1.0, cy - th * 0.65 + 1.0, hw, th, 6, 8, 12, 210);
                blend_triangle_down(pixels, client_w, client_h, cx, cy - th * 0.65, hw, th, 220, 228, 238, 250);
                blend_rect(pixels, client_w, client_h, round_i(cx - hw), bar_y,
                           round_i(cx + hw), bar_y + max(2, bt), 220, 228, 238, 245);

                /* Right sunken glass value box. */
                blend_vgrad(pixels, client_w, client_h, btn_r, y0, x1, by1,
                            10, 16, 24, 210, 20, 30, 40, 200);
                blend_frame(pixels, client_w, client_h, btn_r, y0, x1, by1, bt,
                            8, 12, 16, 245, 205, 216, 228, 225);

                if (it->text[0] != '\0') {
                    RECT vr;
                    SetRect(&vr, btn_r + round_i(8.0 * sx), y0, x1 - round_i(6.0 * sx), by1);
                    GdiFlush();
                    draw_hd_text(present_dc, it->text, vr.left, shown->top + round_i((it->y + 6) * sy),
                                 it->w - 44, HUD_FONT_REGULAR, RGB(248, 250, 254), sx, sy, -1, 0, NULL);
                }
            }
            break;

        case HUD_ITEM_CAR_STRIP:
            if (!use_vec || !use_fonts) {
                break;
            }
            {
                int bt = max(1, round_i(sy * 1.1));
                blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                            10, 16, 24, 210, 22, 32, 44, 200);
                blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                            8, 12, 16, 245, 205, 216, 228, 225);
            }
            break;

        case HUD_ITEM_PICTURE_FRAME:
            if (!use_vec) {
                break;
            }
            {
                int pressed = (it->a & 1) != 0;
                int focused = (it->a & 2) != 0;
                int bt = max(1, round_i(sy * 1.35));

                if (hovered && !pressed) {
                    /* Subtle glass hover sheen across the picture button. */
                    blend_vgrad(pixels, client_w, client_h, x0 + bt, y0 + bt, x1 - bt, y1 - bt,
                                255, 255, 255, 34, 255, 255, 255, 8);
                }
                if (!pressed) {
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                hovered ? 248 : 222, hovered ? 250 : 230, hovered ? 255 : 238, 235,
                                10, 14, 18, 245);
                } else {
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                8, 12, 16, 245, 215, 224, 234, 235);
                }
                if (focused) {
                    int ft = max(2, round_i(sy * 1.7));
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, ft,
                                236, 44, 44, 245, 190, 22, 26, 245);
                }
            }
            break;

        case HUD_ITEM_ICON:
            if (is_shown_icon(it)) {
                if (it->c == ICON_PLATE_PAGE && page == NULL) {
                    break;
                }
                GdiFlush();
                if (it->c == ICON_PLATE_PAGE) {
                    hide_symbol(it, page, pixels, client_w, x0, y0, x1, y1, sx, sy);
                }
                render_icon(it, present_dc, pixels, client_w, client_h, x0, y0, x1, y1, sx, sy, hovered);
                bring_back_page(page, s->on_top, ON_ICONS, pixels, client_w, x0, y0, x1, y1, shown, game_w, game_h);
            }
            break;

        case HUD_ITEM_COVER:
            if (page != NULL) {
                int row, from = clamp_int(x0, drawn_part.left, drawn_part.right);
                int to = clamp_int(x1, drawn_part.left, drawn_part.right);
                GdiFlush();
                for (row = max(y0, drawn_part.top); row < y1 && row < drawn_part.bottom && from < to; row++) {
                    memcpy(pixels + row * client_w + from, page + (row - drawn_part.top) * page_width + from - drawn_part.left,
                           (size_t)(to - from) * sizeof(*page));
                }
            }
            break;

        case HUD_ITEM_OVERLAY:
            bring_back_page(page, s->on_top, it->a, pixels, client_w, x0, y0, x1, y1, shown, game_w, game_h);
            break;

        case HUD_ITEM_SHADED_BOX:
            if (!use_vec || !use_fonts) {
                break;
            }
            {
                int alpha = it->a == 0 ? 225 : (it->a >= 0x700 ? 175 : 155);
                blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                            14, 22, 32, alpha, 8, 14, 22, min(235, alpha + 18));
                bring_back_page(page, s->on_top, ON_BOXES | ON_ICONS, pixels, client_w, x0, y0, x1, y1, shown, game_w, game_h);
                if (it->b) {
                    blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, max(1, t),
                                GetRValue(it->rgb1), GetGValue(it->rgb1), GetBValue(it->rgb1), 220,
                                GetRValue(it->rgb2), GetGValue(it->rgb2), GetBValue(it->rgb2), 235);
                }
            }
            break;

        case HUD_ITEM_BEVEL:
            if (!use_vec) {
                break;
            }
            {
                int inset = it->a != 0;
                COLORREF tl = inset ? it->rgb2 : it->rgb1;
                COLORREF br = inset ? it->rgb1 : it->rgb2;
                blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, max(1, round_i(sy * 0.9)),
                            GetRValue(tl), GetGValue(tl), GetBValue(tl), 230,
                            GetRValue(br), GetGValue(br), GetBValue(br), 235);
            }
            break;

        case HUD_ITEM_TEXT_FIELD:
            if (!((it->a & FIELD_ONLY_TEXT) != 0 ? use_fonts : use_vec)) {
                break;
            }
            {
                int inset = (it->a & 1) != 0;
                int has_border = (it->a & 2) != 0;
                int has_bg = (it->a & 4) != 0;
                int bt = max(1, round_i(sy * 1.0));
                RECT caret;
                if (has_bg) {
                    blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                                8, 14, 22, 210, 16, 24, 34, 200);
                }
                if (has_border) {
                    if (inset) {
                        blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                    218, 226, 236, 230, 8, 12, 16, 240);
                    } else {
                        blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, bt,
                                    8, 12, 16, 240, 218, 226, 236, 230);
                    }
                }
                GdiFlush();
                draw_field_text(present_dc, it, shown, sx, sy, &caret);
                GdiFlush();
                blend_rect(pixels, client_w, client_h, caret.left, caret.top, caret.right, caret.bottom, 248, 250, 254, 255);
            }
            break;

        case HUD_ITEM_STAT_BAR:
            if (!use_vec) {
                break;
            }
            {
                int fill_milli = it->a;
                int rtl = (it->b & 1) != 0;
                int style = (it->b >> 1) & 3;
                int has_frame = (it->b & 8) != 0;
                int bw = max(1, x1 - x0);
                int fill_w = (bw * fill_milli + 500) / 1000;
                int fx0 = rtl ? (x1 - fill_w) : x0;
                int fx1 = rtl ? x1 : (x0 + fill_w);
                int bt = max(1, round_i(sy * 1.0));

                if (style == HUD_BAR_RANGE) {
                    blend_rect(pixels, client_w, client_h, x0, y0, x1, y1,
                               GetRValue(it->rgb1), GetGValue(it->rgb1), GetBValue(it->rgb1), 230);
                } else if (has_frame) {
                    blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                                8, 12, 18, 200, 18, 24, 32, 190);
                }
                if (fill_w > 0) {
                    if (style == HUD_BAR_GRADIENT) {
                        /* Smooth F1 telemetry ramp from palette 0x17 to 0x21 (or vivid emerald->amber->crimson fallback). */
                        int r0 = GetRValue(it->rgb1), g0 = GetGValue(it->rgb1), b0 = GetBValue(it->rgb1);
                        int r1 = GetRValue(it->rgb2), g1 = GetGValue(it->rgb2), b1 = GetBValue(it->rgb2);
                        if (rtl) {
                            blend_hgrad(pixels, client_w, client_h, fx0, y0, fx1, y1, r1, g1, b1, r0, g0, b0, 245);
                        } else {
                            blend_hgrad(pixels, client_w, client_h, fx0, y0, fx1, y1, r0, g0, b0, r1, g1, b1, 245);
                        }
                    } else {
                        int r = GetRValue(it->rgb2), g = GetGValue(it->rgb2), b = GetBValue(it->rgb2);
                        blend_vgrad(pixels, client_w, client_h, fx0, y0, fx1, y1,
                                    min(255, r + 24), min(255, g + 24), min(255, b + 24), 245,
                                    max(0, r - 24), max(0, g - 24), max(0, b - 24), 245);
                    }
                    /* Subtle glossy top highlight along filled bar. */
                    blend_rect(pixels, client_w, client_h, fx0, y0, fx1, y0 + max(1, (y1 - y0) / 3), 255, 255, 255, 42);
                }
                if (has_frame) {
                    blend_frame(pixels, client_w, client_h, x0 - bt, y0 - bt, x1 + bt, y1 + bt, bt,
                                18, 24, 30, 240, 212, 220, 232, 230);
                }
                if (it->text[0] != '\0') {
                    GdiFlush();
                    draw_hd_text(present_dc, it->text, shown->left + round_i(it->c * sx),
                                 shown->top + round_i(it->d * sy), 0, HUD_FONT_REGULAR,
                                 RGB(248, 250, 254), sx, sy, -1, 0, NULL);
                }
            }
            break;

        case HUD_ITEM_TOOLTIP:
            if (!use_vec && !option(OPTION_MODERN_HUD)) {
                break;
            }
            {
                int sh = max(3, round_i(3.0 * sy));
                RECT tr;
                blend_shadow(pixels, client_w, client_h, x0, y0, x1, y1, sh, 110);
                blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                            238, 242, 248, 248, 214, 220, 228, 248);
                blend_frame(pixels, client_w, client_h, x0, y0, x1, y1, max(1, t),
                            255, 255, 255, 255, 44, 52, 64, 255);
                SetRect(&tr, x0 + max(3, round_i(3.0 * sx)), y0, x1 - max(2, round_i(2.0 * sx)), y1);
                GdiFlush();
                draw_hd_text(present_dc, it->text, tr.left, tr.top, it->w - 6, HUD_FONT_REGULAR,
                             RGB(16, 20, 26), sx, sy, -1, 1, &tr);
            }
            break;

        case HUD_ITEM_MENU_ROW:
            if (!use_fonts || (!use_vec && !option(OPTION_MODERN_HUD))) {
                break;
            }
            if (it->a) {
                blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                            232, 238, 246, 242, 204, 212, 224, 242);
            } else {
                blend_vgrad(pixels, client_w, client_h, x0, y0, x1, y1,
                            18, 26, 36, 195, 12, 18, 28, 205);
            }
            break;
        }
    }

    free(page);
    if (is_main) {
        render_topbar(&s->topbar, present_dc, pixels, client_w, client_h, &client, shown);
    }
}
