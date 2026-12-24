/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
typedef struct {
    char pad_0000[0x030c];
    short word_030c;
} Record522c70;

int clear_result_table(Record522c70 *record)
{
    record->word_030c = 0;
    return 1;
}
