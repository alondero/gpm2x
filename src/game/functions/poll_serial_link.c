/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509970.

#include "network_state.h"
#include "serial_link.h"

extern unsigned char packet_buffer[];
extern int packet_count;
extern int serial_transfer_wanted;
extern char packet_is_being_sent;
extern char serial_link_is_busy;
extern char file_send_requested;
extern unsigned char serial_poll_is_running;
void read_serial_link();
void watch_serial_link();

void poll_serial_link(void)
{
    struct serial_port *open_port;
    int the_flag;
    int the_unread;

    open_port = ((struct serial_link *)network.app)->port;
    if (packet_is_being_sent != 0 || open_port == 0) {
        return;
    }
    if (serial_poll_is_running != 0) {
        return;
    }
    if (file_send_requested > 0 && (packet_count == 0 || serial_transfer_wanted != 0)) {
    } else {
    }
    if (network.mode == 0x63 || network.mode == 1) {
        the_flag = 1;
    } else {
        the_flag = 0;
    }
    if (the_flag == 0 || serial_link_is_busy == 1) {
        return;
    }
    serial_poll_is_running = 1;
    the_unread = open_port->read(open_port, (char *)packet_buffer, 0x7f);
    if (open_port->count > 0) {
        packet_buffer[open_port->count] = 0;
        if (packet_buffer[0] == 0xab) {
            read_serial_link();
        }
    }
    watch_serial_link();
    serial_poll_is_running = 0;
}
