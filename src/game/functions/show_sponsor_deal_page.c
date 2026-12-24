/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a3e0.

extern unsigned char offered_sponsor;
extern int deal_amount;
extern unsigned char deal_races;
extern unsigned char offered_zone;
extern short player_team;
extern int graphics_buffer;
int start_page_timer(unsigned int callback, unsigned int rate);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_car_sponsor(int team, int place, int position, unsigned int sponsor, int redraw);
int load_zone_picture(int position, unsigned int block, unsigned int buffer);
int blink_sponsor_zone(int redraw);
int draw_sponsor_deal_page(void);
int sponsor_deal_page_action(void);

void show_sponsor_deal_page(int block, unsigned int position, unsigned int amount, unsigned char races)
{
    int unread;

    unread = 0;
    offered_sponsor = (unsigned char)block;
    offered_zone = (unsigned char)position;
    deal_races = races;
    deal_amount = amount;
    load_zone_picture(position, block, graphics_buffer + 20000);
    open_page(draw_sponsor_deal_page, sponsor_deal_page_action, ignore_key);
    add_control(0, "", 500, 0x199, 0, 0x400d, 0, 0xd, 0);
    add_control(0, "", 0x23a, 0x199, 0, 0x401b, 0, 1, 0);
    show_page(0);
    draw_car_sponsor((int)player_team, 0, offered_zone, offered_sponsor, 0);
    start_page_timer(blink_sponsor_zone, 3);
}
