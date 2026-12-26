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
    OPTION_SKIP_QUIT_QUESTION,
    OPTION_SHORTCUTS,
    OPTION_SMOOTH_RACE,
    OPTION_AUTOSAVE,         /* how many files to keep */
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
void set_option(enum option which, int value); /* now and in gpm2x.ini */

/* What the options page shows: the label, and the choices with their values, ending in a NULL label. */
struct option_choice {
    const char *label;
    int value;
};
const char *option_label(enum option which);
const struct option_choice *option_choices(enum option which);
int option_needs_restart(enum option which);

/* The full name of gpm2x.ini, or of the file that the environment variable GPM2X_INI names. */
const char *settings_file(void);

#endif
