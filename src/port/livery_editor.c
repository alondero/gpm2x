/* The livery editor: the panel that "Select Car Colours" opens with the option livery_editor. See livery_editor.h.
 *
 * What it shows, from the left:
 *   - the 13 teams of a new game, each with its car as the track shows it;
 *   - the liveries of the seasons since 1996, five to a page; a click gives the chosen team that livery;
 *   - the car of the chosen team from above and from the side, the helmet of its drivers, and the car on the track
 *     in its 16 headings;
 *   - the paint groups of the layout, each with a colour of its own: one of the 256 colours of the game's pictures,
 *     or any colour from the square and the strip beside them.
 *
 * Every colour that is not one of the game's 256 goes through the paint layer (src/platform/paint.h): a picture of a
 * car is marked with the context of its livery, a patch of the editor with a context of its own.
 */
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <stdio.h>
#include <string.h>
#include "control.h"
#include "team.h"
#include "../platform/paint.h"
#include "hud_bridge.h"
#include "livery.h"
#include "livery_editor.h"
/* The file dialogs of Windows need the alignment they were built with, not the game's. */
#pragma pack(push, 8)
#include <windows.h>
#include <commdlg.h>
#pragma pack(pop)

extern unsigned int framebuffer;
extern int panel_x;
extern int panel_y;
extern int panel_control;
extern int panel_control_count;
extern unsigned int panel_flags;
extern unsigned int panel_event;
extern unsigned int panel_title_height;
extern int mouse_x;
extern int mouse_y;
extern char text_colour;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned char team_names[];
extern short page_context;
extern int main_window;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_title(int as_heading);
int draw_panel_control(int control, int flags);
int fill_area(int x, int y, int width, int height, int colour);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int letter_width(char letter, int font);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw,
                unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key,
                      int key_position, int picture, unsigned int flags);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int add_panel_press_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int close_panel(int flags);
int load_backdrop(char *name, int flags);
int save_screen(void);
unsigned int load_file(const char *name, void *buffer, unsigned int size);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int return_to_teams_panel(void);
int restart_teams_panel(void);
void stop_game_timer(void);
void restart_timers(void);

/* The panel: 608 by 416 at (16, 32). The places below are on the screen. */
#define PX 16
#define PY 32
#define PW 608
#define PH 416

#define TEAMS 13
#define TEAM_X 20
#define TEAM_Y 58
#define TEAM_W 232
#define ROW_H 20
#define LIST_HEADING 0 /* the heading of the car on the track that the list shows */

#define PRESET_X 20
#define PRESET_Y 348
#define PRESET_W 232
#define PRESET_H 19
#define LIVERY_EDITOR_PRESETS_PER_PAGE 5
#define PRESET_PAGES ((LIVERY_PRESETS + LIVERY_EDITOR_PRESETS_PER_PAGE - 1) / LIVERY_EDITOR_PRESETS_PER_PAGE)
#define PAGE_PREV_X 196
#define PAGE_NEXT_X 220
#define PAGE_Y 324

#define TOP_X 258
#define TOP_Y 58
#define TOP_W 105
#define TOP_H 240
#define SIDE_X 366
#define SIDE_Y 58
#define HELMET_X 366
#define HELMET_Y 122
#define SPRITE_X 494
#define SPRITE_Y 122
#define SPRITE_STEP 32
#define LAYOUT_PREV_X 258
#define LAYOUT_NEXT_X 282
#define LAYOUT_Y 340
#define LAYOUT_LABEL_W (LIVERY_EDITOR_PALETTE_X - 6 - TOP_X) /* the room for the name of the layout, left of the palette */

#define CHIP_X 366
#define CHIP_Y 256
#define CHIP_W 22
#define CHIP_H 16
#define CHIP_STEP 26
#define SWATCH_X 576
#define SWATCH_W 46
#define INFO_X 542
#define BUTTON_Y 366
#define OK_X 556
#define CANCEL_X 490
#define FOOT_Y 398

#define BLACK 0x0a
#define WHITE 0x0b
#define CHOSEN 0x0d
#define SHOWN 0xdc

static int team;        /* the team that is being painted */
static int group;       /* the paint group of its layout that is being given a colour */
static int preset_page;
static int hue;         /* 0 to 359, the hue of the square */
static unsigned char kept_colours[LIVERY_STATE]; /* what Cancel puts back */
static unsigned char kept_liveries[TEAMS];
static int chip_control[LIVERY_GROUPS];

/* Paint contexts of the editor's own colours. */
static int chip_context[LIVERY_GROUPS];
static int swatch_context;
static int palette_context;
static int square_context[LIVERY_EDITOR_SQUARE_N]; /* one for every value, the saturation going down the column */
static int hue_context;
static unsigned char square_rows[LIVERY_EDITOR_SQUARE_N];
static unsigned char hue_rows[LIVERY_EDITOR_SQUARE_N];
static unsigned char half_top[TOP_W * TOP_H];
static unsigned char half_mask[TOP_W * TOP_H];

static void livery_editor_action(void);

/* The livery whose pictures the game draws for the chosen team, and the layout it drives. */
static int layout(void)
{
    return teams[team].livery;
}

static int chosen_layout(void)
{
    return livery_layout(layout());
}

static void flat_table(unsigned int *table, int red, int green, int blue)
{
    int i;

    for (i = 0; i < 256; i++) {
        table[i] = paint_colour(red, green, blue);
    }
}

static void hsv_to_rgb(double h, double s, double v, int *red, int *green, int *blue)
{
    double sector, f, p, q, t, r, g, b;
    int k;

    h = h - 360.0 * (int)(h / 360.0);
    if (h < 0.0) {
        h += 360.0;
    }
    sector = h / 60.0;
    k = (int)sector;
    if (k > 5) {
        k = 5;
    }
    f = sector - k;
    p = v * (1.0 - s);
    q = v * (1.0 - s * f);
    t = v * (1.0 - s * (1.0 - f));
    switch (k) {
    case 0:
        r = v; g = t; b = p;
        break;
    case 1:
        r = q; g = v; b = p;
        break;
    case 2:
        r = p; g = v; b = t;
        break;
    case 3:
        r = p; g = q; b = v;
        break;
    case 4:
        r = t; g = p; b = v;
        break;
    default:
        r = v; g = p; b = q;
        break;
    }
    *red = (int)(r * 255.0 + 0.5);
    *green = (int)(g * 255.0 + 0.5);
    *blue = (int)(b * 255.0 + 0.5);
}

/* The hue of a colour, and where it lies in the square: saturation and value. */
static void rgb_to_hsv(int red, int green, int blue, int *h, double *s, double *v)
{
    double r = red / 255.0, g = green / 255.0, b = blue / 255.0;
    double most = r > g ? (r > b ? r : b) : (g > b ? g : b);
    double least = r < g ? (r < b ? r : b) : (g < b ? g : b);
    double span = most - least, hue;

    *s = most > 0.0 ? span / most : 0.0;
    *v = most;
    if (span <= 0.0) {
        return; /* grey: the hue stays as it was */
    }
    if (most == r) {
        hue = 60.0 * ((g - b) / span);
    }
    else if (most == g) {
        hue = 60.0 * ((b - r) / span) + 120.0;
    }
    else {
        hue = 60.0 * ((r - g) / span) + 240.0;
    }
    if (hue < 0.0) {
        hue += 360.0;
    }
    if (hue >= 360.0) {
        hue -= 360.0;
    }
    *h = (int)(hue + 0.5) % 360;
}

/* The colours of the square and the strip for the hue that is chosen. */
static void set_square_tables(void)
{
    unsigned int table[256];
    int col, row, r, g, b;

    flat_table(table, 0, 0, 0);
    for (col = 0; col < LIVERY_EDITOR_SQUARE_N; col++) {
        for (row = 0; row < LIVERY_EDITOR_SQUARE_N; row++) {
            hsv_to_rgb((double)hue, (row + 0.5) / LIVERY_EDITOR_SQUARE_N, (col + 0.5) / LIVERY_EDITOR_SQUARE_N, &r, &g, &b);
            table[square_rows[row]] = paint_colour(r, g, b);
        }
        paint_context_set(square_context[col], table);
    }
    for (row = 0; row < LIVERY_EDITOR_SQUARE_N; row++) {
        hsv_to_rgb((row + 0.5) * 360.0 / LIVERY_EDITOR_SQUARE_N, 1.0, 1.0, &r, &g, &b);
        table[hue_rows[row]] = paint_colour(r, g, b);
    }
    paint_context_set(hue_context, table);
}

static void close_contexts(void)
{
    int i;

    for (i = 0; i < LIVERY_GROUPS; i++) {
        if (chip_context[i] != 0) {
            paint_context_close(chip_context[i]);
        }
        chip_context[i] = 0;
    }
    for (i = 0; i < LIVERY_EDITOR_SQUARE_N; i++) {
        if (square_context[i] != 0) {
            paint_context_close(square_context[i]);
        }
        square_context[i] = 0;
    }
    if (swatch_context != 0) {
        paint_context_close(swatch_context);
    }
    if (palette_context != 0) {
        paint_context_close(palette_context);
    }
    if (hue_context != 0) {
        paint_context_close(hue_context);
    }
    swatch_context = palette_context = hue_context = 0;
}

static int open_contexts(void)
{
    unsigned int table[256];
    int i, r, g, b, wanted = 0;

    memset(chip_context, 0, sizeof(chip_context));
    memset(square_context, 0, sizeof(square_context));
    swatch_context = palette_context = hue_context = 0;
    for (i = 0; i < LIVERY_EDITOR_SQUARE_N; i++) {
        square_rows[i] = (unsigned char)(i + 1);
        hue_rows[i] = (unsigned char)(i + 1);
    }
    for (i = 0; i < 256; i++) {
        livery_palette_colour(i, &r, &g, &b);
        table[i] = paint_colour(r, g, b);
    }
    palette_context = paint_context_open(table);
    flat_table(table, 255, 255, 255);
    swatch_context = paint_context_open(table);
    hue_context = paint_context_open(table);
    for (i = 0; i < LIVERY_GROUPS; i++) {
        chip_context[i] = paint_context_open(table);
    }
    for (i = 0; i < LIVERY_EDITOR_SQUARE_N; i++) {
        square_context[i] = paint_context_open(table);
    }
    if (palette_context == 0 || swatch_context == 0 || hue_context == 0) {
        return 0;
    }
    for (i = 0; i < LIVERY_GROUPS; i++) {
        wanted |= chip_context[i] == 0;
    }
    for (i = 0; i < LIVERY_EDITOR_SQUARE_N; i++) {
        wanted |= square_context[i] == 0;
    }
    return !wanted;
}

/* A picture into the framebuffer, every pixel of it step times as large; a byte of 0 leaves what was there. */
static void put_picture(const unsigned char *picture, int width, int height, int x, int y, int step)
{
    unsigned char *screen = (unsigned char *)framebuffer;
    int row, col, dy, dx;

    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            unsigned char byte = picture[row * width + col];
            if (byte == 0) {
                continue;
            }
            for (dy = 0; dy < step; dy++) {
                int py = y + row * step + dy;
                if (py < 0 || py >= PAINT_HEIGHT) {
                    continue;
                }
                for (dx = 0; dx < step; dx++) {
                    int px = x + col * step + dx;
                    if (px >= 0 && px < PAINT_WIDTH) {
                        screen[py * PAINT_WIDTH + px] = byte;
                    }
                }
            }
        }
    }
}

static void put_byte(int x, int y, int width, int height, unsigned char byte)
{
    unsigned char *screen = (unsigned char *)framebuffer;
    int row, col;

    for (row = 0; row < height; row++) {
        if (y + row < 0 || y + row >= PAINT_HEIGHT) {
            continue;
        }
        for (col = 0; col < width; col++) {
            if (x + col >= 0 && x + col < PAINT_WIDTH) {
                screen[(y + row) * PAINT_WIDTH + x + col] = byte;
            }
        }
    }
}

static void draw_view(int livery, int view, int heading, int x, int y, int step, int scene)
{
    const unsigned char *picture;
    const unsigned char *mask;
    int width = 0, height = 0;

    picture = livery_view(view, livery, heading, &width, &height, &mask);
    if (picture == NULL) {
        return;
    }
    put_picture(picture, width, height, x, y, step);
    livery_picture_drawn(livery, livery_layout(livery) < LIVERY_COUNT ? scene : 0, picture, mask, x, y, width, height,
                         step);
}

/* The car from above at half its size, as the game draws a picture that large. */
static void draw_top_view(void)
{
    const unsigned char *picture;
    const unsigned char *mask;
    int width = 0, height = 0, row, col;

    picture = livery_view(LIVERY_VIEW_TOP, layout(), 0, &width, &height, &mask);
    if (picture == NULL || width != TOP_W * 2 || height != TOP_H * 2 || mask == NULL) {
        return;
    }
    for (row = 0; row < TOP_H; row++) {
        for (col = 0; col < TOP_W; col++) {
            int at = (row * 2 + 1) * width + col * 2 + 1;
            half_top[row * TOP_W + col] = picture[at];
            half_mask[row * TOP_W + col] = mask[at];
        }
    }
    put_picture(half_top, TOP_W, TOP_H, TOP_X, TOP_Y, 1);
    livery_picture_drawn(layout(), 0, half_top, half_mask, TOP_X, TOP_Y, TOP_W, TOP_H, 1);
}

static void frame(int x, int y, int width, int height, int colour)
{
    draw_line(x, y, x + width, y, colour);
    draw_line(x, y + height - 1, x + width, y + height - 1, colour);
    draw_line(x, y, x, y + height, colour);
    draw_line(x + width - 1, y, x + width - 1, y + height, colour);
}

static void team_name(int index, char *out, int size)
{
    char raw[21];
    int length, i;

    memcpy(raw, &team_names[(unsigned int)teams[index].name * 0x14], 20);
    raw[20] = 0;
    length = (int)strlen(raw);
    while (length > 0 && raw[length - 1] == ' ') {
        length--;
    }
    for (i = 0; i < length && i < size - 1; i++) {
        out[i] = raw[i];
    }
    out[i] = 0;
}

static int text_width(const char *text, int font)
{
    int width = 0;

    while (*text != 0) {
        width += letter_width(*text++, font);
    }
    return width;
}

static void draw_teams(void)
{
    char name[24];
    int i;

    for (i = 0; i < TEAMS; i++) {
        int y = TEAM_Y + i * ROW_H;
        if (i == team) {
            fill_area(TEAM_X, y, TEAM_W, ROW_H, CHOSEN);
        }
        text_colour = i == team ? SHOWN : WHITE;
        team_name(i, name, sizeof(name));
        draw_text((unsigned char *)name, TEAM_X + 4, y + 2, 0);
        draw_view(teams[i].livery, LIVERY_VIEW_SPRITE_A, LIST_HEADING, TEAM_X + TEAM_W - 20, y + 2, 2, 0);
    }
}

static void draw_presets(void)
{
    char text[64];
    int j;

    text_colour = SHOWN;
    draw_text((unsigned char *)"Presets", PRESET_X + 2, PRESET_Y - 22, 0);
    snprintf(text, sizeof(text), "%d/%d", preset_page + 1, PRESET_PAGES);
    text_colour = WHITE;
    draw_text((unsigned char *)text, PAGE_PREV_X - 6 - text_width(text, 0), PRESET_Y - 22, 0);
    for (j = 0; j < LIVERY_EDITOR_PRESETS_PER_PAGE; j++) {
        int preset = preset_page * LIVERY_EDITOR_PRESETS_PER_PAGE + j;
        if (preset < LIVERY_PRESETS) {
            snprintf(text, sizeof(text), "%d %s", livery_preset_year(preset), livery_preset_name(preset));
            draw_text((unsigned char *)text, PRESET_X + 4, PRESET_Y + j * PRESET_H + 1, 0);
        }
    }
}

static void draw_previews(void)
{
    char text[32];
    int heading;

    draw_top_view();
    draw_view(layout(), LIVERY_VIEW_SIDE, 0, SIDE_X, SIDE_Y, 2, 0);
    draw_view(layout(), LIVERY_VIEW_FRONT, 0, HELMET_X, HELMET_Y, 2, 1);
    for (heading = 0; heading < 16; heading++) {
        draw_view(layout(), LIVERY_VIEW_SPRITE_A, heading, SPRITE_X + (heading % 4) * SPRITE_STEP,
                  SPRITE_Y + (heading / 4) * SPRITE_STEP, 4, 0);
    }
    text_colour = SHOWN;
    team_name(team, text, sizeof(text));
    draw_text((unsigned char *)text, TOP_X, TOP_Y + TOP_H + 8, 0);
    text_colour = WHITE;
    if (livery_layout_name(chosen_layout())[0] != 0) {
        snprintf(text, sizeof(text), "%s", livery_layout_name(chosen_layout()));
    }
    else {
        snprintf(text, sizeof(text), "Layout %d/%d (1996)", chosen_layout() + 1, LIVERY_COUNT);
    }
    while (strlen(text) > 1 && text_width(text, 0) > LAYOUT_LABEL_W) {
        text[strlen(text) - 1] = 0;
    }
    draw_text((unsigned char *)text, TOP_X, TOP_Y + TOP_H + 26, 0);
}

static void draw_picker(void)
{
    unsigned char *screen = (unsigned char *)framebuffer;
    unsigned int table[256];
    char text[32];
    double s, v;
    int count = livery_group_count(layout());
    int g, i, r, gg, b, marker, h;

    /* The paint groups, each in the colour it has. */
    for (g = 0; g < LIVERY_GROUPS; g++) {
        int x = CHIP_X + g * CHIP_STEP;
        if (g < count) {
            livery_group_colour(layout(), g, &r, &gg, &b);
            flat_table(table, r, gg, b);
            paint_context_set(chip_context[g], table);
            paint_fill(screen, x, CHIP_Y, CHIP_W, CHIP_H, chip_context[g], 1);
            if (g == group) {
                frame(x - 1, CHIP_Y - 1, CHIP_W + 2, CHIP_H + 2, WHITE);
            }
        }
        else {
            paint_clear(screen, x, CHIP_Y, CHIP_W, CHIP_H);
        }
        panel_controls[chip_control[g]].flags = g < count ? 0u : 1u;
    }

    /* The colour that is chosen, and its numbers. */
    if (livery_group_colour(layout(), group, &r, &gg, &b)) {
        flat_table(table, r, gg, b);
        paint_context_set(swatch_context, table);
        paint_fill(screen, SWATCH_X, CHIP_Y, SWATCH_W, CHIP_H, swatch_context, 1);
        h = hue;
        rgb_to_hsv(r, gg, b, &h, &s, &v);
        text_colour = WHITE;
        snprintf(text, sizeof(text), "R %d", r);
        draw_text((unsigned char *)text, INFO_X, LIVERY_EDITOR_PALETTE_Y + 2, 0);
        snprintf(text, sizeof(text), "G %d", gg);
        draw_text((unsigned char *)text, INFO_X, LIVERY_EDITOR_PALETTE_Y + 18, 0);
        snprintf(text, sizeof(text), "B %d", b);
        draw_text((unsigned char *)text, INFO_X, LIVERY_EDITOR_PALETTE_Y + 34, 0);
        snprintf(text, sizeof(text), "Paint %d of %d", group + 1, count);
        draw_text((unsigned char *)text, SIDE_X, FOOT_Y + 2, 0);
        snprintf(text, sizeof(text), "%d%% of the car", livery_group_share(layout(), group) / 10);
        draw_text((unsigned char *)text, SIDE_X, FOOT_Y + 18, 0);
        marker = (v > 0.75 && s < 0.3) ? BLACK : WHITE;
        {
            int mx = LIVERY_EDITOR_SQUARE_X + (int)(s * LIVERY_EDITOR_SQUARE_N), my = LIVERY_EDITOR_SQUARE_Y + (int)((1.0 - v) * LIVERY_EDITOR_SQUARE_N);
            if (mx < LIVERY_EDITOR_SQUARE_X + 2) mx = LIVERY_EDITOR_SQUARE_X + 2;
            if (mx > LIVERY_EDITOR_SQUARE_X + LIVERY_EDITOR_SQUARE_N - 3) mx = LIVERY_EDITOR_SQUARE_X + LIVERY_EDITOR_SQUARE_N - 3;
            if (my < LIVERY_EDITOR_SQUARE_Y + 2) my = LIVERY_EDITOR_SQUARE_Y + 2;
            if (my > LIVERY_EDITOR_SQUARE_Y + LIVERY_EDITOR_SQUARE_N - 3) my = LIVERY_EDITOR_SQUARE_Y + LIVERY_EDITOR_SQUARE_N - 3;
            draw_line(mx - 2, my, mx + 3, my, marker);
            draw_line(mx, my - 2, mx, my + 3, marker);
        }
    }

    /* The 256 colours of the pictures of the game. */
    for (i = 1; i < 256; i++) {
        int x = LIVERY_EDITOR_PALETTE_X + (i % 16) * LIVERY_EDITOR_PALETTE_CELL, y = LIVERY_EDITOR_PALETTE_Y + (i / 16) * LIVERY_EDITOR_PALETTE_CELL;
        put_byte(x, y, LIVERY_EDITOR_PALETTE_CELL, LIVERY_EDITOR_PALETTE_CELL, (unsigned char)i);
        paint_fill(screen, x, y, LIVERY_EDITOR_PALETTE_CELL, LIVERY_EDITOR_PALETTE_CELL, palette_context, (unsigned char)i);
    }

    /* Any colour: the square of saturation and value for the hue that is chosen, and the hues. */
    for (i = 0; i < LIVERY_EDITOR_SQUARE_N; i++) {
        paint_drawn(screen, LIVERY_EDITOR_SQUARE_X + i, LIVERY_EDITOR_SQUARE_Y, 1, LIVERY_EDITOR_SQUARE_N, square_context[i], square_rows, 1, NULL, 1, 0);
        paint_fill(screen, LIVERY_EDITOR_HUE_X, LIVERY_EDITOR_SQUARE_Y + i, LIVERY_EDITOR_HUE_W, 1, hue_context, hue_rows[i]);
    }
    {
        int my = LIVERY_EDITOR_SQUARE_Y + hue * LIVERY_EDITOR_SQUARE_N / 360;
        draw_line(LIVERY_EDITOR_HUE_X - 3, my, LIVERY_EDITOR_HUE_X, my, WHITE);
        draw_line(LIVERY_EDITOR_HUE_X + LIVERY_EDITOR_HUE_W, my, LIVERY_EDITOR_HUE_X + LIVERY_EDITOR_HUE_W + 3, my, WHITE);
    }
}

static void draw_boxes(void)
{
    fill_area(TEAM_X, TEAM_Y, TEAM_W, TEAMS * ROW_H, BLACK);
    fill_area(PRESET_X, PRESET_Y, PRESET_W, LIVERY_EDITOR_PRESETS_PER_PAGE * PRESET_H, BLACK);
    fill_area(TOP_X - 2, TOP_Y - 2, TOP_W + 4, TOP_H + 4, BLACK);
    fill_area(SIDE_X - 2, SIDE_Y - 2, 256 + 4, 60 + 4, BLACK);
    fill_area(HELMET_X - 2, HELMET_Y - 2, 128 + 4, 128 + 4, BLACK);
    fill_area(SPRITE_X - 2, SPRITE_Y - 2, 128 + 4, 128 + 4, BLACK);
    fill_area(LIVERY_EDITOR_PALETTE_X - 2, LIVERY_EDITOR_PALETTE_Y - 2, 16 * LIVERY_EDITOR_PALETTE_CELL + 4, 16 * LIVERY_EDITOR_PALETTE_CELL + 4, BLACK);
}

void draw_livery_editor(void)
{
    int control;

    hud_clear_rect(hud_current_window_handle(), PX, PY, PW, PH);
    panel_title_height = draw_panel_title(0);
    draw_boxes();
    draw_teams();
    draw_presets();
    draw_previews();
    draw_picker();
    for (control = 0; control < panel_control_count; control++) {
        draw_panel_control(control, 4);
    }
    refresh_area(PX, PY, PW, PH);
}

/* The chosen team drives the layout that is wanted: it swaps with the team that has it. */
static void give_layout(int wanted)
{
    int other;

    for (other = 0; other < TEAMS; other++) {
        if (teams[other].livery == wanted) {
            if (other != team) {
                teams[other].livery = teams[team].livery;
                teams[team].livery = (unsigned char)wanted;
            }
            return;
        }
    }
}

/* The chosen team drives the layout that is wanted. A layout of 1996 is the livery of another team, which gives
 * its own in exchange; a design is drawn over the pictures of the team's own livery, and takes nobody's. */
static void choose_layout(int wanted)
{
    if (wanted < LIVERY_COUNT) {
        give_layout(wanted);
    }
    livery_set_layout(layout(), wanted);
    group = 0;
}

static void apply_preset(int preset)
{
    int wanted = livery_preset_layout(preset);

    if (wanted >= 0 && wanted < LIVERY_COUNT) {
        give_layout(wanted); /* a layout of 1996 is another team's livery, which it gives in exchange */
    }
    livery_apply_preset(layout(), preset); /* a design takes nobody's, and sets the layout itself */
    group = 0;
}

static void pick_palette(void)
{
    int col, row, index, r, g, b, h = hue;
    double s, v;

    if (mouse_x < LIVERY_EDITOR_PALETTE_X || mouse_y < LIVERY_EDITOR_PALETTE_Y) {
        return;
    }
    col = (mouse_x - LIVERY_EDITOR_PALETTE_X) / LIVERY_EDITOR_PALETTE_CELL;
    row = (mouse_y - LIVERY_EDITOR_PALETTE_Y) / LIVERY_EDITOR_PALETTE_CELL;
    if (col > 15) {
        col = 15;
    }
    if (row > 15) {
        row = 15;
    }
    index = row * 16 + col;
    if (index == 0 || !livery_palette_colour(index, &r, &g, &b)) {
        return; /* the pictures draw nothing with the first colour */
    }
    if (livery_set_colour(layout(), group, r, g, b)) {
        rgb_to_hsv(r, g, b, &h, &s, &v);
        hue = h;
        set_square_tables();
    }
}

static void pick_square(void)
{
    int dx = mouse_x - LIVERY_EDITOR_SQUARE_X, dy = mouse_y - LIVERY_EDITOR_SQUARE_Y, r, g, b;

    if (dx < 0) {
        dx = 0;
    }
    if (dx > LIVERY_EDITOR_SQUARE_N - 1) {
        dx = LIVERY_EDITOR_SQUARE_N - 1;
    }
    if (dy < 0) {
        dy = 0;
    }
    if (dy > LIVERY_EDITOR_SQUARE_N - 1) {
        dy = LIVERY_EDITOR_SQUARE_N - 1;
    }
    hsv_to_rgb((double)hue, (dx + 0.5) / LIVERY_EDITOR_SQUARE_N, 1.0 - (dy + 0.5) / LIVERY_EDITOR_SQUARE_N, &r, &g, &b);
    livery_set_colour(layout(), group, r, g, b);
}

static void pick_hue(void)
{
    int dy = mouse_y - LIVERY_EDITOR_SQUARE_Y;

    if (dy < 0) {
        dy = 0;
    }
    if (dy > LIVERY_EDITOR_SQUARE_N - 1) {
        dy = LIVERY_EDITOR_SQUARE_N - 1;
    }
    hue = (int)((dy + 0.5) * 360.0 / LIVERY_EDITOR_SQUARE_N);
    if (hue > 359) {
        hue = 359;
    }
    set_square_tables();
}

static void export_livery(void)
{
    OPENFILENAMEA ofn;
    char path[MAX_PATH];
    char name[32];
    FILE *file;
    int chosen, i;

    team_name(team, name, sizeof(name));
    for (i = 0; name[i] != 0; i++) {
        if (strchr("\\/:*?\"<>|", name[i]) != NULL) {
            name[i] = '_';
        }
    }
    snprintf(path, sizeof(path), "%s.liv", name);
    memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = (HWND)main_window;
    ofn.lpstrFilter = "Livery files (*.liv)\0*.liv\0All files (*.*)\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = "liv";
    ofn.lpstrTitle = "Export livery";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    stop_game_timer();
    chosen = GetSaveFileNameA(&ofn);
    restart_timers();
    if (!chosen) {
        return;
    }
    if ((file = fopen(path, "w")) == NULL) {
        show_message(main_window, "The livery could not be written.", "Livery editor", 0);
        return;
    }
    livery_write(file, layout(), name);
    fclose(file);
}

static void import_livery(void)
{
    OPENFILENAMEA ofn;
    char path[MAX_PATH];
    FILE *file;
    int chosen, wanted = -1;

    path[0] = 0;
    memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = (HWND)main_window;
    ofn.lpstrFilter = "Livery files (*.liv)\0*.liv\0All files (*.*)\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = "liv";
    ofn.lpstrTitle = "Import livery";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    stop_game_timer();
    chosen = GetOpenFileNameA(&ofn);
    restart_timers();
    if (!chosen) {
        return;
    }
    if ((file = fopen(path, "r")) == NULL) {
        show_message(main_window, "The livery could not be read.", "Livery editor", 0);
        return;
    }
    chosen = livery_read(file, 1, &wanted);
    fclose(file);
    if (!chosen || wanted < 0 || wanted >= LIVERY_COUNT) {
        show_message(main_window, "This file holds no livery.", "Livery editor", 0);
        return;
    }
    give_layout(wanted); /* the livery of the file, with the design it carries */
    group = 0;
}

static void finish(int keep)
{
    int i;

    close_contexts();
    if (!keep) {
        livery_set_all(kept_colours);
        for (i = 0; i < TEAMS; i++) {
            teams[i].livery = kept_liveries[i];
        }
    }
    close_panel(4);
    if (page_context == 1) {
        return_to_teams_panel();
    }
    else if (page_context == 2) {
        restart_teams_panel();
    }
}

static void livery_editor_action(void)
{
    int value;

    if (panel_control < 0 || panel_control >= panel_control_count) {
        return;
    }
    value = panel_controls[panel_control].value;
    switch (value) {
    case LIVERY_EDITOR_OK:
        finish(1);
        return;
    case LIVERY_EDITOR_CANCEL:
        finish(0);
        return;
    case LIVERY_EDITOR_RESET:
        livery_reset(layout());
        break;
    case LIVERY_EDITOR_EXPORT:
        export_livery();
        break;
    case LIVERY_EDITOR_IMPORT:
        import_livery();
        break;
    case LIVERY_EDITOR_LAYOUT_PREV:
        choose_layout((chosen_layout() + LIVERY_LAYOUTS - 1) % LIVERY_LAYOUTS);
        break;
    case LIVERY_EDITOR_LAYOUT_NEXT:
        choose_layout((chosen_layout() + 1) % LIVERY_LAYOUTS);
        break;
    case LIVERY_EDITOR_PAGE_PREV:
        preset_page = (preset_page + PRESET_PAGES - 1) % PRESET_PAGES;
        break;
    case LIVERY_EDITOR_PAGE_NEXT:
        preset_page = (preset_page + 1) % PRESET_PAGES;
        break;
    case LIVERY_EDITOR_PALETTE:
        pick_palette();
        break;
    case LIVERY_EDITOR_SQUARE:
        if (panel_event == 5 || (panel_flags & 2) != 0) {
            pick_square();
        }
        break;
    case LIVERY_EDITOR_HUE:
        if (panel_event == 5 || (panel_flags & 2) != 0) {
            pick_hue();
        }
        break;
    default:
        if (value >= LIVERY_EDITOR_TEAM && value < LIVERY_EDITOR_TEAM + TEAMS) {
            team = value - LIVERY_EDITOR_TEAM;
            group = 0;
        }
        else if (value >= LIVERY_EDITOR_GROUP && value < LIVERY_EDITOR_GROUP + LIVERY_GROUPS) {
            group = value - LIVERY_EDITOR_GROUP;
        }
        else if (value >= LIVERY_EDITOR_PRESET && value < LIVERY_EDITOR_PRESET + LIVERY_EDITOR_PRESETS_PER_PAGE) {
            if (preset_page * LIVERY_EDITOR_PRESETS_PER_PAGE + value - LIVERY_EDITOR_PRESET < LIVERY_PRESETS) {
                apply_preset(preset_page * LIVERY_EDITOR_PRESETS_PER_PAGE + value - LIVERY_EDITOR_PRESET);
            }
        }
        break;
    }
    draw_livery_editor();
}

int livery_editor_team(void)
{
    return team;
}

int livery_editor_group(void)
{
    return group;
}

int livery_editor_preset_page(void)
{
    return preset_page;
}

int livery_editor_hue(void)
{
    return hue;
}

int livery_editor_open(void)
{
    int i;

    if (!livery_open()) {
        return 0;
    }
    if (!open_contexts()) {
        close_contexts();
        return 0;
    }
    team = 0;
    group = 0;
    preset_page = 0;
    hue = 0;
    set_square_tables();
    livery_get_all(kept_colours);
    for (i = 0; i < TEAMS; i++) {
        kept_liveries[i] = teams[i].livery;
    }

    load_backdrop("custom.pcx", 0x14);
    save_screen(); /* what the panel shades for its background */
    control_pictures = page_button_pictures;
    load_file("abort.edy", control_pictures, 0x3de0);
    open_panel("Livery Editor", 0x260, 0x1a0, 1, draw_livery_editor, livery_editor_action);
    panel_flags |= 0x20;
    add_panel_control(LIVERY_EDITOR_OK, "", OK_X - PX, FOOT_Y - PY, 2, 0x400d, 1, 1, 0);
    add_panel_control(LIVERY_EDITOR_CANCEL, "", CANCEL_X - PX, FOOT_Y - PY, 2, 0x401b, 1, 3, 0);
    add_panel_control(LIVERY_EDITOR_RESET, "Reset", SIDE_X - PX, BUTTON_Y - PY, 2, 'r', 1, 0, 0);
    add_panel_control(LIVERY_EDITOR_EXPORT, "Export", SIDE_X + 70 - PX, BUTTON_Y - PY, 2, 'e', 1, 0, 0);
    add_panel_control(LIVERY_EDITOR_IMPORT, "Import", SIDE_X + 140 - PX, BUTTON_Y - PY, 2, 'i', 1, 0, 0);
    add_panel_control(LIVERY_EDITOR_LAYOUT_PREV, "", LAYOUT_PREV_X - PX, LAYOUT_Y - PY, 0, 0, 0, 0, 0x10);
    add_panel_control(LIVERY_EDITOR_LAYOUT_NEXT, "", LAYOUT_NEXT_X - PX, LAYOUT_Y - PY, 0, 0, 0, 0, 8);
    add_panel_control(LIVERY_EDITOR_PAGE_PREV, "", PAGE_PREV_X - PX, PAGE_Y - PY, 0, 0, 0, 0, 0x10);
    add_panel_control(LIVERY_EDITOR_PAGE_NEXT, "", PAGE_NEXT_X - PX, PAGE_Y - PY, 0, 0, 0, 0, 8);
    for (i = 0; i < TEAMS; i++) {
        add_panel_area(LIVERY_EDITOR_TEAM + i, TEAM_X, TEAM_Y + i * ROW_H, TEAM_X + TEAM_W, TEAM_Y + (i + 1) * ROW_H);
    }
    for (i = 0; i < LIVERY_GROUPS; i++) {
        chip_control[i] = panel_control_count;
        add_panel_area(LIVERY_EDITOR_GROUP + i, CHIP_X + i * CHIP_STEP, CHIP_Y, CHIP_X + i * CHIP_STEP + CHIP_W, CHIP_Y + CHIP_H);
    }
    for (i = 0; i < LIVERY_EDITOR_PRESETS_PER_PAGE; i++) {
        add_panel_area(LIVERY_EDITOR_PRESET + i, PRESET_X, PRESET_Y + i * PRESET_H, PRESET_X + PRESET_W,
                       PRESET_Y + (i + 1) * PRESET_H);
    }
    add_panel_area(LIVERY_EDITOR_PALETTE, LIVERY_EDITOR_PALETTE_X, LIVERY_EDITOR_PALETTE_Y, LIVERY_EDITOR_PALETTE_X + 16 * LIVERY_EDITOR_PALETTE_CELL, LIVERY_EDITOR_PALETTE_Y + 16 * LIVERY_EDITOR_PALETTE_CELL);
    add_panel_press_hotspot(LIVERY_EDITOR_SQUARE, LIVERY_EDITOR_SQUARE_X - PX, LIVERY_EDITOR_SQUARE_Y - PY, LIVERY_EDITOR_SQUARE_N, LIVERY_EDITOR_SQUARE_N);
    add_panel_press_hotspot(LIVERY_EDITOR_HUE, LIVERY_EDITOR_HUE_X - PX, LIVERY_EDITOR_SQUARE_Y - PY, LIVERY_EDITOR_HUE_W, LIVERY_EDITOR_SQUARE_N);
    show_panel(0);
    return 1;
}