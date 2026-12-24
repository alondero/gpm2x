/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508490.

extern signed char packet_is_being_sent;
extern unsigned char file_send_is_stored;
extern signed char has_baton;
extern int packet_count;

void log_network_text(char *lparam);
void store_packet(void);
char send_serial_packet(char kind);

char try_to_send(char command)
{
    char result;

    result = 0;
    if (packet_is_being_sent == 1) {
        log_network_text("Rejected Transmission - Timer in Use");
        store_packet();
        return 0;
    }
    packet_is_being_sent = 1;
    if (command == 4) {
        if (file_send_is_stored == 0) {
            store_packet();
            file_send_is_stored = 1;
            packet_is_being_sent = 0;
            return 0;
        }
    } else {
        if (command == 1 || command == 7) {
            goto process;
        }
        if (has_baton == 0 || packet_count != 0 || file_send_is_stored != 0) {
            store_packet();
            packet_is_being_sent = 0;
            return 0;
        }
    }
process:
    result = send_serial_packet(command);
    packet_is_being_sent = 0;
    return result;
}
