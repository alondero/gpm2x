/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005093a0.

void add_packet_byte(char);

void add_packet_bytes(unsigned int size, char *data)
{
    int i;

    for (i = 0; i < size; i = i + 1) {
        add_packet_byte(*data);
        data = data + 1;
    }
}
