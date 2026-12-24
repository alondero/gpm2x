/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004815c0.

extern char page_background;
extern short track_number;
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int keep_track_picture(void);
int sprintf();

void load_track_picture(int show)
{
    char name [200];

    sprintf(name, "tracks\\track%d.pcx", (int)track_number);
    load_backdrop(name, 0x14);
    keep_track_picture();
    if (show != 0) {
        sprintf(name, "tracks\\track%da.pcx", (int)track_number);
        load_backdrop(name, 4);
        load_backdrop("tracks\\trakbase.pcx", 0x34);
        save_screen();
    }
    else {
        sprintf(name, "tracks\\track%da.pcx", (int)track_number);
        load_backdrop(name, 0x14);
        load_backdrop("tracks\\trakbase.pcx", 0x34);
        save_screen();
    }
    page_background = 0x12;
}
