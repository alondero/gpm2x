/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477ea0.

extern int page_choice_1;
extern int common_button_pictures;
extern int control_pictures;
extern short player_team;
extern unsigned char * research_line_names[];
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_research_projects_page(void);
int research_projects_page_action(void);

void show_research_projects_page(void)
{
    int i;
    int y;

    y = 0x69;
    control_pictures = common_button_pictures;
    page_choice_1 = (int)player_team;
    open_page(draw_research_projects_page, research_projects_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 0, 0xb, 0);
    add_control(0x3c, "", 0x11b, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    add_control(0x3c, "", 0x193, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    add_control(0x3c, "", 0x20b, 0x1ab, 1, 0, 0, 0x57, 0x8000);
    for (i = 0; i < 9; i = i + 1) {
        add_control(0, research_line_names[i], 0x28, y, 4, i + 0x31, 0, 0, 0)
            ;
        y = y + 0x20;
    }
    add_icon_bar();
    show_page(0);
}
