/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504c80.

int find_free_packet_place();

int free_packet_place()
{
    int result;

    result = find_free_packet_place();
    return result;
}
