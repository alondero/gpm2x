/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005121a0.

extern unsigned char driver_message_first[];
extern short focus_car;
extern char race_message_texts[];
extern unsigned char driver_message_next[];
int draw_panel_text();

void draw_driver_messages_panel()
{
    int unread_8;
    int unread_9;
    int the_y;
    int i;

    unread_9 = driver_message_first[focus_car];
    unread_8 = driver_message_next[focus_car];
    the_y = 0x10;
    i = 0;
    for (; i < 0xa; i++) {
        the_y += 0x10;
        draw_panel_text(&race_message_texts[i * 151], 0x14, the_y, 0, 0xb);
    }
}
