/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005048f0.

#define WIN32_LEAN_AND_MEAN
#define calloc calloc_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef calloc
#undef strcpy
#include "network_state.h"
#include "link_settings.h"
#include "serial_link.h"
#include "kept_packet.h"

extern int main_window;
int read_link_settings(int *settings);
int register_chat_classes(HINSTANCE instance);
int calloc();
int strcpy();

int start_link(unsigned int instance, unsigned int handle, unsigned int title)
{
    struct serial_link *new_link;
    int result;
    int n;

    result = 0;
    network.players = 0;
    network.mode = 0;
    network.window = handle;
    network.instance = instance;
    network.packet_handler = 0;
    network.event_handler = 0;
    network.extra_handler = 0;
    network.title = title;
    new_link = calloc(1, 0x8a6);
    if (new_link == 0) {
        return 0;
    }
    else {
        network.app = new_link;
    }
    new_link->device = 0;
    new_link->is_connected = 0;
    new_link->cursor_state = 0;
    new_link->local_echo = 0;
    new_link->auto_wrap = 1;
    new_link->port_number = 0;
    new_link->speed = 0x4b00;
    new_link->data_bits = 8;
    new_link->flow_control = 2;
    new_link->parity = 0x4e;
    new_link->stop_bits = 1;
    new_link->uses_xon_xoff = 0;
    new_link->width = 0;
    new_link->height = 0;
    new_link->scroll_x = 0;
    new_link->scroll_y = 0;
    new_link->offset_x = 0;
    new_link->offset_y = 0;
    new_link->column = 0;
    new_link->row = 0;
    new_link->font = 0;
    new_link->text_colour = 0xffffff;
    new_link->use_receive_event = 1;
    new_link->display_errors = 1;
    new_link->window = main_window;
    new_link->post_event = (int)CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 1, 1, (LPCSTR)0x0);
    if (new_link->post_event == 0) {
        CloseHandle((HANDLE)new_link->reading.event);
        CloseHandle((HANDLE)new_link->writing.event);
        return 0;
    }
    link_settings.serial_port = 1;
    link_settings.serial_speed = 0x4b00;
    link_settings.serial_parity = 0x4e;
    link_settings.serial_data_bits = 8;
    link_settings.serial_stop_bits = 1;
    strcpy(link_settings.phone, "");
    read_link_settings(&link_settings);
    for (n = 0; n < 5; n = n + 1) {
        kept_packets[n].is_used = 0;
    }
    if (register_chat_classes(instance) != 0) {
        result = 1;
    }
    return result;
}
