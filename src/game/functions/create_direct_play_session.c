/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538030.

extern int game_identifier;
extern int network_game;
int memset();

int create_direct_play_session(int session_name)
{
    struct copy16 {
        int data[4];
    };
    struct {
        int leading[6];
        struct copy16 guid;
        int rest[10];
        int result;
    } aa;
    aa.result = 0x80004005;
    memset(&aa, 0, 0x50);
    aa.leading[0] = 0x50;
    aa.leading[1] = 0x44;
    aa.rest[0] = 4;
    aa.rest[2] = session_name;
    if (game_identifier != 0) {
        aa.guid = *(struct copy16 *)game_identifier;
    }
    if (network_game != 0) {
        aa.result = (*(int (__stdcall **)(int, int *, int))(*(int *)network_game + 0x60))(network_game, &aa, 2);
    }
    return aa.result;
}
