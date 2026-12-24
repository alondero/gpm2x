/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538510.

struct Fun00538510Vtbl {
    int unused[26];
    int (__stdcall *send)(void *, int, int, int, char *, int);
};

struct Fun00538510Object {
    struct Fun00538510Vtbl *vtbl;
};

extern struct Fun00538510Object *network_game;
void no_action();
__declspec(dllimport) void __stdcall Sleep(int);

int send_direct_play(int a, int b, int c, char *packet, int size)
{
    int the_result;
    int this_retries;

    the_result = 0x80004005;
    this_retries = 10;
    if ((unsigned char)packet[0] == 3) {
        no_action("Sending '3'");
        the_result++;
    }
    if (network_game != 0) {
        while (the_result < 0 && this_retries != 0) {
            the_result = network_game->vtbl->send(network_game, a, b, c, packet, size);
            this_retries--;
            if (the_result < 0) {
                no_action("Send failed - dplay:365");
                Sleep(0xc8);
            }
        }
    }
    return the_result;
}
