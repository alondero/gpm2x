/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2a00.

extern unsigned char file_input_buffer[];
extern char packed_block[];
extern char file_output_buffer[];

int expand_block(void)
{
    int this_count;
    int count;
    int i;
    int run;

    i = 0;
    this_count = 0;
    run = 0;
    count = 0;
    while ((unsigned int)count < 0xc350) {
        if (file_input_buffer[this_count] > 0x7e) {
            for (i = 0; (unsigned int)(file_input_buffer[this_count] - 0x7f & 0xffff) > i; i++) {
                file_output_buffer[count] = packed_block[this_count];
                count++;
            }
            this_count++;
            this_count++;
        }
        else {
            run = file_input_buffer[this_count];
            this_count++;
            for (i = 0; (unsigned int)run > i; i++) {
                file_output_buffer[count] = file_input_buffer[this_count];
                this_count++;
                count++;
            }
        }
    }
    return count;
}
