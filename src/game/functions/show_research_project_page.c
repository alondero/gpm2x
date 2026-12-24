/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00478710.

int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_research_project_page(void);
int research_project_page_action(void);

void show_research_project_page(void)
{
    int this_x;
    int y;
    int row;

    open_page(draw_research_project_page, research_project_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 0xb, 0);
    add_control(0, "", 0x1ae, 0x199, 2, 0x4025, 1, 0xd, 0);
    add_control(0, "", 500, 0x199, 2, 0x4027, 1, 0xf, 0);
    this_x = 0x82;
    for (row = 0; row < 3; row = row + 1, y = y + 0x14) {
        y = row * 0x14 + 0x82;
        add_control(0, "", this_x + 0x82, y - 2, 0, 0, 0, 0, 8);
        add_control(0, "", this_x + 0x6e, y - 2, 0, 0, 0, 0, 0x10);
        add_press_hotspot(0, this_x - 4, y, 0x87, 0x10);
    }
    add_icon_bar();
    show_page(0);
}
