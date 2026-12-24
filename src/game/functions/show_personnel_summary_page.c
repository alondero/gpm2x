/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e3460.

extern int page_choice_1;
extern short player_team;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_personnel_summary_page(void);
int personnel_summary_page_action(void);

void show_personnel_summary_page(void)
{
    page_choice_1 = (int)player_team;
    open_page(draw_personnel_summary_page, personnel_summary_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, "", 500, 0x199, 0, 0x4027, 0, 5, 0);
    add_control(0, "", 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
    add_icon_bar();
    show_page(0);
}
