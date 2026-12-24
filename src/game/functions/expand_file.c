/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b28a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char file_input_buffer;
extern unsigned char file_output_buffer;
unsigned int expand_block(void);

unsigned int expand_file(LPCSTR name, LPCSTR other_name)
{
    unsigned short buffer_9;
    UINT size_a;
    int the_file;
    unsigned short amount_read;
    unsigned char this_unread_mark;
    int total;
    char the_buffer[4];
    HFILE file_2;

    total = 0;
    this_unread_mark = 0x5a;
    the_buffer[0] = 'X';
    the_file = _lopen(name, 0x10);
    file_2 = _lcreat(other_name, 0);
    if ((the_file == -1) || (file_2 == -1)) {
        _lclose(file_2);
        _lclose(the_file);
        return 0;
    }
    {
        do {
            _lread(the_file, the_buffer, 1);
            if (the_buffer[0] == 'Z') {
                break;
            }
            else if (the_buffer[0] == 'X') {
                _lread(the_file, &buffer_9, 2);
                amount_read = _lread(the_file, &file_input_buffer, buffer_9);
                size_a = expand_block();
                if (50000 < (int)size_a) {
                    size_a = 50000;
                }
                _lwrite(file_2, &file_output_buffer, size_a);
                total = size_a + total;
            }
            else {
                _lclose(file_2);
                _lclose(the_file);
                return 1;
            }
        } while (buffer_9 == amount_read);
        _lclose(file_2);
        _lclose(the_file);
        return 1;
    }
}
