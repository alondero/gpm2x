/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00536f80.

extern int packet_topic;
extern int teams_topic;
extern int dde_conversation;
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int __stdcall DdeDisconnect(int);
__declspec(dllimport) int __stdcall EndDialog(int handle, int result);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);
int allocate();
void poke_packet();
void release();

int __stdcall send_to_master_dialog(int dialog, int message, int wparam, int lparam)
{
    int len;
    int ptr;

    switch (message) {
    case 0x111:
        switch (wparam) {
        case 0x3ef:
            DdeClientTransaction(0, 0, dde_conversation, packet_topic, 1, 0x8040, -1, 0);
            DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8040, -1, 0);
            DdeDisconnect(dde_conversation);
            EndDialog(dialog, 0);
            return 1;
        case 0x3ec:
            len = SendDlgItemMessageA(dialog, 0x3ed, 0xe, 0, 0) + 1;
            if (allocate(&ptr, len) == 0) {
                SendDlgItemMessageA(dialog, 0x3ed, 0xd, len, ptr);
                poke_packet(0, ptr, len);
                release(&ptr);
            }
            return 1;
        case 2:
            EndDialog(dialog, 0);
            return 1;
        }
        break;
    }
    return 0;
}
