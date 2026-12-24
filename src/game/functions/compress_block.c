/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2b00.

extern int packed_run_length;
extern unsigned char file_input_buffer[];
extern unsigned char packed_block[];
extern unsigned char file_output_buffer[];

int compress_block(void)
{
    int this_count;
    int count;
    int state;
    int count_7;
    int byte;

    state = 0;
    count = 0;
    this_count = 0;
    count_7 = 0;
    byte = 0;
    count = 0;
    this_count = 0;
    packed_run_length = 0;
    while ((unsigned int)count < 0xc350) {
        switch (state) {
        case 0:
            if (packed_block[count] == file_input_buffer[count]) {
                state = 1;
                packed_run_length = 2;
                count_7 = this_count;
                byte = file_input_buffer[count];
                file_output_buffer[count_7] = 2;
                file_output_buffer[count_7 + 1] = (char)byte;
                this_count++;
                this_count++;
                count++;
                count++;
            }
            else {
                state = 2;
                packed_run_length = 3;
                count_7 = this_count;
                file_output_buffer[count_7] = 2;
                file_output_buffer[this_count + 1] = file_input_buffer[count];
                file_output_buffer[this_count + 2] = packed_block[count];
                this_count += 3;
                count++;
                count++;
            }
            break;
        case 2:
            if (file_output_buffer[this_count - 1] == file_input_buffer[count]) {
                (file_output_buffer[count_7])--;
                count--;
                this_count--;
                state = 0;
            }
            else {
                file_output_buffer[this_count] = file_input_buffer[count];
                this_count++;
                count++;
                (file_output_buffer[count_7])++;
                packed_run_length++;
                if (packed_run_length == 0x7f) {
                    state = 0;
                }
            }
            break;
        case 1:
            if (file_input_buffer[count] == byte) {
                (file_output_buffer[count_7])++;
                count++;
                packed_run_length++;
                if (packed_run_length == 0x7f) {
                    file_output_buffer[count_7] = file_output_buffer[count_7] + 0x7f;
                    state = 0;
                }
            }
            else {
                file_output_buffer[count_7] = file_output_buffer[count_7] + 0x7f;
                state = 0;
            }
            break;
        }
    }
    if (state == 1) {
        file_output_buffer[count_7] = file_output_buffer[count_7] + 0x7f;
    }
    this_count++;
    this_count++;
    return this_count;
}
