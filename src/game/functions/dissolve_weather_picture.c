/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fae40.

extern int weather_picture_step;
extern unsigned int glyph_index;
extern unsigned int scratch_buffer;
int draw_pixel(int x, int y);
int stop_page_timer(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int rand();

void dissolve_weather_picture(void)
{
    int i;
    int offset_2;
    int loop_k;
    int j;

    for (loop_k = 0; loop_k < 400; loop_k = loop_k + 1) {
        i = (rand() << 6) / 0x7fff;
        j = (rand() << 6) / 0x7fff;
        offset_2 = j * 0x40 + i;
        glyph_index = (int)*(char *)(offset_2 + scratch_buffer);
        draw_pixel(i + 0x113, j + 0x4c);
    }
    show_area(0x113, 0x4c, 0x40, 0x40);
    weather_picture_step = weather_picture_step + 1;
    if (weather_picture_step >= 0x14) {
        stop_page_timer();
        show_page(0);
    }
}
