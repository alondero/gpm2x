/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a3d0.

#include "network_state.h"
#include "packet.h"
#include "message_type.h"
#include "race_action.h"

extern int packet_count;
extern unsigned char stored_packets[];
int sprintf();
int memmove();
void cull_dde_packets();
void log_network_text();
int packet_must_be_kept();

void cull_packets(void)
{
    int type_8;
    char after_8[52];
    unsigned char *record_8;
    char before_2[100];
    struct packet_header *the_ptr5;
    int the_remaining;
    struct packet_header *the_ptr17;
    int i;

    if (network.mode != 0) {
        if (network.mode == 2) {
            cull_dde_packets();
        }
        goto continuation;
    }
    goto done;
continuation:
    sprintf(before_2, "$s B4 cull=%d", packet_count);
    log_network_text(before_2);
    the_remaining = packet_count * 0x7f;
    record_8 = stored_packets;
    for (i = 0; i < packet_count; i++) {
        type_8 = record_8[4];
        the_ptr5 = (struct packet_header *)(record_8 + 5);
        the_ptr17 = (struct packet_header *)(record_8 + 0x17);
        if (type_8 == 2) {
            if (packet_must_be_kept(the_ptr5->type) == 0) {
                if (the_ptr5->type != MSG_CAR_ACTION || the_ptr17->type != ACTION_WEATHER) {
                    goto delete;
                }
            }
            record_8 += 127;
            goto loopend;
        }
    delete:
        memmove(record_8, record_8 + 0x7f, the_remaining - 0x7f);
        packet_count--;
        if (packet_count < 0) {
            packet_count = 0;
        }
    loopend:
        the_remaining -= 0x7f;
    }
    sprintf(after_8, "$s after cull=%d", packet_count);
    log_network_text(after_8);
done:
    ;
}
