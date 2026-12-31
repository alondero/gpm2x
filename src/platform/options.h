/* The choices of the player in gpm2x.ini, beside the program. Each of them can be turned off, and then the game does what
 * the original did. Files of the game include this as well, so it needs no header of Windows.
 */
#ifndef GPM2X_OPTIONS_H
#define GPM2X_OPTIONS_H

enum option {
    OPTION_ORIGINAL,         /* 1 turns all others off */
    OPTION_SCALE,            /* size of the window in percent; 0 chooses one for the screen */
    OPTION_RESIZE,
    OPTION_FULL_SCREEN,
    OPTION_SMOOTH,
    OPTION_SHARP_SCREEN,
    OPTION_MINI_WINDOWS,
    OPTION_SNAP,
    OPTION_REMEMBER_PLACES,
    OPTION_MESSAGE_SCALE,    /* percent; 0 follows the window */
    OPTION_MODERN_UI,        /* the pages of src/ui/ in place of those of 1996 */
    OPTION_UI_SCALE,         /* percent: larger letters, less room */
    OPTION_MODERN_HUD,       /* reactive full-width top bar and HD dropdown menus */
    OPTION_MODERN_FONTS,     /* scalable modern TrueType fonts in the game's style */
    OPTION_VECTOR_UI,        /* vectorised HD buttons, panels, boxes, and bars */
    OPTION_MODERN_ICONS,     /* icons.h: drawn icons on the buttons; needs OPTION_VECTOR_UI */
    OPTION_MODERN_MESSAGES,  /* messages.h: notices and questions of the game's own */
    OPTION_SKIP_QUIT_QUESTION,
    OPTION_SHORTCUTS,
    OPTION_SMOOTH_RACE,
    OPTION_PIT_BOARD_PAUSE,  /* the race waits at the pit board of every lap, also in the new interface */
    OPTION_AUTOSAVE,         /* how many files to keep */
    OPTION_MODERN_CAREER,    /* keep a modern career beside the 1996 game and save it (src/port/career.c) */
    OPTION_LIVERY_EDITOR,    /* design the liveries of the teams and show them in the game (src/port/livery.c) */
    OPTION_IMAGE_FILES,      /* common-format pictures in images\\ and mods replace PCX and EDY files (docs/IMAGES.md) */
    OPTION_MIXER,
    OPTION_MUSIC_VOLUME,     /* percent */
    OPTION_EFFECTS_VOLUME,
    OPTION_SPEECH_VOLUME,
    OPTION_NETWORK,
    OPTION_COUNT
};

/* Before load_options every option is off. */
int option(enum option which);
void load_options(void);
/* In gpm2x.ini and at once, but for the options that need a new start: option() keeps their old value until then. */
void set_option(enum option which, int value);
int chosen_option(enum option which); /* what gpm2x.ini says, for the options page */

/* What the options page shows: the label, and the choices with their values, ending in a NULL label. */
struct option_choice {
    const char *label;
    int value;
};
const char *option_section(enum option which); /* of gpm2x.ini */
const char *option_label(enum option which);
const struct option_choice *option_choices(enum option which);
int option_needs_restart(enum option which);

/* The full name of gpm2x.ini, or of the file that the environment variable GPM2X_INI names. */
const char *settings_file(void);

#endif
