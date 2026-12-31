/* Reads and writes gpm2x.ini. docs/OPTIONS.md describes the options for the player. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "options.h"

static const struct option_choice switched[] = {{"Off", 0}, {"On", 1}, {NULL, 0}};
static const struct option_choice scales[] = {{"Fit the screen", 0}, {"1x (original)", 100}, {"1.5x", 150}, {"2x", 200},
                                              {"2.5x", 250}, {"3x", 300}, {"4x", 400}, {NULL, 0}};
static const struct option_choice message_scales[] = {{"As the window", 0}, {"1x (original)", 100}, {"1.5x", 150},
                                                      {"2x", 200}, {NULL, 0}};
static const struct option_choice ui_scales[] = {{"Small", 90}, {"Normal", 100}, {"Large", 107}, {"Larger", 115}, {NULL, 0}};
static const struct option_choice volumes[] = {{"Silent", 0}, {"20%", 20}, {"40%", 40}, {"60%", 60}, {"80%", 80},
                                               {"100%", 100}, {NULL, 0}};
static const struct option_choice save_counts[] = {{"Off", 0}, {"Keep 1", 1}, {"Keep 3", 3}, {"Keep 5", 5},
                                                   {"Keep 10", 10}, {NULL, 0}};

static const struct {
    const char *section, *key, *label;
    int start, off, lowest, highest;
    const struct option_choice *choices;
    int needs_restart;
} table[OPTION_COUNT] = {
    [OPTION_ORIGINAL] = {"gpm2x", "original", "Play exactly as in 1996", 0, 0, 0, 1, switched, 1},
    [OPTION_SCALE] = {"display", "scale", "Window size", 0, 100, 0, 800, scales, 0},
    [OPTION_RESIZE] = {"display", "resize", "Resize by dragging the edge", 1, 0, 0, 1, switched, 0},
    [OPTION_FULL_SCREEN] = {"display", "full_screen", "Full screen (F11)", 0, 0, 0, 1, switched, 0},
    [OPTION_SMOOTH] = {"display", "smooth", "Smooth scaling", 1, 0, 0, 1, switched, 0},
    [OPTION_SHARP_SCREEN] = {"display", "sharp_screen", "Sharp on high-DPI screens", 1, 0, 0, 1, switched, 1},
    [OPTION_MINI_WINDOWS] = {"display", "mini_windows", "Scale the race windows", 1, 0, 0, 1, switched, 0},
    [OPTION_SNAP] = {"display", "snap", "Race windows snap to edges", 1, 0, 0, 1, switched, 0},
    [OPTION_REMEMBER_PLACES] = {"display", "remember_places", "Remember window places", 1, 0, 0, 1, switched, 0},
    [OPTION_MESSAGE_SCALE] = {"display", "message_scale", "Size of messages", 0, 100, 0, 400, message_scales, 0},
    [OPTION_MODERN_UI] = {"display", "modern_ui", "New interface", 1, 0, 0, 1, switched, 0},
    [OPTION_UI_SCALE] = {"display", "ui_scale", "Size of the new interface", 100, 100, 80, 115, ui_scales, 0},
    [OPTION_MODERN_HUD] = {"display", "modern_hud", "Reactive HD top bar & menus", 1, 0, 0, 1, switched, 0},
    [OPTION_MODERN_FONTS] = {"display", "modern_fonts", "Modern scalable fonts", 1, 0, 0, 1, switched, 0},
    [OPTION_VECTOR_UI] = {"display", "vector_ui", "Vectorised HD buttons & panels", 1, 0, 0, 1, switched, 0},
    [OPTION_MODERN_ICONS] = {"display", "modern_icons", "Redrawn HD icons", 1, 0, 0, 1, switched, 0},
    [OPTION_MODERN_MESSAGES] = {"display", "modern_messages", "Messages inside the game", 1, 0, 0, 1, switched, 0},
    [OPTION_SKIP_QUIT_QUESTION] = {"game", "skip_quit_question", "Quit without asking", 0, 0, 0, 1, switched, 0},
    [OPTION_SHORTCUTS] = {"game", "shortcuts", "Keyboard shortcuts", 1, 0, 0, 1, switched, 0},
    [OPTION_SMOOTH_RACE] = {"game", "smooth_race", "Smoother cars", 1, 0, 0, 1, switched, 0},
    [OPTION_PIT_BOARD_PAUSE] = {"game", "pit_board_pause", "Pause at every pit board", 0, 1, 0, 1, switched, 0},
    [OPTION_AUTOSAVE] = {"game", "autosave", "Autosave before each race", 3, 0, 0, 10, save_counts, 0},
    [OPTION_MODERN_CAREER] = {"game", "modern_career", "Modern career", 0, 0, 0, 1, switched, 0},
    [OPTION_LIVERY_EDITOR] = {"game", "livery_editor", "Livery editor", 1, 0, 0, 1, switched, 0},
    [OPTION_IMAGE_FILES] = {"game", "image_files", "Common image files", 1, 0, 0, 1, switched, 0},
    [OPTION_MIXER] = {"sound", "mixer", "Mix sounds together", 1, 0, 0, 1, switched, 1},
    [OPTION_MUSIC_VOLUME] = {"sound", "music", "Music volume", 100, 100, 0, 100, volumes, 0},
    [OPTION_EFFECTS_VOLUME] = {"sound", "effects", "Effects volume", 100, 100, 0, 100, volumes, 0},
    [OPTION_SPEECH_VOLUME] = {"sound", "speech", "Speech volume", 100, 100, 0, 100, volumes, 0},
    [OPTION_NETWORK] = {"network", "sockets", "Network games", 1, 0, 0, 1, switched, 1},
};

static int chosen[OPTION_COUNT]; /* what gpm2x.ini says */
static int values[OPTION_COUNT]; /* what counts now: an option that needs a new start keeps its value until then */
static int loaded;

const char *settings_file(void)
{
    static char name[MAX_PATH];
    char given[MAX_PATH], *end;
    DWORD length;

    if (name[0] != 0) {
        return name;
    }
    /* Windows would look for a name without a folder in its own folder, so it gets the current one here. */
    length = GetEnvironmentVariableA("GPM2X_INI", given, sizeof(given));
    if (length > 0 && length < sizeof(given)) {
        length = GetFullPathNameA(given, sizeof(name), name, NULL);
        if (length > 0 && length < sizeof(name)) {
            return name;
        }
    }
    GetModuleFileNameA(NULL, name, sizeof(name));
    end = strrchr(name, '\\');
    end = end ? end + 1 : name;
    snprintf(end, sizeof(name) - (end - name), "gpm2x.ini");
    return name;
}

int option(enum option which)
{
    if (!loaded || (values[OPTION_ORIGINAL] && which != OPTION_ORIGINAL)) {
        return table[which].off;
    }
    return values[which];
}

int chosen_option(enum option which)
{
    return chosen[which];
}

void load_options(void)
{
    char text[32], *end;
    long value;
    int i;

    for (i = 0; i < OPTION_COUNT; i++) {
        values[i] = table[i].start;
        GetPrivateProfileStringA(table[i].section, table[i].key, "", text, sizeof(text), settings_file());
        value = strtol(text, &end, 10);
        if (end != text) { /* a word instead of a number leaves the option as it is without the file */
            values[i] = value < table[i].lowest ? table[i].lowest : value > table[i].highest ? table[i].highest : value;
        }
        chosen[i] = values[i];
    }
    loaded = 1;
}

void set_option(enum option which, int value)
{
    char text[16];

    chosen[which] = value;
    if (!table[which].needs_restart) {
        values[which] = value;
    }
    snprintf(text, sizeof(text), "%d", value);
    WritePrivateProfileStringA(table[which].section, table[which].key, text, settings_file());
}

const char *option_section(enum option which)
{
    return table[which].section;
}

const char *option_label(enum option which)
{
    return table[which].label;
}

const struct option_choice *option_choices(enum option which)
{
    return table[which].choices;
}

int option_needs_restart(enum option which)
{
    return table[which].needs_restart;
}
