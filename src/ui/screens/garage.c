/* See garage.h. */
#include <math.h>
#include <string.h>

#include "art.h"
#include "garage.h"

extern char *component_names[];
extern unsigned char fuel_tank_percentages[];
extern int active_control, page_event, page_handler;
unsigned char *part_name(int team, int seat, unsigned int component, int number, unsigned int *part);
int part_rating(int team, int component, int place);
int newest_part(int team, int component);
int part_can_be_changed(int team, int seat, int component);
int percentage_of_race(int percent);

int looked_at_team(void)
{
    return page_choice_1 >= 0 && page_choice_1 < PLAYED_TEAMS ? page_choice_1 : player_team;
}

int looked_at_seat(void)
{
    return page_choice_2 >= 0 && page_choice_2 < 3 ? page_choice_2 : 0;
}

int has_car(int team, int seat)
{
    return chassis[team][seat].season_built >= 0 && chassis[team][seat].season_built < 0xfe;
}

const char *component_text(int component)
{
    return component >= 0 && component < 28 && component_names[component] != NULL ? trimmed(component_names[component]) : "";
}

const char *part_text(int component, int part)
{
    unsigned int fitted;
    const char *name;

    if (component < 0 || component >= COMPONENTS || part < 0 || part >= NO_PART || part_count[component] == 0) {
        return "";
    }
    name = (const char *)part_name(0, 0, component, component == 8 || component == 9 ? 0 : part, &fitted);
    return name == NULL || name[0] == '-' ? "" : trimmed(name);
}

int fitted_number(int team, int seat, int component)
{
    unsigned int part = 0;

    part_name(team, seat, component, 0, &part);
    return (int)part;
}

int shelf_place(int team, int component, int part)
{
    int place;

    for (place = 0; place < NO_PART; place++) {
        if (teams[team].part_owned[component][place] == part && part != NO_PART) {
            return place;
        }
    }
    return -1;
}

int part_level(int team, int component, int place)
{
    return part_count[component] == 0 || place < 0 || place >= NO_PART ? 0 : part_rating(team, component, place);
}

int fitted_level(int team, int seat, int component)
{
    return part_level(team, component, shelf_place(team, component, fitted_number(team, seat, component)));
}

int better_place(int team, int seat, int component)
{
    int fitted = shelf_place(team, component, fitted_number(team, seat, component)), best = newest_part(team, component);

    if (best > rules.newest_legal_part[component]) {
        best = rules.newest_legal_part[component];
    }
    return component != 10 && is_changeable(team, seat, component) && fitted >= 0 && best > fitted && best < NO_PART ? best : -1;
}

int is_component_banned(int team, int seat, int component)
{
    int part = fitted_number(team, seat, component);

    if (part == part_count[component] - 1) {
        part = newest_part(team, component);
    }
    return part > rules.newest_legal_part[component];
}

int is_changeable(int team, int seat, int component)
{
    return part_count[component] != 0 && part_can_be_changed(team, seat, component) != 0;
}

int average_condition(int team, int seat)
{
    int component, count = 0, sum = 0;

    for (component = 0; component < COMPONENTS; component++) {
        if (is_changeable(team, seat, component)) {
            sum += chassis[team][seat].condition[component];
            count++;
        }
    }
    return count == 0 ? 0 : sum / count;
}

int races_covered(int part)
{
    return part >= 0 && part < NO_PART && race_index >= 0 && race_index < 17 ? percentage_of_race(fuel_tank_percentages[part]) : 0;
}

colour condition_colour(int percent)
{
    return percent >= 50 ? theme.good : percent >= 20 ? theme.warn : theme.bad;
}

const char *condition_word(int percent)
{
    return percent >= 100 ? "New" : percent >= 80 ? "Good" : percent >= 50 ? "Used" : percent >= 20 ? "Worn" : percent > 0
           ? "Worn out" : "Broken";
}

const char *seat_text(int seat)
{
    return seat == 0 ? "Car 1" : seat == 1 ? "Car 2" : "Test car";
}

/* The car from above, nose to the left. One unit is about 4 mm; the middle of the car is y 0. -------------------------- */

struct piece {
    signed char component;  /* -1: only a shape */
    char is_double;         /* once more on the other side */
    char is_smooth;
    unsigned char count;
    short points[28];
};

#define PLAN_WIDTH 1000.0f
#define PLAN_HEIGHT 470.0f

static const struct piece wheels[] = {
    {-1, 1, 0, 4, {136, 150, 288, 150, 288, 226, 136, 226}},
    {-1, 1, 0, 4, {760, 132, 918, 132, 918, 228, 760, 228}},
};
static const struct piece floor_piece = {15, 1, 0, 6, {318, 60, 372, 166, 742, 172, 800, 118, 900, 104, 900, 40}};
static const struct piece hull = {-1, 0, 1, 14, {176, -30, 300, -44, 420, -58, 560, -62, 700, -56, 820, -34, 912, -14,
                                                 912, 14, 820, 34, 700, 56, 560, 62, 420, 58, 300, 44, 176, 30}};
static const struct piece body[] = {
    {13, 0, 0, 10, {40, -214, 118, -214, 118, -60, 92, -34, 92, 34, 118, 60, 118, 214, 40, 214, 26, 60, 26, -60}},
    {18, 0, 1, 10, {6, -8, 40, -18, 120, -24, 240, -38, 268, -40, 268, 40, 240, 38, 120, 24, 40, 18, 6, 8}},
    {17, 1, 0, 4, {312, 74, 398, 96, 398, 112, 312, 92}},
    {11, 1, 1, 7, {424, 72, 436, 150, 520, 160, 640, 154, 748, 108, 790, 58, 640, 66}},
    {12, 0, 1, 8, {548, -18, 566, -28, 640, -26, 742, -12, 742, 12, 640, 26, 566, 28, 548, 18}},
    {14, 0, 0, 4, {926, -142, 994, -142, 994, 142, 926, 142}},
};
static const struct piece inside[] = {
    {7, 0, 0, 12, {206, -112, 222, -112, 222, -8, 420, -8, 420, -26, 436, -26, 436, 26, 420, 26, 420, 8, 222, 8, 222, 112, 206, 112}},
    {3, 1, 0, 4, {168, 34, 184, 34, 196, 128, 178, 128}},
    {3, 1, 0, 4, {246, 42, 262, 42, 252, 128, 234, 128}},
    {3, 1, 0, 4, {778, 44, 796, 40, 814, 110, 796, 110}},
    {3, 1, 0, 4, {884, 26, 900, 22, 888, 110, 870, 110}},
    {4, 1, 0, 4, {178, 130, 248, 130, 248, 146, 178, 146}},
    {4, 1, 0, 4, {802, 112, 878, 112, 878, 128, 802, 128}},
    {0, 0, 0, 4, {300, -34, 372, -38, 372, -14, 300, -14}},
    {6, 0, 0, 4, {300, 14, 372, 14, 372, 38, 300, 34}},
    {10, 0, 1, 8, {546, -48, 612, -50, 622, -44, 622, 44, 612, 50, 546, 48, 540, 40, 540, -40}},
    {1, 1, 0, 4, {470, 78, 520, 78, 610, 142, 560, 142}},
    {5, 0, 0, 4, {756, -36, 792, -32, 792, 32, 756, 36}},
    {2, 0, 0, 4, {800, -28, 906, -12, 906, 12, 800, 28}},
};
static const struct piece engine_block = {-1, 0, 0, 4, {634, -46, 746, -44, 746, 44, 634, 46}};

static struct {
    float x, y, scale;
} view;
static int pointed_at = -1, pointed_now = -1;

static void frame_plan(struct area area)
{
    float a = area.w / PLAN_WIDTH, b = area.h / PLAN_HEIGHT;

    view.scale = a < b ? a : b;
    view.x = area.x + (area.w - PLAN_WIDTH * view.scale) / 2;
    view.y = area.y + area.h / 2;
}

static int trace(const struct piece *piece, int side, float *out)
{
    float now[256], next[256];
    int count = piece->count, i, round;

    for (i = 0; i < count; i++) {
        now[2 * i] = view.x + piece->points[2 * i] * view.scale;
        now[2 * i + 1] = view.y + side * piece->points[2 * i + 1] * view.scale;
    }
    for (round = 0; round < (piece->is_smooth ? 3 : 0); round++) { /* cuts the corners */
        for (i = 0; i < count; i++) {
            const float *a = &now[2 * i], *b = &now[2 * ((i + 1) % count)];

            next[4 * i] = a[0] * 0.75f + b[0] * 0.25f;
            next[4 * i + 1] = a[1] * 0.75f + b[1] * 0.25f;
            next[4 * i + 2] = a[0] * 0.25f + b[0] * 0.75f;
            next[4 * i + 3] = a[1] * 0.25f + b[1] * 0.75f;
        }
        count *= 2;
        memcpy(now, next, count * 2 * sizeof(float));
    }
    memcpy(out, now, count * 2 * sizeof(float));
    return count;
}

static void paint_piece(const struct piece *piece, colour face, colour edge, float width)
{
    float points[256];
    int side, count;

    if (!canvas_is_drawing()) {
        return;
    }
    for (side = 1; side >= (piece->is_double ? -1 : 1); side -= 2) {
        count = trace(piece, side, points);
        fill_path(points, count, face);
        draw_path(points, count, 1, width, edge);
    }
}

static struct area bounds(const struct piece *piece, int side)
{
    float left = 1e9f, right = -1e9f, top = 1e9f, bottom = -1e9f;
    int i;

    for (i = 0; i < piece->count; i++) {
        float x = view.x + piece->points[2 * i] * view.scale, y = view.y + side * piece->points[2 * i + 1] * view.scale;

        left = x < left ? x : left;
        right = x > right ? x : right;
        top = y < top ? y : top;
        bottom = y > bottom ? y : bottom;
    }
    return area_of(left, top, right - left, bottom - top);
}

static int part_piece(const struct piece *piece, int team, int seat)
{
    int condition = chassis[team][seat].condition[piece->component], side, clicked = 0;
    colour of = condition_colour(condition);

    for (side = 1; side >= (piece->is_double ? -1 : 1); side -= 2) {
        clicked |= ui_press(bounds(piece, side));
        if (ui_is_hot()) {
            pointed_now = piece->component;
        }
        ui_tip(form("%s: %d%%, %s", component_text(piece->component), condition, condition_word(condition)));
    }
    if (is_component_banned(team, seat, piece->component)) {
        of = theme.bad;
    }
    if (pointed_at == piece->component) {
        paint_piece(piece, blend(theme.panel, of, 0.75f), 0xFFFFFFFF, 2);
    } else {
        paint_piece(piece, blend(theme.panel, of, condition < 50 ? 0.5f : 0.26f), of, 1.3f);
    }
    return clicked;
}

static void helmet(colour of)
{
    fill_circle(view.x + 486 * view.scale, view.y, 26 * view.scale, 0xFF08090B);
    fill_circle(view.x + 494 * view.scale, view.y, 17 * view.scale, of);
}

static void neutral(const struct piece *pieces, int count, colour face, colour edge)
{
    int i;

    for (i = 0; i < count; i++) {
        paint_piece(&pieces[i], face, edge, 1);
    }
}

#define COUNT(list) ((int)(sizeof(list) / sizeof(list[0])))

int car_plan(struct area area, int team, int seat, int is_body)
{
    colour face = blend(theme.panel, theme.raised, 0.9f), edge = blend(theme.line, theme.faint, 0.4f);
    int clicked = -1, i;

    frame_plan(area);
    neutral(wheels, COUNT(wheels), 0xFF262A31, edge);
    if (is_body) {
        for (i = 0; i < 2; i++) { /* the wishbones */
            line_between(view.x + 176 * view.scale, view.y + (i ? 30 : -30) * view.scale, view.x + 212 * view.scale,
                         view.y + (i ? 150 : -150) * view.scale, 4 * view.scale, edge);
            line_between(view.x + 262 * view.scale, view.y + (i ? 36 : -36) * view.scale, view.x + 212 * view.scale,
                         view.y + (i ? 150 : -150) * view.scale, 4 * view.scale, edge);
        }
        if (part_piece(&floor_piece, team, seat)) {
            clicked = 15;
        }
        paint_piece(&hull, face, edge, 1.3f);
        for (i = 0; i < COUNT(body); i++) {
            if (body[i].component == 17 && fitted_number(team, seat, 17) == 0) {
                continue; /* a car without vanes */
            }
            if (part_piece(&body[i], team, seat)) {
                clicked = body[i].component;
            }
        }
    } else {
        neutral(&floor_piece, 1, blend(theme.panel, theme.back, 0.5f), fade(edge, 0.5f));
        neutral(body, COUNT(body), blend(theme.panel, theme.raised, 0.4f), fade(edge, 0.6f));
        paint_piece(&hull, face, edge, 1.3f);
        paint_piece(&engine_block, blend(theme.panel, theme.hover, 0.8f), edge, 1.3f);
        for (i = 0; i < COUNT(inside); i++) {
            if (part_piece(&inside[i], team, seat)) {
                clicked = inside[i].component;
            }
        }
    }
    helmet(team_colour(team));
    if (canvas_is_drawing()) {
        if (pointed_now != pointed_at) {
            ui.wants_frame = 1;
        }
        pointed_at = pointed_now;
        pointed_now = -1;
    }
    return clicked;
}

void plan_point_at(int component)
{
    if (canvas_is_drawing() && component != pointed_now) {
        pointed_now = component;
        ui.wants_frame |= component != pointed_at;
    }
}

int plan_pointed_at(void)
{
    return pointed_at;
}

void car_shape(struct area area, colour of)
{
    colour edge = blend(of, 0xFF000000, 0.45f);

    frame_plan(area);
    neutral(wheels, COUNT(wheels), 0xFF262A31, theme.line);
    neutral(&floor_piece, 1, blend(of, 0xFF000000, 0.65f), edge);
    neutral(&hull, 1, of, edge);
    neutral(body, COUNT(body), of, edge);
    helmet(0xFFF3F4F6);
}

/* Around it ---------------------------------------------------------------------------------------------------------- */

void use_control(int control)
{
    active_control = control;
    page_event = 4;
    ((void (*)(void))page_handler)();
    active_control = 9999;
}

static int next_car_control;

static void look_at_car(int seat)
{
    page_choice_2 = (seat + 2) % 3;
    use_control(next_car_control);
}

void car_choice(struct area area, int next_control)
{
    static const char *const names[] = {"Car 1", "Car 2", "Test car"};
    int clicked;

    if (!stage_can(next_control) && ui_mode != 10) {
        ui_heading(area, form("%s \xB7 %s", team_text(looked_at_team()), seat_text(looked_at_seat())));
        return;
    }
    clicked = ui_segments(area, names, 3, looked_at_seat());
    if (clicked >= 0 && clicked != looked_at_seat() && stage_can(next_control)) {
        next_car_control = next_control;
        stage_call(look_at_car, clicked);
    }
}

void mechanics_meter(struct area area, int control)
{
    const struct department *work = &teams[player_team].mechanics;
    struct area head = cut_top(&area, 22);
    float share = work->capacity > 0 ? (float)work->available / work->capacity : 0;

    if (control >= 0 && stage_can(control)) {
        if (text_link(cut_right(&head, 78), "Share out")) {
            stage_press(control);
        }
        ui_tip("How much of the mechanics' time goes to the cars, and how much to research");
    }
    ui_label(head, head.w < 135 ? "Mechanics" : "Mechanics' time left");
    cut_top(&area, 4);
    ui_bar(cut_top(&area, 6), share, share > 0.25f ? theme.accent : share > 0.08f ? theme.warn : theme.bad);
    cut_top(&area, 4);
    text_in(cut_top(&area, 18), FONT_BODY, 13, theme.soft, ALIGN_LEFT,
            form("%s of %s hours", grouped(work->available), grouped(work->capacity)));
}

struct area foot_of(struct area *area)
{
    struct area foot = cut_bottom(area, 44);

    cut_bottom(area, 16);
    return foot;
}

int foot_button(struct area *foot, enum button_kind kind, enum ui_icon icon, const char *label)
{
    float width = text_wide(FONT_BODY_BOLD, 16, label) + 60;
    struct area area = cut_right(foot, width < 140 ? 140 : width);

    cut_right(foot, 12);
    return ui_button(area, kind, icon, label);
}

int text_link(struct area area, const char *label)
{
    int clicked = ui_press(area);

    text_in(area, FONT_BODY_BOLD, 13, ui_is_hot() ? theme.text : theme.soft, ALIGN_RIGHT, label);
    return clicked;
}
