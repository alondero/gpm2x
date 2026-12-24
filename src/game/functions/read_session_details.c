/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538260.

struct Fun00538260Vtbl {
    int unused[22];
    int (__stdcall *read)(void *, int, int *);
};

struct Fun00538260Object {
    struct Fun00538260Vtbl *vtbl;
};

extern int session_details;
extern struct Fun00538260Object *network_game;
int free();
int malloc();

int read_session_details()
{
    int the_size;
    int the_result;

    the_result = 0x80004005;
    if (session_details != 0) {
        free(session_details);
        session_details = 0;
    }
    if (network_game != 0) {
        the_result = network_game->vtbl->read(network_game, 0, &the_size);
        if (the_result == 0x8877001e) {
            session_details = malloc(the_size);
            if (session_details != 0) {
                the_result = network_game->vtbl->read(network_game, session_details, &the_size);
            } else {
                the_result = 0x8007000e;
            }
        }
    }
    return the_result;
}
