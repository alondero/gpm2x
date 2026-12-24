/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411d00.

extern unsigned int main_framebuffer;
extern unsigned char menu_strip_file[];
unsigned int unpack_pcx(unsigned char *screen, unsigned char *data, int screen_width, int width, int height, unsigned int flags);

void draw_menu_strip(void)
{
    unpack_pcx(main_framebuffer, &menu_strip_file[0x80], 0, 0x280, 0x15, 0);
}
