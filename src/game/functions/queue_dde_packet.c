/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535510.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef void *HDDEDATA;

extern int dde_queue[];
extern int dde_queue_type[];
extern int dde_queue_machine[];
extern int dde_queue_data[];
extern int dde_queue_size[];
extern unsigned char race_speed;
extern unsigned char session_type;
extern int dde_queue_length;
int update_race_panel(unsigned int mask, unsigned int now);
int replace_dde_packet(int machine, int type, int data, int size);
void cull_dde_packets(void);
int make_dde_data(int machine);

void queue_dde_packet(int machine, char *data, int size)
{
    char *packet;

    packet = data + 1;
    switch(*(int *)(packet + 2)) {
    case 0x3b:
    case 0x43:
    case 0x4c:
    case 0x52:
    case 0x8a:
    case 0xfe:
        if (replace_dde_packet(machine, *(int *)(packet + 2), (int)data, size) != 0) {
            return;
        }
        break;
    }
LAB_00535666:
    dde_queue_size[dde_queue_length] = size;
    dde_queue_data[dde_queue_length] = (int)data;
    dde_queue_machine[dde_queue_length] = machine;
    dde_queue_type[dde_queue_length] = *(int *)(packet + 2);
    dde_queue[dde_queue_length] = make_dde_data(dde_queue_length);
    if (dde_queue[dde_queue_length] != 0) {
        dde_queue_length = dde_queue_length + 1;
        if (dde_queue_length >= 1000) {
            dde_queue_length = dde_queue_length - 1;
        }
        if (0x19 < dde_queue_length) {
            cull_dde_packets();
            if (session_type != 0) {
                race_speed = 8;
                update_race_panel(0x20, 1);
            }
        }
    }
    else {
        cull_dde_packets();
        if (session_type != 0) {
            race_speed = 8;
            update_race_panel(0x20, 1);
        }
    }
}
