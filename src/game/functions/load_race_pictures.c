/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518b90.

extern char car_crash_pictures[];
extern unsigned short race_flags;
extern char slider_pictures[];
extern int page_button_pictures;
extern int icon_bar_pictures;
void load_file();
void load_slider_picture();

void load_race_pictures()
{
    if ((race_flags & 8) == 0) {
        load_file("tmprace.edy", page_button_pictures, 0x3de0);
        load_file("phasebut.edy", page_button_pictures + 0x3de0, 0x2940);
        load_file("general.edy", page_button_pictures, 0x3de0);
        load_file("racebutt.edy", icon_bar_pictures, 0x9c40);
        load_file("slidebar.edy", slider_pictures, 0x120);
        load_file("carcrash.edy", car_crash_pictures, 0x1a68);
        load_slider_picture();
    }
}
