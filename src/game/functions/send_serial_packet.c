/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508590.

#include "packet.h"
#include "network_state.h"
#include "message_type.h"
#include "serial_link.h"

extern char outgoing_packet[];
extern unsigned char outgoing_packet_kind[];
extern char packet_buffer[];
extern int serial_transfer_wanted;
extern unsigned char serial_send_is_running;
extern int notice_is_open();
extern int wait_for_network();
extern int give_up_on_packets();
extern int store_packet();
extern int log_network_text();
extern int send_file_over_serial();
extern int __fastcall read_serial_buffer(struct serial_port *, int, int, int);

char send_serial_packet(char kind)
{
    unsigned char start_mark;
    int *question;
    struct packet_header report;
    struct serial_port *this_port;
    int the_count;

    this_port = ((struct serial_link *)network.app)->port;
    the_count = 0;
    if (serial_send_is_running != 0) {
        return 0;
    }
    question = (int *)(outgoing_packet + 0x17);
    if (outgoing_packet_kind[0] == 2 && outgoing_packet_kind[3] == 3 && notice_is_open() == 0 && question[4] == 0x75) {
        return 1;
    }
    serial_send_is_running = 1;
LAB_00508617:
    ;
    start_mark = 0xab;
    this_port->write_byte(this_port, start_mark);
    read_serial_buffer(this_port, (int)packet_buffer, 1, 0xc8);
    if (this_port->count > 0) {
        packet_buffer[this_port->count] = 0;
    }
    if (*(unsigned char *)packet_buffer != 0x83) {
        if (*(unsigned char *)packet_buffer == 0xab) {
            log_network_text("Receipt says hello!");
        }
        the_count++;
        if (the_count > 3) {
            log_network_text(" Link Not Responding.");
            if (give_up_on_packets() != 0) {
                serial_send_is_running = 0;
                return 0;
            }
            store_packet();
            serial_send_is_running = 0;
            return 0;
        }
        else {
            log_network_text("Retry no ED_LISTEN.");
            goto LAB_00508617;
        }
    }
    this_port->write(this_port, outgoing_packet, network.packet_length);
    read_serial_buffer(this_port, (int)packet_buffer, 2, 0xc8);
    if (this_port->count > 0) {
        packet_buffer[this_port->count] = 0;
    }
    if (*(unsigned char *)packet_buffer != 0x97) {
    LAB_0050873d:
        ;
        the_count++;
        if (the_count > 3) {
            log_network_text(" Link Not ReplyingXXX.");
            if (give_up_on_packets() != 0) {
                serial_send_is_running = 0;
                return 0;
            }
            store_packet();
            serial_send_is_running = 0;
            return 0;
        }
        log_network_text("Retry no ED_OK.");
        goto LAB_00508617;
    }
    if (*(unsigned char *)((char *)packet_buffer + 0x1) != kind) {
        log_network_text("Retry incorrect message reply value.");
        goto LAB_0050873d;
    }
    serial_send_is_running = 0;
    switch (outgoing_packet_kind[0]) {
    case 1:
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        if (outgoing_packet_kind[0] == 4) {
            wait_for_network(0x7d0);
            serial_transfer_wanted = 1;
            send_file_over_serial();
        }
        if (network.packet_handler != 0) {
            report = *(struct packet_header *)(outgoing_packet + 5);
            report.value = report.type;
            report.type = MSG_PACKET_SENT;
            report.mark = 1;
            if (network.player == 0) {
                report.player = 1;
            }
            else {
                report.player = 0;
            }
            network.packet_handler(&report, (int)(outgoing_packet + 5));
        }
        break;
    }
    return 1;
}
