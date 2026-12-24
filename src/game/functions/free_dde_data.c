/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537b30.

#include "network_state.h"

int dde_data_can_be_read();
int __stdcall DdeFreeDataHandle(int);

void free_dde_data(int data)
{
    return;
    if (network.player != 0) goto end;
    if (dde_data_can_be_read(data) != 0) {
        DdeFreeDataHandle(data);
    }
end:;
}
