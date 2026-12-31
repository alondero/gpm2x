/* The livery editor in the modern interface: another view of the panel that "Select Car Colours" opens
 * (src/port/livery_editor.c).
 *
 * The panel goes on doing everything: which team is painted, which layout it drives, what its groups of paint are and
 * what a click on a colour changes. This screen reads its records and presses its controls. The colours of the picker
 * are pressed at the places of the screen of 1996 where the panel looks for the mouse. The cars are drawn here in true
 * colour (livery_view_pixels), every pixel of 1996 a whole number of pixels of the window.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "../desk.h"
#include "../game.h"
#include "../stage.h"

#include "../../port/livery.h"
#include "../../port/livery_editor.h"

#define PRESET_PAGES ((LIVERY_PRESETS + LIVERY_EDITOR_PRESETS_PER_PAGE - 1) / LIVERY_EDITOR_PRESETS_PER_PAGE)
#define PLACES 19 /* of a livery: from above, from the side, the helmet, and its 16 headings on the track */

/* Colours ---------------------------------------------------------------------------------------------------------- */

static colour rgb(int red, int green, int blue)
{
    return 0xFF000000u | (colour)red << 16 | (colour)green << 8 | (colour)blue;
}

/* A colour from its hue (0 to 360), its saturation and its value (0 to 1). */
static colour hsv(float hue, float saturation, float value)
{
    float sector = hue / 60.0f, part = sector - (int)sector;
    float low = value * (1 - saturation), middle = value * (1 - saturation * part);
    float high = value * (1 - saturation * (1 - part));
    float red, green, blue;

    switch ((int)sector % 6) {
    case 0:
        red = value; green = high; blue = low;
        break;
    case 1:
        red = middle; green = value; blue = low;
        break;
    case 2:
        red = low; green = value; blue = high;
        break;
    case 3:
        red = low; green = middle; blue = value;
        break;
    case 4:
        red = high; green = low; blue = value;
        break;
    default:
        red = value; green = low; blue = middle;
        break;
    }
    return rgb((int)(red * 255 + 0.5f), (int)(green * 255 + 0.5f), (int)(blue * 255 + 0.5f));
}

/* Where a colour lies in the square of the picker: its saturation and its value. */
static void place_in_square(int red, int green, int blue, float *saturation, float *value)
{
    float r = red / 255.0f, g = green / 255.0f, b = blue / 255.0f;
    float most = r > g ? (r > b ? r : b) : (g > b ? g : b);
    float least = r < g ? (r < b ? r : b) : (g < b ? g : b);

    *value = most;
    *saturation = most > 0 ? (most - least) / most : 0;
}

/* Pictures -------------------------------------------------------------------------------------------------------- */

static struct {
    struct image image;
    unsigned int stamp;
} pictures[LIVERY_COUNT][PLACES];
static int picture_serial = 1000000; /* past the numbers of art.c */
static unsigned int seen_visit;
static int tab; /* 0: the liveries of the seasons since 1996, 1: the layouts */

static void forget(void)
{
    int livery, place;

    for (livery = 0; livery < LIVERY_COUNT; livery++) {
        for (place = 0; place < PLACES; place++) {
            free(pictures[livery][place].image.pixels);
            memset(&pictures[livery][place], 0, sizeof(pictures[livery][place]));
        }
    }
    tab = 0;
}

static unsigned int mixed(unsigned int hash, unsigned int value)
{
    hash = (hash ^ value) * 16777619u;
    return hash ^ hash >> 15;
}

/* What a picture of a livery depends on: which livery it is, the layout it drives and the colours of its groups. */
static unsigned int stamp_of(int livery)
{
    unsigned int stamp = mixed(mixed(2166136261u, (unsigned int)livery), (unsigned int)livery_layout(livery));
    int group, red, green, blue;

    for (group = 0; group < LIVERY_GROUPS; group++) {
        if (livery_group_colour(livery, group, &red, &green, &blue)) {
            stamp = mixed(mixed(mixed(stamp, (unsigned int)red), (unsigned int)green), (unsigned int)blue);
        } else {
            stamp = mixed(stamp, 0xFFFFFFFFu);
        }
    }
    return stamp;
}

static int view_of(int place, int *heading)
{
    *heading = place < 3 ? 0 : place - 3;
    return place == 0 ? LIVERY_VIEW_TOP : place == 1 ? LIVERY_VIEW_SIDE : place == 2 ? LIVERY_VIEW_FRONT : LIVERY_VIEW_SPRITE_A;
}

/* The picture of a place of a livery, every pixel of 1996 step times as large. */
static const struct image *picture(int livery, int place, int step)
{
    struct image *image = &pictures[livery][place].image;
    unsigned int stamp = mixed(stamp_of(livery), (unsigned int)step);
    unsigned int *small, *large;
    int heading, view = view_of(place, &heading), width = 0, height = 0, x, y, dx, dy;

    if (image->pixels != NULL && pictures[livery][place].stamp == stamp) {
        return image;
    }
    if (!livery_view_pixels(view, livery, heading, NULL, &width, &height)) {
        return NULL;
    }
    small = malloc((size_t)width * height * sizeof(*small));
    large = malloc((size_t)width * step * height * step * sizeof(*large));
    if (small == NULL || large == NULL || !livery_view_pixels(view, livery, heading, small, &width, &height)) {
        free(small);
        free(large);
        return NULL;
    }
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            for (dy = 0; dy < step; dy++) {
                for (dx = 0; dx < step; dx++) {
                    large[(y * step + dy) * width * step + x * step + dx] = small[y * width + x];
                }
            }
        }
    }
    free(small);
    free(image->pixels);
    image->pixels = large;
    image->width = width * step;
    image->height = height * step;
    image->serial = ++picture_serial;
    pictures[livery][place].stamp = stamp;
    return image;
}

/* A picture in a room, as large as it goes: a whole number of pixels of the window for every pixel of 1996, or, when
 * the room is smaller than the picture itself, the whole picture made smooth. */
static void draw_picture(int livery, int place, struct area room)
{
    float scale = canvas_scale(), fits;
    int heading, view = view_of(place, &heading), width = 0, height = 0, step, left, top;
    const struct image *image;

    if (!canvas_is_drawing() || !livery_view_pixels(view, livery, heading, NULL, &width, &height)) {
        return;
    }
    fits = room.w * scale / width < room.h * scale / height ? room.w * scale / width : room.h * scale / height;
    step = (int)fits;
    if (step < 1) {
        draw_image_whole(picture(livery, place, 1), room, 1);
        return;
    }
    if (step > 8) {
        step = 8;
    }
    image = picture(livery, place, step);
    if (image == NULL) {
        return;
    }
    /* A quarter of a pixel in, so that the picture lies on whole pixels of the window. */
    left = (int)floorf((room.x + room.w / 2) * scale - image->width / 2.0f + 0.5f);
    top = (int)floorf((room.y + room.h / 2) * scale - image->height / 2.0f + 0.5f);
    draw_image_whole(image,
                     area_of((left + 0.25f) / scale, (top + 0.25f) / scale, (image->width - 0.5f) / scale,
                             (image->height - 0.5f) / scale),
                     1);
}

/* A picture on a tile of its own. */
static void draw_view(int livery, int place, struct area room)
{
    if (canvas_is_drawing()) {
        fill_round(room, 8, theme.back);
        draw_picture(livery, place, room);
    }
}

static struct area cell_of(struct area area, int column, int row, int columns, int rows)
{
    float x0 = area.x + area.w * column / columns, x1 = area.x + area.w * (column + 1) / columns;
    float y0 = area.y + area.h * row / rows, y1 = area.y + area.h * (row + 1) / rows;

    return area_of(x0, y0, x1 - x0, y1 - y0);
}

/* What the panel's buttons do -------------------------------------------------------------------------------------- */

/* The panel shows five liveries to a page: its page is turned to the one that holds the livery, then its row is
 * pressed. */
static void apply_preset(int preset)
{
    int page = preset / LIVERY_EDITOR_PRESETS_PER_PAGE, now = livery_editor_preset_page();
    int forward = (page - now + PRESET_PAGES) % PRESET_PAGES, back = (now - page + PRESET_PAGES) % PRESET_PAGES;
    int turn = forward <= back ? LIVERY_EDITOR_PAGE_NEXT : LIVERY_EDITOR_PAGE_PREV, i;

    for (i = 0; i < (forward <= back ? forward : back); i++) {
        stage_queue_press(stage_control(turn));
    }
    stage_queue_press(stage_control(LIVERY_EDITOR_PRESET + preset % LIVERY_EDITOR_PRESETS_PER_PAGE));
}

/* The panel has a button for the layout after this one and one for the layout before it. */
static void choose_layout(int layout)
{
    int now = livery_layout(teams[livery_editor_team()].livery);
    int forward = (layout - now + LIVERY_LAYOUTS) % LIVERY_LAYOUTS, back = (now - layout + LIVERY_LAYOUTS) % LIVERY_LAYOUTS;
    int step = forward <= back ? LIVERY_EDITOR_LAYOUT_NEXT : LIVERY_EDITOR_LAYOUT_PREV, i;

    for (i = 0; i < (forward <= back ? forward : back); i++) {
        stage_queue_press(stage_control(step));
    }
}

/* The cards ------------------------------------------------------------------------------------------------------- */

static void teams_card(struct area area)
{
    struct area inside = ui_card(area, "Teams"), list;
    int chosen = livery_editor_team(), i;

    list = ui_scroll(inside, PLAYED_TEAMS * 30.0f);
    for (i = 0; i < PLAYED_TEAMS; i++) {
        struct area line = area_of(list.x, list.y + i * 30, list.w, 28);
        struct area mark = area_of(line.x + line.w - 26, line.y, 20, line.h);

        if (!ui_in_sight(line)) {
            continue;
        }
        if (ui_row(line, i, i == chosen, 1)) {
            stage_press_value(LIVERY_EDITOR_TEAM + i);
        }
        draw_picture(teams[i].livery, 3, area_of(line.x + 8, line.y + 2, 24, 24));
        text_in(area_of(line.x + 40, line.y, line.w - 66, line.h), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT,
                team_text(i));
        if (livery_is_custom(teams[i].livery)) {
            ui_press(mark);
            ui_tip("This team has colours of its own");
            draw_icon_in(ICON_PALETTE, mark, 15, theme.soft);
        }
    }
    ui_scroll_end();
}

static void side_view(struct area area, int livery)
{
    ui_label(cut_top(&area, 18), "From the side");
    draw_view(livery, 1, area);
}

static void helmet_view(struct area area, int livery)
{
    ui_label(cut_top(&area, 18), "Helmet");
    draw_view(livery, 2, area);
}

static void track_view(struct area area, int livery)
{
    int heading;

    ui_label(cut_top(&area, 18), "On the track");
    if (canvas_is_drawing()) {
        fill_round(area, 8, theme.back);
        for (heading = 0; heading < 16; heading++) {
            draw_picture(livery, 3 + heading, cell_of(area, heading % 4, heading / 4, 4, 4));
        }
    }
}

/* The three small pictures, in the room beside the car from above: one over the other while there is height for the
 * list under them, in one row when the window is low and wide, and small when it is low and narrow. */
static void small_views(struct area *area, int livery)
{
    struct area pair;
    int is_tall = area->h >= 440, is_wide = area->w >= 340;

    if (is_tall || !is_wide) {
        side_view(cut_top(area, is_tall ? 82 : 48), livery);
        cut_top(area, 12);
        pair = cut_top(area, is_tall ? 146 : 82);
        helmet_view(cut_left(&pair, (pair.w - 16) / 2), livery);
        track_view(pair, livery);
    } else {
        struct area row = cut_top(area, 82);
        float gaps = row.w - 32;

        side_view(cut_left(&row, gaps * 0.42f), livery);
        cut_left(&row, 16);
        helmet_view(cut_left(&row, gaps * 0.2f), livery);
        cut_left(&row, 16);
        track_view(row, livery);
    }
}

static void car_card(struct area area)
{
    static const char *const tabs[] = {"Liveries", "Layouts"};
    struct area corner, inside = ui_card_with(area, team_text(livery_editor_team()), &corner), list;
    int team = livery_editor_team(), livery = teams[team].livery, layout = livery_layout(livery), clicked, i, count;
    const char *note = livery_is_custom(livery) ? "Colours of its own" : "As in 1996";

    if (text_wide(FONT_NARROW_BOLD, 19, team_text(team)) + 16 + text_wide(FONT_BODY, 13, note) <= corner.w) {
        text_in(corner, FONT_BODY, 13, theme.soft, ALIGN_RIGHT, note);
    }
    draw_view(livery, 0, cut_left(&inside, inside.h >= 440 && inside.w >= 520 ? 224 : 160));
    cut_left(&inside, 16);
    small_views(&inside, livery);
    cut_top(&inside, 14);
    clicked = ui_tabs(cut_top(&inside, 34), tabs, 2, tab);
    cut_top(&inside, 8);
    if (clicked >= 0 && clicked != tab) {
        tab = clicked;
        ui_scroll_top(inside); /* the list of the other tab begins at its top */
    }
    count = tab == 0 ? LIVERY_PRESETS : LIVERY_LAYOUTS;
    list = ui_scroll(inside, count * 32.0f);
    for (i = 0; i < count; i++) {
        struct area line = area_of(list.x, list.y + i * 32, list.w, 30);

        if (!ui_in_sight(line)) {
            continue;
        }
        if (tab == 0) {
            if (ui_row(line, i, 0, 1)) {
                apply_preset(i);
            }
            text_in(inset(line, 12, 0), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT,
                    form("%d %s", livery_preset_year(i), livery_preset_name(i)));
        } else {
            if (ui_row(line, i, i == layout, 1)) {
                choose_layout(i);
            }
            text_in(inset(line, 12, 0), FONT_BODY_MEDIUM, 14.5f, theme.text, ALIGN_LEFT,
                    i < LIVERY_COUNT ? form("1996 layout %d of %d", i + 1, LIVERY_COUNT) : livery_layout_name(i));
        }
    }
    ui_scroll_end();
}

static void paint_card(struct area area)
{
    static const char *const names[] = {"Red", "Green", "Blue"};
    static const char *const labels[] = {"Reset", "Export", "Import"};
    static const enum ui_icon icons[] = {ICON_REFRESH_CW, ICON_SAVE, ICON_FOLDER_OPEN};
    static const int values[] = {LIVERY_EDITOR_RESET, LIVERY_EDITOR_EXPORT, LIVERY_EDITOR_IMPORT};
    struct area inside = ui_card(area, "Paint"), buttons, chips, line, picker, palette, square, hue, numbers;
    int livery = teams[livery_editor_team()].livery, group = livery_editor_group(), count = livery_group_count(livery);
    int red = 0, green = 0, blue = 0, i;
    float side, chip, x, y;

    cut_bottom(&inside, 56);
    buttons = cut_bottom(&inside, 40);
    for (i = 0; i < 3; i++) {
        int can = stage_can_value(values[i]);

        if (can && (ui_button_if(can, column(buttons, i, 3, 10), BUTTON_PLAIN, icons[i], labels[i]) || ui_key("REI"[i]))) {
            stage_press_value(values[i]);
        }
    }
    if (count == 0) {
        ui_empty(inside, ICON_PALETTE, "No paint to change", "The pictures of this livery could not be read.");
        return;
    }

    /* The groups of paint of the layout, each in the colour it has. */
    chips = cut_top(&inside, 28);
    cut_top(&inside, 10);
    chip = (inside.w - 42) / 8 < 36 ? (inside.w - 42) / 8 : 36;
    for (i = 0; i < count; i++) {
        struct area place = area_of(chips.x + i * (chip + 6), chips.y, chip, chips.h);

        if (ui_press(place)) {
            stage_press_value(LIVERY_EDITOR_GROUP + i);
        }
        ui_tip(form("Paint %d of %d", i + 1, count));
        if (canvas_is_drawing()) {
            livery_group_colour(livery, i, &red, &green, &blue);
            fill_round(place, 6, rgb(red, green, blue));
            frame_round(place, 6, 1, theme.line);
            if (i == group) {
                frame_round(inset(place, -3, -3), 9, 2, theme.text);
            }
        }
    }
    line = cut_top(&inside, 20);
    cut_top(&inside, 14);
    text_in(line, FONT_BODY, 14, theme.soft, ALIGN_LEFT,
            form("Paint %d of %d covers %d%% of the car", group + 1, count, livery_group_share(livery, group) / 10));

    /* The picker and the numbers of the colour, in the middle of what is left. */
    side = (float)((int)((inside.w - 38) / 32) * 16);
    if (side > inside.h - 72) {
        side = (float)((int)((inside.h - 72) / 16) * 16);
    }
    if (side < 32) {
        side = 32;
    }
    if (inside.h > side + 72) {
        cut_top(&inside, (inside.h - side - 72) / 2);
    }
    picker = cut_top(&inside, side);
    cut_top(&inside, 16);
    numbers = cut_top(&inside, 56);
    palette = cut_left(&picker, side);
    cut_left(&picker, 12);
    square = cut_left(&picker, side);
    cut_left(&picker, 10);
    hue = picker;
    if (canvas_is_drawing()) {
        fill_round(inset(palette, -4, -4), 8, theme.back);
        for (i = 1; i < 256; i++) {
            if (livery_palette_colour(i, &red, &green, &blue)) {
                fill(cell_of(palette, i % 16, i / 16, 16, 16), rgb(red, green, blue));
            }
        }
        fill(square, hsv((float)livery_editor_hue(), 1, 1));
        fill_gradient_across(square, 0xFFFFFFFF, 0x00FFFFFF);
        fill_gradient(square, 0x00000000, 0xFF000000);
        for (i = 0; i < 6; i++) {
            fill_gradient(cell_of(hue, 0, i, 1, 6), hsv(i * 60.0f, 1, 1), hsv(i * 60.0f + 60.0f, 1, 1));
        }
        frame_round(inset(square, -2, -2), 4, 1, theme.line);
        frame_round(inset(hue, -2, -2), 4, 1, theme.line);
    }
    if (ui_drag(palette, &x, &y)) {
        int column = (int)(x * 16), row = (int)(y * 16);

        if (column > 15) {
            column = 15;
        }
        if (row > 15) {
            row = 15;
        }
        stage_press_point(stage_control(LIVERY_EDITOR_PALETTE),
                          LIVERY_EDITOR_PALETTE_X + column * LIVERY_EDITOR_PALETTE_CELL + LIVERY_EDITOR_PALETTE_CELL / 2,
                          LIVERY_EDITOR_PALETTE_Y + row * LIVERY_EDITOR_PALETTE_CELL + LIVERY_EDITOR_PALETTE_CELL / 2);
    }
    if (ui_drag(square, &x, &y)) {
        stage_press_point(stage_control(LIVERY_EDITOR_SQUARE), LIVERY_EDITOR_SQUARE_X + (int)(x * LIVERY_EDITOR_SQUARE_N),
                          LIVERY_EDITOR_SQUARE_Y + (int)(y * LIVERY_EDITOR_SQUARE_N));
    }
    if (ui_drag(hue, NULL, &y)) {
        stage_press_point(stage_control(LIVERY_EDITOR_HUE), LIVERY_EDITOR_HUE_X + LIVERY_EDITOR_HUE_W / 2,
                          LIVERY_EDITOR_SQUARE_Y + (int)(y * LIVERY_EDITOR_SQUARE_N));
    }

    /* The colour that is chosen: where it lies in the square, where the hue is, and its numbers. */
    if (livery_group_colour(livery, group, &red, &green, &blue)) {
        if (canvas_is_drawing()) {
            float saturation, value, at = hue.y + hue.h * livery_editor_hue() / 360.0f;

            place_in_square(red, green, blue, &saturation, &value);
            draw_ring(square.x + saturation * square.w, square.y + (1 - value) * square.h, 7, 2, 0, 1, 0xFF000000);
            draw_ring(square.x + saturation * square.w, square.y + (1 - value) * square.h, 5.5f, 2, 0, 1, 0xFFFFFFFF);
            fill(area_of(hue.x - 3, at - 2, hue.w + 6, 4), 0xFF000000);
            fill(area_of(hue.x - 2, at - 1, hue.w + 4, 2), 0xFFFFFFFF);
            fill_round(area_of(numbers.x, numbers.y + 3, 50, 50), 8, rgb(red, green, blue));
            frame_round(area_of(numbers.x, numbers.y + 3, 50, 50), 8, 1, theme.line);
        }
        cut_left(&numbers, 66);
        ui_stat(column(numbers, 0, 3, 8), names[0], form("%d", red), NULL, 0);
        ui_stat(column(numbers, 1, 3, 8), names[1], form("%d", green), NULL, 0);
        ui_stat(column(numbers, 2, 3, 8), names[2], form("%d", blue), NULL, 0);
    }
}

static void editor(struct area area)
{
    struct area inside, columns[3];
    float widths[3];

    (void)area;
    if (stage_visit() != seen_visit) {
        forget();
        seen_visit = stage_visit();
    }
    inside = ui_modal(ui.width - 32 < 1312 ? ui.width - 32 : 1312, ui.height - 24 < 741 ? ui.height - 24 : 741,
                      "Livery editor");
    desk_foot(&inside, stage_control(LIVERY_EDITOR_CANCEL), "Cancel", stage_control(LIVERY_EDITOR_OK), ICON_CHECK, "Done");
    widths[0] = inside.w >= 1200 ? 248 : 216;
    widths[1] = inside.w >= 1200 ? 400 : 360;
    widths[2] = 0;
    ui_columns(inside, widths, 3, 16, columns);
    teams_card(columns[0]);
    car_card(columns[2]);
    paint_card(columns[1]);
}

const struct screen livery_screens[] = {{draw_livery_editor, SCREEN_PANEL, editor, "Livery editor", 0}, {0}};
