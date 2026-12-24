/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00512530.

#include <windows.h>

#include "network_state.h"
#include "text.h"
#include "message_type.h"

extern short race_view_on;
extern unsigned char text_colour;
extern int app_instance;
extern short focus_car;
extern char text_buffer[];
extern char race_message_texts[];
extern unsigned short race_flags;
int sprintf();
int strlen();
int car_number();
void send_packet();
void draw_race_message();

void show_race_message(int kind, int string_id)
{
    char message[200];

    if (race_view_on == 0) {
        return;
    }
    text_colour = 0xb;
    if (kind == 1) {
        sprintf(message, "%d: %s", car_number(focus_car), load_text(string_id));
    } else {
        strcpy(message, &race_message_texts[string_id * 151]);
        if (network.mode != 0 && network.player == 0 && (race_flags & 8) == 0) {
            send_packet(MSG_RACE_MESSAGE, 2, TO_GUESTS, 0, message, strlen(message) + 1);
        }
    }
    draw_race_message(message);
}
