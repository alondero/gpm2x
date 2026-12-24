/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508130.


#include "network_state.h"
#include "serial_link.h"

int read_serial_port(int port, int buffer, int size)
{
    struct serial_link *this_link_app;
    int result;
    this_link_app = (struct serial_link *)network.app;
    if (this_link_app == 0) {
        return 0;
    }
    this_link_app->port->read(this_link_app->port, (char *)buffer, size);
    result = this_link_app->port->count;
    if (this_link_app->port->status < 0) {
        result = result * -1;
    }
    return result;
}
