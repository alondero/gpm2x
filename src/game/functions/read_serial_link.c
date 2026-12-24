/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508950.

#include "packet.h"
#include "network_state.h"
#include "text.h"
#include "message_type.h"
#include "serial_link.h"

extern char serial_input[];
extern int ticks_without_baton;
extern int write_link_packet();
extern char has_baton;
extern int memcpy();
extern char packet_buffer[];
extern int batons_received;
extern int link_is_blocked;
extern char packet_reply[];
extern int app_instance;
extern int close_notice();
extern int log_network_text();
extern int connection_check_ticks;
extern int connecting_ticks;
extern char difficulty_choice;
extern int receive_file_over_serial();
extern int send_stored_packets();
extern int send_packet();
struct block_32 { char bytes[32]; };
extern int link_event();
extern char text_buffer[];
extern char incoming_packet[];
extern char incoming_packet_data[];
extern char app_title[];
extern int main_window;
extern char file_being_sent[];
extern int show_message();
extern char incoming_blocks[];
extern int __fastcall read_serial_buffer(struct serial_port *, int, int, int);
extern int __fastcall write_serial_buffer(struct serial_port *, int, int, int);
extern int __fastcall block_checksum(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int set_baton_times();

void read_serial_link(void)
{
    struct packet_header the_fast_header;
    int try_count;
    struct {
        char player;
        char difficulty_choice;
        char pad_1[2];
    } this_packet;
    int the_size_read;
    int own_checksum;
    int the_block_number;
    int this_size;
    int kind_byte;
    int the_checksum_sent;
    int i;
    int this_second_byte;
    struct serial_port *this_port;
    int received;

    this_port = ((struct serial_link *)network.app)->port;
    own_checksum = 0;
    the_checksum_sent = 0;
    this_second_byte = 0;
    this_size = 0;
    try_count = 0;
    do {
        this_port->write_byte(this_port, 0x83);
        received = read_serial_buffer(this_port, (int)serial_input, 5, 0xc8);
    } while (*(unsigned char *)serial_input == 0xab && ++try_count < 0xa);
LAB_005089ce:
    ;
    if (received != 0) {
        log_network_text("Didn't read 5 bytes for header.");
        the_size_read = 0;
        try_count = 0;
        do {
            memcpy((int)(packet_buffer + the_size_read), (int)serial_input, this_port->count);
            the_size_read = (int)(this_port->count + the_size_read);
            if (the_size_read < 5) {
                received = read_serial_buffer(this_port, (int)serial_input, 5 - the_size_read, 0xc8);
            }
        } while (the_size_read < 5 && ++try_count < 0xa);
    LAB_00508a5b:
        ;
        if (the_size_read != 5) {
            log_network_text("Could not read 5 byte with retries, exiting...");
            return;
        }
    }
    else {
        memcpy((int)packet_buffer, (int)serial_input, 5);
    }
    if (this_port->count > 0) {
        this_size = *(char *)packet_buffer;
        the_checksum_sent = *(unsigned char *)((char *)packet_buffer + 0x1);
        this_second_byte = *(unsigned char *)((char *)packet_buffer + 0x2);
        kind_byte = packet_buffer[3];
        the_block_number = packet_buffer[4];
        if (this_size > 5) {
            this_size -= 5;
        }
        if ((unsigned int)this_size > 0x500) {
        }
        else {
            received = read_serial_buffer(this_port, (int)serial_input, this_size, 0xc8);
            if (received != 0) {
                log_network_text("Didn't read size bytes in body.");
                the_size_read = 0;
                try_count = 0;
                do {
                    memcpy((int)(packet_buffer + the_size_read), (int)serial_input, this_port->count);
                    the_size_read = (int)(this_port->count + the_size_read);
                    if (the_size_read < this_size) {
                        received = read_serial_buffer(this_port, (int)serial_input, this_size - the_size_read, 0xc8);
                    }
                } while (the_size_read < this_size && ++try_count < 0xa);
            LAB_00508b97:
                ;
                if (this_size != the_size_read) {
                    log_network_text("Could not read the msg body with retries, exiting...");
                    return;
                }
            }
            else {
                memcpy((int)packet_buffer, (int)serial_input, this_size);
            }
            if (this_port->count > 0) {
                packet_buffer[this_port->count] = 0;
            }
            the_checksum_sent <<= 8;
            this_second_byte &= 0xff;
            the_checksum_sent += this_second_byte;
            *(char *)incoming_packet = this_size + 5;
            incoming_packet[1] = 0;
            incoming_packet[2] = 0;
            incoming_packet[3] = (char)kind_byte;
            incoming_packet[4] = (char)the_block_number;
            if (this_size < 1) {
                *(char *)packet_reply = 0xa1;
                write_serial_buffer(this_port, (int)packet_reply, 2, 0xc8);
                log_network_text("Error in Size.");
            }
            else {
                for (i = 0; i < this_size; i++) {
                    incoming_packet_data[i] = packet_buffer[i];
                }
                own_checksum = block_checksum(this_size + 5, 0, (int)incoming_packet) & 0xffff;
                if (the_checksum_sent != own_checksum) {
                    *(char *)packet_reply = 0xa1;
                    write_serial_buffer(this_port, (int)packet_reply, 2, 0xc8);
                    log_network_text("Error in Send.");
                }
                else {
                    *(char *)packet_reply = 0x97;
                    packet_reply[1] = (char)the_block_number;
                    write_serial_buffer(this_port, (int)packet_reply, 2, 0xc8);
                    switch (the_block_number) {
                    case 7:
                        if (network.player != 0) {
                            ticks_without_baton = 0;
                            has_baton = 1;
                            write_link_packet(1, 0);
                            return;
                        }
                    case 1:
                        log_network_text("Baton = YES");
                        ticks_without_baton = 0;
                        has_baton = 1;
                        if (batons_received > 0) {
                            batons_received++;
                            if (batons_received > 5 && connection_check_ticks == 0) {
                                batons_received = 0;
                                connecting_ticks = 0;
                                connection_check_ticks = 0;
                                close_notice();
                                show_message(main_window, load_text(0x3b63), app_title, 0);
                                link_is_blocked = 1;
                                set_baton_times(0x64, 0x64);
                                if (network.player != 0) {
                                    this_packet.player = (char)network.player;
                                    this_packet.difficulty_choice = difficulty_choice;
                                    send_packet(MSG_DIFFICULTY, 0, TO_HOST, 0, (int)&this_packet.player, 2);
                                }
                            }
                            else {
                                if (batons_received == 2 && network.player == 0) {
                                    write_link_packet(0xa, 0);
                                }
                            }
                        }
                        send_stored_packets();
                        return;
                    case 0xa:
                        if (network.player == 0) {
                            connection_check_ticks = 1;
                            return;
                        }
                        return;
                    case 4:
                        log_network_text("In M_ZMODEM_REC");
                        *(struct block_32 *)file_being_sent = *(struct block_32 *)((char *)&incoming_packet[1] + 4);
                        receive_file_over_serial();
                        return;
                    case 2:
                        link_event((int)(incoming_packet + 5), (int)(incoming_packet + 0x17));
                        return;
                    case 3:
                        if (kind_byte == 0x63) {
                            log_network_text("In M_SPLIT_MESSAGE_END");
                            link_event((int)incoming_blocks, (int)(incoming_blocks + 0x12));
                        }
                        else {
                            log_network_text("In M_SPLIT_MESSAGE");
                            memcpy((int)(incoming_blocks + kind_byte * 0x78), (int)(incoming_packet + 5), 0x78);
                        }
                        return;
                    case 5:
                    case 6:
                        if (this_size > 0x78) {
                            this_size = 0x78;
                        }
                        the_fast_header.type = *(unsigned char *)incoming_packet_data;
                        the_fast_header.size = this_size - 1;
                        network.packet_handler(&the_fast_header, (int)(incoming_packet + 6));
                        return;
                    }
                }
            }
        }
    }
}
