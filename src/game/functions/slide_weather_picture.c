/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004faf00.

extern int weather_picture_step;
extern int scratch_buffer;
int stop_page_timer(void);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);

void slide_weather_picture(void)
{
    int the_pictures;
    int height;

    height = weather_picture_step << 2;
    height = (height < 0x40 ? height : 0x40) > 0 ? (height < 0x40 ? height : 0x40) : 0;
    if (0x40 - height != 0) {
        the_pictures = scratch_buffer + 0x1000;
        draw_picture(0, 0x113, height + 0x4c, 0x40, 0x40 - height, the_pictures);
    }
    if (height != 0) {
        the_pictures = scratch_buffer;
        the_pictures = the_pictures + (0x40 - height) * 0x40;
        draw_picture(0, 0x113, 0x4c, 0x40, height, the_pictures);
    }
    weather_picture_step = weather_picture_step + 1;
    show_area(0x113, 0x4c, 0x40, 0x40);
    if (weather_picture_step >= 0x10) {
        stop_page_timer();
        show_page(0);
    }
}
