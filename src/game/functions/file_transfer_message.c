/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507950.

extern unsigned char file_send_failures;
int write_link_packet();
int _stricmp();

void __fastcall file_transfer_message(char *message)
{
    int unread;

    unread = 0;
    if (_stricmp(message, "GetPad: timeout on ZPAD") == 0) {
        file_send_failures++;
        if (file_send_failures >= 3) {
            write_link_packet(4, 0);
        }
    }
}
