/* See kit.h. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "kit.h"

#define ROUND 6.0f
#define PARTS 600
#define EASES 256
#define SCROLLS_INSIDE 4 /* in each other */
#define SCROLLS 48
#define TIP_AFTER 450
#define HOLD_BEFORE 380
#define HOLD_AGAIN 55

struct ui ui;
struct theme theme = {
    0xFF0D0F13, 0xFF15181E, 0xFF1D2129, 0xFF272C36, 0xFF2C323D,
    0xFFF3F4F6, 0xFFA4ACB9, 0xFF6C7584,
    0xFFE10600, 0xFFFFFFFF,
    0xFF3DD68C, 0xFFF5B83D, 0xFFFF5C5C, 0xFFB57BFF, 0xFF5AA9FF,
};

static struct {
    unsigned int hot, next_hot;   /* under the mouse */
    unsigned int held;            /* the button of the mouse went down on it */
    unsigned int focus;           /* by the Tab key */
    unsigned int used;            /* clicked, in this pass */
    unsigned int fired;           /* pressed or still held, in this pass */
    unsigned int field;           /* the text field that is typed into */
    unsigned int last;            /* the part that ran last */
    int last_is_down;
    unsigned int hot_since, fire_next;
    int key, letter;              /* of this pass */
    float wheel;
    unsigned int order[PARTS];    /* of the parts, for Tab */
    int count;
    int caret;
    unsigned int moved;           /* the slider that will be set when it is let go */
    float moved_to;
    char tip[200];
    struct area tip_at;
} state;

static struct {
    unsigned int name;
    float value;
    unsigned int at;
} eases[EASES];

static struct scroll {
    unsigned int name;
    float offset, most;
} scrolls[SCROLLS];
static struct {
    struct scroll *scroll;
    struct area area;
} scrolling[SCROLLS_INSIDE];
static int scroll_depth;

/* The list that is being laid out, or the last one there was room for. */
#define innermost scrolling[(scroll_depth < SCROLLS_INSIDE ? scroll_depth : SCROLLS_INSIDE) - 1]

/* Colours --------------------------------------------------------------------------------------------------------- */

/* On a dark page a dark colour of a team has to become lighter, or nobody sees it. */
void theme_set_accent(colour of)
{
    int light = (of >> 16 & 255) * 299 + (of >> 8 & 255) * 587 + (of & 255) * 114;

    if (light < 75000) {
        of = blend(of, 0xFFFFFFFF, (75000 - light) / 255000.0f + 0.08f);
    }
    theme.accent = of | 0xFF000000;
    theme.on_accent = is_light(of) ? 0xFF101216 : 0xFFFFFFFF;
}

/* Which part ------------------------------------------------------------------------------------------------------- */

static unsigned int mixed(unsigned int hash, unsigned int value)
{
    hash = (hash ^ value) * 16777619u;
    return hash ^ hash >> 15;
}

unsigned int ui_name(const void *of, int number)
{
    unsigned int name = mixed(mixed(2166136261u, (unsigned int)(size_t)of), (unsigned int)number);

    return name ? name : 1;
}

static int is_inside(struct area area, float x, float y)
{
    return x >= area.x && x < area.x + area.w && y >= area.y && y < area.y + area.h;
}

/* A part of a list keeps its name while the list rolls. */
static unsigned int name_of(struct area area)
{
    float shift = scroll_depth > 0 ? innermost.scroll->offset : 0;
    unsigned int name = mixed(2166136261u, (unsigned int)(int)(area.x * 2 + 0.5f));

    name = mixed(name, (unsigned int)(int)floorf((area.y + shift) * 2 + 0.5f));
    name = mixed(name, (unsigned int)(int)(area.w * 2 + 0.5f));
    name = mixed(name, (unsigned int)(int)(area.h * 2 + 0.5f));
    return name ? name : 1;
}

static int is_reachable(struct area area)
{
    return is_inside(area, ui.mouse_x, ui.mouse_y)
           && (scroll_depth == 0 || is_inside(innermost.area, ui.mouse_x, ui.mouse_y));
}

static unsigned int add_part(struct area area, int takes_focus)
{
    unsigned int name = name_of(area);

    if (ui.is_input) {
        if (is_reachable(area)) {
            state.next_hot = name;
        }
        if (takes_focus && state.count < PARTS) {
            state.order[state.count++] = name;
        }
    }
    state.last = name;
    state.last_is_down = state.held == name && state.hot == name;
    return name;
}

int ui_press(struct area area)
{
    return add_part(area, 1) == state.used && ui.is_input;
}

int ui_repeat(struct area area)
{
    return add_part(area, 1) == state.fired && ui.is_input;
}

int ui_drag(struct area area, float *x, float *y)
{
    unsigned int name = add_part(area, 0);

    if (state.held != name || !ui.is_input) {
        return 0;
    }
    if (x != NULL) {
        *x = min(1.0f, max(0.0f, (ui.mouse_x - area.x) / area.w));
    }
    if (y != NULL) {
        *y = min(1.0f, max(0.0f, (ui.mouse_y - area.y) / area.h));
    }
    return 1;
}

int ui_is_hot(void)
{
    return state.hot == state.last && (state.held == 0 || state.held == state.last);
}

int ui_is_down(void)
{
    return state.last_is_down;
}

int ui_has_focus(void)
{
    return state.focus == state.last;
}

int ui_key(int key)
{
    if (ui.is_input && state.key == key && state.field == 0) {
        state.key = 0;
        return 1;
    }
    return 0;
}

void ui_tip(const char *text)
{
    if (!ui.is_input && text != NULL && text[0] != 0 && ui_is_hot() && state.held == 0) {
        if (ui.now - state.hot_since >= TIP_AFTER) {
            snprintf(state.tip, sizeof(state.tip), "%s", text);
            state.tip_at = area_of(ui.mouse_x, ui.mouse_y, 0, 0);
        } else {
            ui.wants_frame = 1;
        }
    }
}

float ui_ease(unsigned int name, float target, float milliseconds)
{
    int i, free_one = 0;

    if (ui.is_input) {
        return target;
    }
    for (i = 0; i < EASES; i++) {
        if (eases[i].name == name) {
            float share = (ui.now - eases[i].at) / milliseconds;

            eases[i].at = ui.now;
            share = share > 1 ? 1 : 1 - (1 - share) * (1 - share);
            eases[i].value += (target - eases[i].value) * share;
            if (fabsf(eases[i].value - target) < 0.004f) {
                eases[i].value = target;
            } else {
                ui.wants_frame = 1;
            }
            return eases[i].value;
        }
        if (eases[i].at < eases[free_one].at || (eases[free_one].name != 0 && eases[i].name == 0)) {
            free_one = i;
        }
    }
    eases[free_one].name = name;
    eases[free_one].at = ui.now;
    eases[free_one].value = target; /* what is new does not move */
    return target;
}

/* From the window ------------------------------------------------------------------------------------------------- */

static float pixels_per_unit = 1;
static int pixels_wide, pixels_high;

void ui_resize(int width, int height, float percent)
{
    pixels_wide = width;
    pixels_high = height;
    pixels_per_unit = min(width / UI_WIDTH, height / UI_HEIGHT) * percent / 100;
    if (pixels_per_unit < 0.1f) {
        pixels_per_unit = 0.1f;
    }
    ui.width = width / pixels_per_unit;
    ui.height = height / pixels_per_unit;
}

static void look(ui_screen *screen)
{
    canvas_begin(NULL, pixels_wide, pixels_high, pixels_per_unit);
    ui.is_input = 1;
    state.next_hot = 0;
    state.count = 0;
    scroll_depth = 0;
    screen();
    ui.is_input = 0;
    if (state.next_hot != state.hot) {
        state.hot = state.next_hot;
        state.hot_since = ui.now;
    }
    state.used = state.fired = 0;
    state.key = 0;
    state.letter = 0;
    state.wheel = 0;
}

void ui_mouse_move(int x, int y, ui_screen *screen)
{
    ui.mouse_x = x / pixels_per_unit;
    ui.mouse_y = y / pixels_per_unit;
    look(screen);
}

static int is_part(unsigned int name)
{
    int i;

    for (i = 0; i < state.count; i++) {
        if (state.order[i] == name) {
            return 1;
        }
    }
    return 0;
}

void ui_mouse_down(ui_screen *screen)
{
    look(screen);
    state.held = state.hot;
    state.focus = 0;
    state.field = 0;
    state.fire_next = ui.now + HOLD_BEFORE;
    if (state.held != 0) {
        state.fired = state.held;
        look(screen); /* a slider goes to the mouse at once, and a part that repeats does its first step */
    }
}

void ui_mouse_up(ui_screen *screen)
{
    unsigned int held = state.held;

    look(screen);
    state.held = 0;
    if (held != 0) {
        state.used = held == state.hot ? held : 0;
        look(screen); /* also when it is not used: ui_set_slider waits for the end */
    }
}

void ui_tick(ui_screen *screen)
{
    if (state.held != 0 && state.held == state.hot && (int)(ui.now - state.fire_next) >= 0) {
        state.fire_next = ui.now + HOLD_AGAIN;
        state.fired = state.held;
        look(screen);
    }
}

void ui_mouse_wheel(float lines, ui_screen *screen)
{
    state.wheel = lines;
    look(screen);
    look(screen);
}

int ui_key_down(int key, int has_shift, ui_screen *screen)
{
    int i, next;

    look(screen);
    if (key == VK_TAB && state.count > 0) {
        for (i = 0; i < state.count && state.order[i] != state.focus; i++) {
        }
        next = i == state.count ? (has_shift ? state.count - 1 : 0) : (i + (has_shift ? state.count - 1 : 1)) % state.count;
        state.focus = state.order[next];
        state.field = 0;
        return 1;
    }
    if (state.field == 0 && state.focus != 0 && (key == VK_RETURN || key == VK_SPACE) && is_part(state.focus)) {
        state.used = state.fired = state.focus;
        look(screen);
        return 1;
    }
    state.key = key;
    if (state.field != 0 && (key == VK_RETURN || key == VK_ESCAPE)) {
        state.field = 0;
        state.key = 0;
        return 1;
    }
    look(screen);
    return state.field != 0;
}

void ui_letter(int letter, ui_screen *screen)
{
    if (state.field != 0 && letter >= ' ' && letter != 127) {
        state.letter = letter;
        look(screen);
    }
}

void ui_forget(void)
{
    state.hot = state.held = state.focus = state.used = state.field = state.moved = 0;
    state.hot_since = ui.now;
    memset(scrolls, 0, sizeof(scrolls));
}

int ui_is_held(void)
{
    return state.held != 0;
}

int ui_over_button(void)
{
    return state.hot != 0;
}

unsigned int ui_state(void)
{
    return mixed(mixed(mixed(state.hot, state.held), state.focus), state.field);
}

static void draw_tip(void)
{
    float width, height, x, y;
    struct area box;

    if (state.tip[0] == 0) {
        return;
    }
    width = min(320.0f, text_wide(FONT_BODY, 13, state.tip) + 1);
    height = text_wrapped(area_of(0, 0, width, 0), FONT_BODY, 13, 18, 0, state.tip);
    x = min(state.tip_at.x + 12, ui.width - width - 30);
    y = state.tip_at.y + 22 + height + 20 > ui.height ? state.tip_at.y - height - 22 : state.tip_at.y + 22;
    box = area_of(x, y, width + 20, height + 14);
    shadow(box, ROUND, 14, 0.5f);
    fill_round(box, ROUND, theme.text);
    text_wrapped(inset(box, 10, 7), FONT_BODY, 13, 18, 0xFF16191F, state.tip);
}

void ui_draw(unsigned int *pixels, int width, int height, ui_screen *screen)
{
    (void)width;
    (void)height;
    canvas_begin(pixels, pixels_wide, pixels_high, pixels_per_unit);
    ui.wants_frame = 0;
    ui.is_input = 0;
    state.tip[0] = 0;
    scroll_depth = 0;
    screen();
    draw_tip();
}

/* Parts ----------------------------------------------------------------------------------------------------------- */

static void focus_ring(struct area area, float radius)
{
    if (ui_has_focus()) {
        frame_round(inset(area, -3, -3), radius + 3, 2, theme.text);
    }
}

static int button(int is_enabled, int repeats, struct area area, enum button_kind kind, enum ui_icon icon, const char *label)
{
    colour face, ink;
    int clicked = 0;
    float size = area.h >= 40 ? 16.0f : 14.0f, icon_size = area.h >= 40 ? 20.0f : 17.0f, width;
    int is_hot = 0, is_down = 0;

    if (is_enabled) {
        clicked = repeats ? ui_repeat(area) : ui_press(area);
        is_hot = ui_is_hot();
        is_down = ui_is_down();
    }
    if (canvas_is_drawing()) {
        float lit = is_enabled ? ui_ease(ui_name(ui_button, (int)name_of(area)), is_hot ? 1.0f : 0.0f, 120) : 0;
        struct area inside = area;

        switch (kind) {
        case BUTTON_MAIN:
            face = blend(theme.accent, 0xFFFFFFFF, lit * 0.14f);
            ink = theme.on_accent;
            break;
        case BUTTON_DANGER:
            face = blend(blend(theme.panel, theme.bad, 0.18f), theme.bad, lit * 0.25f);
            ink = blend(theme.bad, 0xFFFFFFFF, 0.35f);
            break;
        case BUTTON_QUIET:
            face = fade(theme.hover, lit);
            ink = blend(theme.soft, theme.text, lit);
            break;
        default:
            face = blend(theme.hover, 0xFFFFFFFF, lit * 0.1f);
            ink = theme.text;
        }
        if (is_down) {
            face = blend(face, 0xFF000000, 0.2f);
        }
        if (!is_enabled) {
            face = kind == BUTTON_QUIET ? 0 : theme.raised;
            ink = theme.faint;
        }
        fill_round(area, ROUND, face);
        width = text_wide(FONT_BODY_BOLD, size, label) + (icon != ICON_NONE ? icon_size + (label[0] ? 8 : 0) : 0);
        inside.x += max(8.0f, (area.w - width) / 2);
        inside.w = min(width + 1, area.w - 16);
        if (icon != ICON_NONE) {
            draw_icon_in(icon, cut_left(&inside, icon_size), icon_size, ink);
            cut_left(&inside, 8);
        }
        if (label[0] != 0) {
            text_in(inside, FONT_BODY_BOLD, size, ink, ALIGN_LEFT, label);
        }
        if (is_enabled) {
            focus_ring(area, ROUND);
        }
    }
    return clicked;
}

int ui_button(struct area area, enum button_kind kind, enum ui_icon icon, const char *label)
{
    return button(1, 0, area, kind, icon, label);
}

int ui_button_if(int is_enabled, struct area area, enum button_kind kind, enum ui_icon icon, const char *label)
{
    return button(is_enabled, 0, area, kind, icon, label);
}

int ui_icon_button_if(int is_enabled, struct area area, enum ui_icon icon, const char *tip)
{
    int clicked = button(is_enabled, 0, area, BUTTON_PLAIN, icon, "");

    if (is_enabled) {
        ui_tip(tip);
    }
    return clicked;
}

int ui_icon_button(struct area area, enum ui_icon icon, const char *tip)
{
    return ui_icon_button_if(1, area, icon, tip);
}

int ui_stepper(struct area area, const char *value, int can_lower, int can_raise)
{
    struct area rest = area, less = cut_left(&rest, area.h), more = cut_right(&rest, area.h);
    int change = 0;

    fill_round(area, ROUND, theme.back);
    if (button(can_lower, 1, less, BUTTON_PLAIN, ICON_MINUS, "")) {
        change = -1;
    }
    if (button(can_raise, 1, more, BUTTON_PLAIN, ICON_PLUS, "")) {
        change = 1;
    }
    number_in(rest, FONT_BODY_BOLD, 14, theme.text, ALIGN_CENTRE, value);
    return change;
}

int ui_switch(struct area area, const char *label, int is_on)
{
    int clicked = ui_press(area);

    if (canvas_is_drawing()) {
        struct area rest = area, track = centred(cut_right(&rest, 40), 38, 22);
        float place = ui_ease(ui_name(ui_switch, (int)name_of(area)), is_on ? 1.0f : 0.0f, 160);

        text_in(rest, FONT_BODY_MEDIUM, 14, ui_is_hot() || is_on ? theme.text : theme.soft, ALIGN_LEFT, label);
        fill_round(track, 11, blend(theme.hover, theme.accent, place));
        fill_circle(track.x + 11 + 16 * place, track.y + 11, 8, blend(0xFFD5D9E0, theme.on_accent, place));
        focus_ring(track, 11);
    }
    return clicked;
}

int ui_tabs(struct area area, const char *const *labels, int count, int chosen)
{
    float x = area.x;
    int i, result = -1;

    fill(area_of(area.x, area.y + area.h - 1, area.w, 1), theme.line);
    for (i = 0; i < count; i++) {
        float width = text_wide(FONT_BODY_BOLD, 14, labels[i]);
        struct area tab = area_of(x, area.y, width, area.h);

        if (ui_press(inset(tab, -12, 0))) {
            result = i;
        }
        text_in(tab, FONT_BODY_BOLD, 14, i == chosen ? theme.text : ui_is_hot() ? theme.text : theme.soft, ALIGN_LEFT,
                labels[i]);
        if (i == chosen) {
            fill(area_of(x, area.y + area.h - 3, width, 3), theme.accent);
        }
        if (ui_has_focus()) {
            focus_ring(inset(tab, -6, 6), 4);
        }
        x += width + 28;
    }
    return result;
}

int ui_segments(struct area area, const char *const *labels, int count, int chosen)
{
    int i, result = -1;

    fill_round(area, ROUND, theme.back);
    for (i = 0; i < count; i++) {
        struct area part = column(inset(area, 3, 3), i, count, 3);

        if (ui_press(part)) {
            result = i;
        }
        if (i == chosen) {
            fill_round(part, ROUND - 2, theme.accent);
        } else if (ui_is_hot()) {
            fill_round(part, ROUND - 2, theme.hover);
        }
        text_in(inset(part, 4, 0), FONT_BODY_BOLD, 13, i == chosen ? theme.on_accent : theme.soft, ALIGN_CENTRE, labels[i]);
        focus_ring(part, ROUND - 2);
    }
    return result;
}

int ui_slider(struct area area, float *value)
{
    struct area track = centred(area, area.w - 16, 6);
    float x = *value;
    int is_dragged = ui_drag(inset(track, 0, (6 - area.h) / 2), &x, NULL);

    if (is_dragged) {
        *value = x;
    }
    if (canvas_is_drawing()) {
        float at = track.x + track.w * *value;

        fill_round(track, 3, theme.hover);
        fill_round(area_of(track.x, track.y, track.w * *value, 6), 3, theme.accent);
        fill_circle(at, track.y + 3, ui_is_hot() || state.last == state.held ? 9.0f : 8.0f, 0xFFFFFFFF);
    }
    return is_dragged;
}

int ui_set_slider(struct area area, float *value)
{
    float now = *value;
    int is_mine = state.moved != 0 && state.moved == name_of(area), is_dragged;

    if (is_mine) {
        now = state.moved_to;
    }
    is_dragged = ui_slider(area, &now);
    if (is_dragged) {
        state.moved = name_of(area);
        state.moved_to = now;
    } else if (is_mine && ui.is_input) {
        state.moved = 0;
        *value = now;
        return 1;
    }
    *value = now;
    return 0;
}

int ui_text_field(struct area area, char *text, int size)
{
    unsigned int name = name_of(area);
    int clicked = ui_press(area), length = (int)strlen(text), changed = 0, i;
    struct area inside = inset(area, 12, 0);

    if (clicked) {
        state.field = name;
        state.caret = length;
        for (i = 0; i < length; i++) {
            char part[200];

            snprintf(part, sizeof(part), "%.*s", i + 1, text);
            if (inside.x + text_wide(FONT_BODY_MEDIUM, 15, part) - 4 > ui.mouse_x) {
                state.caret = i;
                break;
            }
        }
    }
    if (state.field == name && ui.is_input) {
        state.caret = min(state.caret, length);
        if (state.letter != 0 && length + 1 < size) {
            memmove(text + state.caret + 1, text + state.caret, length - state.caret + 1);
            text[state.caret++] = (char)state.letter;
            state.letter = 0;
            changed = 1;
        } else if (state.key == VK_BACK && state.caret > 0) {
            memmove(text + state.caret - 1, text + state.caret, length - state.caret + 1);
            state.caret--;
            changed = 1;
        } else if (state.key == VK_DELETE && state.caret < length) {
            memmove(text + state.caret, text + state.caret + 1, length - state.caret);
            changed = 1;
        } else if (state.key == VK_LEFT) {
            state.caret = max(0, state.caret - 1);
        } else if (state.key == VK_RIGHT) {
            state.caret = min(length, state.caret + 1);
        } else if (state.key == VK_HOME) {
            state.caret = 0;
        } else if (state.key == VK_END) {
            state.caret = length;
        }
    }
    if (canvas_is_drawing()) {
        int is_typed = state.field == name;

        fill_round(area, ROUND, theme.back);
        frame_round(area, ROUND, is_typed ? 2.0f : 1.0f, is_typed ? theme.accent : ui_is_hot() ? theme.faint : theme.line);
        text_in(inside, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, text);
        if (is_typed) {
            char before[200];

            snprintf(before, sizeof(before), "%.*s", state.caret, text);
            if (ui.now / 530 % 2 == 0) {
                fill(area_of(inside.x + text_wide(FONT_BODY_MEDIUM, 15, before), area.y + area.h / 2 - 9, 1.5f, 18),
                     theme.text);
            }
            ui.wants_frame = 1;
        }
        focus_ring(area, ROUND);
    }
    return changed;
}

int ui_row(struct area area, int number, int is_chosen, int is_button)
{
    int clicked = is_button ? ui_press(area) : 0;

    if (is_chosen) {
        fill_round(area, 4, blend(theme.panel, theme.accent, 0.16f));
        fill_round(area_of(area.x, area.y, 3, area.h), 1.5f, theme.accent);
    } else if (is_button && ui_is_hot()) {
        fill_round(area, 4, theme.hover);
    } else if (number % 2 == 1) {
        fill_round(area, 4, fade(theme.raised, 0.55f));
    }
    if (is_button) {
        focus_ring(area, 4);
    }
    return clicked;
}

struct area ui_card_with(struct area area, const char *title, struct area *corner)
{
    struct area inside = inset(area, 20, 16);

    fill_round(area, 10, theme.panel);
    if (title != NULL && title[0] != 0) {
        struct area head = cut_top(&inside, 24);

        text_in(head, FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, title);
        cut_top(&inside, 10);
        if (corner != NULL) {
            *corner = head;
        }
    }
    return inside;
}

struct area ui_card(struct area area, const char *title)
{
    return ui_card_with(area, title, NULL);
}

void ui_heading(struct area area, const char *text)
{
    text_in(area, FONT_NARROW_BOLD, 19, theme.text, ALIGN_LEFT, text);
}

void ui_label(struct area area, const char *text)
{
    text_in(area, FONT_BODY_MEDIUM, 12.5f, theme.soft, ALIGN_LEFT, text);
}

void ui_stat(struct area area, const char *label, const char *value, const char *note, colour of)
{
    ui_label(cut_top(&area, 18), label);
    text_in(cut_top(&area, 32), FONT_NARROW_BOLD, 28, of ? of : theme.text, ALIGN_LEFT, value);
    if (note != NULL) {
        text_in(cut_top(&area, 18), FONT_BODY, 12.5f, theme.soft, ALIGN_LEFT, note);
    }
}

void ui_pair(struct area area, const char *label, const char *value)
{
    float width = text_in(area, FONT_BODY, 14, theme.soft, ALIGN_LEFT, label);

    cut_left(&area, width + 12);
    number_in(area, FONT_BODY_BOLD, 14, theme.text, ALIGN_RIGHT, value);
}

void ui_bar_with_mark(struct area area, float value, float mark, colour of)
{
    value = value < 0 ? 0 : value > 1 ? 1 : value;
    fill_round(area, area.h / 2, theme.hover);
    if (value > 0) {
        fill_round(area_of(area.x, area.y, max(area.h, area.w * value), area.h), area.h / 2, of);
    }
    if (mark >= 0) {
        fill(area_of(area.x + area.w * mark - 1, area.y - 3, 2, area.h + 6), theme.text);
    }
}

void ui_bar(struct area area, float value, colour of)
{
    ui_bar_with_mark(area, value, -1, of);
}

void ui_rating(struct area area, int value, int most)
{
    int i;

    for (i = 0; i < most; i++) {
        fill_slanted(column(area_of(area.x, area.y, area.w - 3, area.h), i, most, 3), 3, i < value ? theme.accent : theme.hover);
    }
}

float ui_chip(float x, float y, const char *text, colour of)
{
    float width = text_wide(FONT_BODY_BOLD, 12, text) + 16;

    fill_round(area_of(x, y, width, 22), 4, blend(theme.panel, of, 0.2f));
    text_in(area_of(x, y, width, 22), FONT_BODY_BOLD, 12, blend(of, 0xFFFFFFFF, 0.25f), ALIGN_CENTRE, text);
    return width;
}

void ui_columns(struct area area, const float *widths, int count, float gap, struct area *out)
{
    float rest = area.w - gap * (count - 1);
    int i, shares = 0;

    for (i = 0; i < count; i++) {
        rest -= widths[i];
        shares += widths[i] == 0;
    }
    for (i = 0; i < count; i++) {
        out[i] = cut_left(&area, widths[i] != 0 ? widths[i] : rest / shares);
        cut_left(&area, gap);
    }
}

void ui_empty(struct area area, enum ui_icon icon, const char *title, const char *text)
{
    struct area block = centred(area, min(area.w, 380.0f), 120);

    draw_icon_in(icon, cut_top(&block, 44), 34, theme.faint);
    text_in(cut_top(&block, 28), FONT_NARROW_BOLD, 19, theme.text, ALIGN_CENTRE, title);
    if (text != NULL) {
        text_in(cut_top(&block, 20), FONT_BODY, 14, theme.soft, ALIGN_CENTRE, text);
    }
}

/* Lists ----------------------------------------------------------------------------------------------------------- */

struct area ui_scroll(struct area area, float content_height)
{
    unsigned int name = name_of(area) ^ 0x5C011u;
    struct scroll *scroll = NULL;
    int i;

    for (i = 0; i < SCROLLS && scroll == NULL; i++) {
        if (scrolls[i].name == name || scrolls[i].name == 0) {
            scroll = &scrolls[i];
        }
    }
    if (scroll == NULL) {
        scroll = &scrolls[0];
        scroll->offset = 0;
    }
    scroll->name = name;
    scroll->most = max(0.0f, content_height - area.h);
    if (scroll->most > 0 && area.h > 0) {
        struct area track = area_of(area.x + area.w - 8, area.y, 8, area.h);
        float part = max(min(32.0f, area.h / 2), area.h * area.h / content_height), y;

        if (ui.is_input && state.wheel != 0 && is_reachable(area)) {
            scroll->offset -= state.wheel * 60;
            state.wheel = 0;
        }
        if (ui_drag(inset(track, -4, 0), NULL, &y)) {
            scroll->offset = (y * area.h - part / 2) / (area.h - part) * scroll->most;
        }
        scroll->offset = max(0.0f, min(scroll->offset, scroll->most));
        fill_round(area_of(track.x + 2, track.y + (area.h - part) * scroll->offset / scroll->most, 5, part), 2.5f,
                   state.last == state.held || ui_is_hot() ? theme.soft : theme.line);
    } else {
        scroll->offset = 0;
    }
    clip_push(area);
    if (scroll_depth < SCROLLS_INSIDE) {
        scrolling[scroll_depth].scroll = scroll;
        scrolling[scroll_depth].area = area;
    }
    scroll_depth++; /* also past the room, for ui_scroll_end */
    return area_of(area.x, area.y - scroll->offset, area.w - (scroll->most > 0 ? 18 : 0), content_height);
}

/* The list in this area, when there is one, begins again at its top. */
void ui_scroll_top(struct area area)
{
    unsigned int name = name_of(area) ^ 0x5C011u;
    int i;

    for (i = 0; i < SCROLLS; i++) {
        if (scrolls[i].name == name) {
            scrolls[i].offset = 0;
        }
    }
}

void ui_scroll_end(void)
{
    scroll_depth--;
    clip_pop();
}

int ui_in_sight(struct area area)
{
    return scroll_depth == 0 || (area.y + area.h > innermost.area.y && area.y < innermost.area.y + innermost.area.h);
}

/* In front of the page -------------------------------------------------------------------------------------------- */

struct area ui_modal(float width, float height, const char *title)
{
    struct area card = centred(area_of(0, 0, ui.width, ui.height), width, height), inside;

    fill(area_of(0, 0, ui.width, ui.height), 0xB0060709);
    shadow(card, 14, 40, 0.6f);
    fill_round(card, 14, blend(theme.panel, theme.raised, 0.5f));
    inside = inset(card, 32, 26);
    if (title != NULL && title[0] != 0) {
        text_in(cut_top(&inside, 34), FONT_NARROW_BOLD, 27, theme.text, ALIGN_LEFT, title);
        cut_top(&inside, 14);
    }
    return inside;
}
