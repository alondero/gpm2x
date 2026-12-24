/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005080d0.

extern int unread_transfer_30;
extern int unread_transfer_40;
extern int shown_transfer_bytes;
extern int unread_transfer_38;
extern int unread_transfer_4c;
extern int unread_transfer_size;
extern int unread_transfer_5a;

void clear_shown_transfer()
{
    unread_transfer_30 = -1;
    unread_transfer_40 = -1;
    shown_transfer_bytes = -1;
    unread_transfer_38 = -1;
    unread_transfer_4c = -1;
    unread_transfer_size = -1;
    unread_transfer_5a = -1;
}
