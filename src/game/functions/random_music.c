/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3bb0.

extern unsigned int current_music;
extern unsigned int restart_sound;
extern short race_index;
int play_music(int tune);
int pause_for_sound(void);
int rand();

void random_music(void)
{
    restart_sound = (unsigned int)((rand() * 0x14) / 0x7fff == 0);
    switch(race_index & 7) {
    case 0:
        if (current_music != 9) {
            play_music(9, 0);
        }
        break;
    case 1:
        if (current_music != 0xc) {
            play_music(0xc, 0);
        }
        break;
    case 2:
        if (current_music != 0xd) {
            play_music(0xd, 0);
        }
        break;
    case 3:
        if (current_music != 0x10) {
            play_music(0x10, 0);
        }
        break;
    case 4:
        if (current_music != 0xb) {
            play_music(0xb, 0);
        }
        break;
    case 5:
        if (current_music != 10) {
            play_music(10, 0);
        }
        break;
    case 6:
        if (current_music != 0xf) {
            play_music(0xf, 0);
        }
        break;
    default:
        if (current_music != 0xe) {
            play_music(0xe, 0);
        }
        break;
    }
    pause_for_sound("play_main_tune_music");
}
