/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004810e0.

extern int restart_sound;
extern unsigned char race_tune;
extern int play_music();
extern int window_is_open();

void play_race_tune(void)
{
    restart_sound = 1;
    if (window_is_open(1) == 0) {
        switch (race_tune) {
        case 0:
            play_music(0x27, 0);
            break;
        case 1:
            play_music(0x28, 0);
            break;
        case 2:
            play_music(0x29, 0);
            break;
        default:
            play_music(0x2a, 0);
            break;
        }
    }
    else {
        switch (race_tune) {
        case 0:
            play_music(0x2b, 0);
            break;
        case 1:
            play_music(0x2c, 0);
            break;
        case 2:
            play_music(0x2d, 0);
            break;
        default:
            play_music(0x2e, 0);
            break;
        }
    }
    race_tune++;
    if (race_tune >= 4) {
        race_tune = 0;
    }
}
