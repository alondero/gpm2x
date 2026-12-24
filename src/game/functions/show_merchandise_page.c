/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047c680.

extern unsigned int page_choice_3;
extern unsigned int goods_x[];
extern unsigned int goods_y[];
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int find_wanted_goods(void);
int draw_merchandise_page(void);
int merchandise_page_action(void);
int show_advice_panel(int advice);

void show_merchandise_page(void)
{
    int i;

    i = 0;
    page_choice_3 = 0xffffffff;
    open_page(draw_merchandise_page, merchandise_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (; i < 0x14; i = i + 1) {
        add_drag_hotspot(i, goods_x[i] - 8, goods_y[i] - 8, 0x30, 0x30);
    }
    find_wanted_goods();
    for (i = 0; i < 0x14; i = i + 1) {
        add_drag_hotspot(i, 0x14, i * 0x10 + 0x50, 0xf5, 0x10);
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x1c);
}
