/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040a8e0.

extern char open_menu_number;
extern unsigned char *help_menu_lines;
extern unsigned char *file_menu_lines;
extern unsigned char *options_menu_lines;
int draw_menu(int x, int y, int tiles, unsigned int lines, char *text);

void draw_open_menu(void)
{
    switch ((int)open_menu_number) {
    case 1:
        draw_menu(7, 0x14, 7, 0xc, file_menu_lines);
        break;
    case 2:
        draw_menu(0x28, 0x14, 10, 0xd, options_menu_lines);
        break;
    case 3:
        draw_menu(0x6e, 0x14, 5, 7, help_menu_lines);
        break;
    }
}
