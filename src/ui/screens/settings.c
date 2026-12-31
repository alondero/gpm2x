/* The options of gpm2x.ini and the mods, as a window of the interface over whatever is open. */
#include <string.h>

#include "game.h"
#include "settings_screen.h"
#include "stage.h"

#include "../../platform/mods.h"
#include "../../platform/options.h"

void apply_option(enum option which); /* options_page.c */

struct line {
    enum option option;
    const char *text;
};

static const struct line display[] = {
    {OPTION_FULL_SCREEN, "F11 changes it at any time."},
    {OPTION_SCALE, "Or drag the edge of the window."},
    {OPTION_UI_SCALE, "Larger letters leave less room for the rest."},
    {OPTION_SHARP_SCREEN, "Uses every pixel of a screen that Windows enlarges."},
    {OPTION_REMEMBER_PLACES, "The window opens where and as large as you left it."},
    {OPTION_MODERN_MESSAGES, "Off: messages and questions are boxes of Windows."},
    {OPTION_MESSAGE_SCALE, NULL},
    {OPTION_IMAGE_FILES, "PNG, JPEG and others in the folder images replace pictures."},
};
static const struct line game[] = {
    {OPTION_PIT_BOARD_PAUSE, "Off: the board appears beside the race, which goes on."},
    {OPTION_SMOOTH_RACE, "Same speed, more and smaller steps."},
    {OPTION_AUTOSAVE, "Made when a race is announced."},
    {OPTION_SHORTCUTS, "F1 lists the keys."},
    {OPTION_SKIP_QUIT_QUESTION, NULL},
    {OPTION_MODERN_CAREER, "Keeps the whole history, in a format of its own."},
    {OPTION_LIVERY_EDITOR, "Shows your designs in the game."},
    {OPTION_NETWORK, "Over TCP/IP."},
};
static const struct line sound[] = {
    {OPTION_MUSIC_VOLUME, NULL}, {OPTION_EFFECTS_VOLUME, NULL}, {OPTION_SPEECH_VOLUME, NULL},
    {OPTION_MIXER, "Off: one sound at a time, as in 1996."},
};
static const struct line classic[] = {
    {OPTION_ORIGINAL, "Turns everything off that gpm2x added."},
    {OPTION_MODERN_UI, "Off: the pages of 1996, with the options below."},
    {OPTION_MODERN_HUD, NULL}, {OPTION_MODERN_FONTS, NULL}, {OPTION_VECTOR_UI, NULL}, {OPTION_MODERN_ICONS, NULL},
    {OPTION_SMOOTH, NULL}, {OPTION_RESIZE, NULL}, {OPTION_MINI_WINDOWS, NULL}, {OPTION_SNAP, NULL},
};
static const struct {
    const char *name;
    const struct line *lines;
    int count;
} groups[] = {{"Display", display, sizeof(display) / sizeof(display[0])}, {"Game", game, sizeof(game) / sizeof(game[0])},
              {"Sound", sound, sizeof(sound) / sizeof(sound[0])}, {"1996", classic, sizeof(classic) / sizeof(classic[0])}};

static int shown;           /* a group, or the mods after them */
static int needs_restart;   /* something changed that counts from the next start */

/* Options ----------------------------------------------------------------------------------------------------------- */

static struct { enum option option; int value; } wanted;

static void change(int unused)
{
    (void)unused;
    set_option(wanted.option, wanted.value);
    if (option_needs_restart(wanted.option)) {
        needs_restart = 1;
    } else {
        apply_option(wanted.option);
    }
}

static void want(enum option which, int value)
{
    wanted.option = which;
    wanted.value = value;
    stage_call(change, 0);
}

static void option_line(struct area area, enum option which, const char *text)
{
    const struct option_choice *choices = option_choices(which);
    int now = chosen_option(which), count, at = -1, clicked;
    struct area names;
    const char *label = option_label(which);

    for (count = 0; choices[count].label != NULL; count++) {
        if (choices[count].value == now) {
            at = count;
        }
    }
    if (option_needs_restart(which)) {
        label = form("%s *", label);
    }
    fill(area_of(area.x, area.y + area.h - 1, area.w, 1), theme.line);
    names = area;
    if (text != NULL) {
        text_in(area_of(area.x, area.y + area.h / 2 + 1, area.w - 230, 18), FONT_BODY, 13, theme.soft, ALIGN_LEFT, text);
        names.h = area.h / 2 + 2;
        names.y += 3;
    }
    if (count == 2 && strcmp(choices[0].label, "Off") == 0) {
        /* The label of the switch is at the left, so that the whole line can be clicked. */
        if (ui_switch(area, "", now != 0)) {
            want(which, !now);
        }
        text_in(names, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, label);
        return;
    }
    text_in(names, FONT_BODY_MEDIUM, 15, theme.text, ALIGN_LEFT, label);
    clicked = ui_stepper(centred(cut_right(&area, 210), 210, 34), at < 0 ? form("%d", now) : choices[at].label, at != 0, at < count - 1);
    if (clicked != 0) {
        want(which, choices[at < 0 ? (clicked > 0 ? 0 : count - 1) : at + clicked].value);
    }
}

/* Mods -------------------------------------------------------------------------------------------------------------- */

static struct mod_list mods;
static const char *refusal; /* why the last change of them did not happen */

static void keep_mods(int unused)
{
    (void)unused;
    refusal = mod_list_problem(&mods);
    if (save_mod_list(&mods)) {
        needs_restart = 1;
    } else if (refusal == NULL) {
        refusal = "This cannot be kept: gpm2x.ini cannot be written.";
    }
    find_mod_list(&mods); /* what the file says now */
}

static void swap(int a, int b)
{
    struct mod_entry other = mods.entries[a];

    mods.entries[a] = mods.entries[b];
    mods.entries[b] = other;
}

static void mod_lines(struct area area)
{
    int i, active = 0;
    struct area list;

    text_in(cut_top(&area, 24), refusal != NULL ? FONT_BODY_MEDIUM : FONT_BODY, 14, refusal != NULL ? theme.warn : theme.soft, ALIGN_LEFT,
            refusal != NULL ? refusal : "Each folder in mods is one. When two have the same file, the upper one counts.");
    cut_top(&area, 10);
    if (mods.count == 0) {
        ui_empty(area, ICON_PACKAGE, "No mods installed", "Put a folder with its files into the folder mods beside the game.");
        return;
    }
    for (i = 0; i < mods.count; i++) {
        active += mods.entries[i].is_active;
    }
    list = ui_scroll(area, mods.count * 58.0f);
    for (i = 0; i < mods.count; i++) {
        struct mod_entry *mod = &mods.entries[i];
        struct area line = row_of(list, i, 50, 8), part;

        fill_round(line, 8, mod->is_active ? blend(theme.panel, theme.accent, 0.22f) : theme.raised);
        line = inset(line, 14, 0);
        part = cut_right(&line, 60);
        if (ui_switch(area_of(part.x, part.y + 8, part.w, 34), "", mod->is_active)) {
            mod->is_active = !mod->is_active;
            if (mod->is_active) { /* below the others that are active */
                int at;

                for (at = i; at > 0 && !mods.entries[at - 1].is_active; at--) {
                    swap(at, at - 1);
                }
            } else {
                int at;

                for (at = i; at + 1 < mods.count && mods.entries[at + 1].is_active; at++) {
                    swap(at, at + 1);
                }
            }
            stage_call(keep_mods, 0);
            break;
        }
        cut_right(&line, 12);
        if (mod->is_active) {
            if (ui_icon_button_if(i + 1 < active, centred(cut_right(&line, 38), 34, 34), ICON_ARROW_DOWN, "Counts less")) {
                swap(i, i + 1);
                stage_call(keep_mods, 0);
                break;
            }
            if (ui_icon_button_if(i > 0, centred(cut_right(&line, 38), 34, 34), ICON_ARROW_UP, "Counts more")) {
                swap(i, i - 1);
                stage_call(keep_mods, 0);
                break;
            }
        }
        cut_right(&line, 12);
        text_in(cut_left(&line, 26), FONT_NARROW_BOLD, 17, theme.soft, ALIGN_LEFT, mod->is_active ? form("%d", i + 1) : "");
        text_in(cut_left(&line, line.w * 0.6f), FONT_BODY_BOLD, 15.5f, mod->is_active ? theme.text : theme.soft, ALIGN_LEFT, mod->name);
        text_in(line, FONT_BODY, 13.5f, mod->is_missing ? theme.bad : theme.soft, ALIGN_RIGHT,
                mod->is_missing ? "Folder not found" : form("%d file%s", mod->files, mod->files == 1 ? "" : "s"));
    }
    ui_scroll_end();
}

/* The window -------------------------------------------------------------------------------------------------------- */

static void settings_window(void)
{
    static const char *const names[] = {"Display", "Game", "Sound", "Pages of 1996", "Mods"};
    float height = ui.height - 60 < 680 ? ui.height - 60 : 680;
    struct area inside = ui_modal(ui.width - 60 < 860 ? ui.width - 60 : 860, height, "Options"), foot;
    int clicked = ui_tabs(cut_top(&inside, 38), names, 5, shown), i;

    if (clicked >= 0) {
        shown = clicked;
    }
    cut_top(&inside, 12);
    foot = cut_bottom(&inside, 42);
    cut_bottom(&inside, 14);
    if (shown < 4) {
        int count = groups[shown].count;
        struct area list = ui_scroll(inside, count * 52.0f);

        for (i = 0; i < count; i++) {
            option_line(row_of(list, i, 52, 0), groups[shown].lines[i].option, groups[shown].lines[i].text);
        }
        ui_scroll_end();
    } else {
        mod_lines(inside);
    }
    if (ui_button(cut_right(&foot, 130), BUTTON_MAIN, ICON_NONE, "Done")) {
        stage_show(NULL);
    }
    text_in(foot, FONT_BODY, 13.5f, needs_restart ? theme.warn : theme.faint, ALIGN_LEFT,
            needs_restart ? "Some of this counts from the next start of the game." : "* counts from the next start");
}

void show_settings_window(void)
{
    refusal = NULL;
    find_mod_list(&mods);
    stage_show(settings_window);
}

void show_mods_window(void)
{
    shown = 4;
    show_settings_window();
}

void settings_draw_for_test(int tab)
{
    shown = tab;
    settings_window();
}
