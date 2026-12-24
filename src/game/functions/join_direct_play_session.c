/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538390.

struct Fun00538390Guid {
    int a;
    int b;
    int c;
    int d;
};

struct Fun00538390Query {
    int size;
    int unused;
    struct Fun00538390Guid first;
    struct Fun00538390Guid second;
    int rest[10];
};

struct Fun00538390Vtbl {
    int unused[24];
    int (__stdcall *method)(void *, struct Fun00538390Query *, int);
};

struct Fun00538390Object {
    struct Fun00538390Vtbl *vtbl;
};

extern struct Fun00538390Guid *game_identifier;
extern struct Fun00538390Object *network_game;
int memset();

int join_direct_play_session(struct Fun00538390Guid *first)
{
    int result_2;
    struct Fun00538390Query query;

    result_2 = 0x80004005;
    memset(&query, 0, 0x50);
    query.size = 0x50;
    if (first != 0) {
        query.first = *first;
    }
    if (game_identifier != 0) {
        query.second = *game_identifier;
    }
    if (network_game != 0) {
        result_2 = network_game->vtbl->method(network_game, &query, 1);
    }
    return result_2;
}
