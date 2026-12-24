/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b26f0.

#define WIN32_LEAN_AND_MEAN
#define _unlink _unlink_hidden
#include <windows.h>
#undef _unlink

extern unsigned char file_input_buffer;
extern unsigned char file_output_buffer;
int compress_block(void);
int _unlink();

unsigned int compress_file(LPCSTR name, LPCSTR other_name)
{
    unsigned short size_word_2[2];
    unsigned int compressed_size_2;
    HFILE the_input;
    int this_failed;
    HFILE output_2;
    UINT the_read_count;
    UINT the_write_count;
    CHAR the_end_marker[4];
    CHAR this_start_marker[4];

    the_end_marker[0] = 'Z';
    this_start_marker[0] = 'X';
    this_failed = 0;
    the_input = _lopen(name, 0x10);
    output_2 = _lcreat(other_name, 0);
    if ((the_input == -1) || (output_2 == -1)) {
        _lclose(output_2);
        _lclose(the_input);
        return 0;
    }
    the_read_count = 0;
    do {
        the_read_count = _lread(the_input, &file_input_buffer, 50000);
        compressed_size_2 = compress_block();
        if (50000 < compressed_size_2) {
            compressed_size_2 = 50000;
        }
        the_write_count = _lwrite(output_2, this_start_marker, 1);
        if ((the_write_count == 0xffffffff) || (the_write_count == 0)) {
            this_failed = 1;
        }
        else {
            size_word_2[0] = (unsigned short)compressed_size_2;
            the_write_count = _lwrite(output_2, (LPCCH)size_word_2, 2);
            if ((the_write_count == 0xffffffff) || (the_write_count == 0)) {
                this_failed = 1;
            }
            else {
                the_write_count = _lwrite(output_2, &file_output_buffer, compressed_size_2);
                if ((the_write_count == 0xffffffff) || (the_write_count == 0)) {
                    this_failed = 1;
                }
            }
        }
    } while ((the_read_count == 50000) && (this_failed == 0));
    if (this_failed == 0) {
        _lwrite(output_2, the_end_marker, 1);
    }
    _lclose(output_2);
    _lclose(the_input);
    if (this_failed != 0) {
        _unlink(other_name);
        return 0;
    }
    return 1;
}
