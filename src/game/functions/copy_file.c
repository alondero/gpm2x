/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509fa0.

extern int _close();
extern int _eof();
extern int _errno();
extern int _filelength();
extern int _open();
extern int _read();
extern int _write();
extern int free();
extern int malloc();

int copy_file(int name, int text)
{
    int file_a;
    int size_9;
    int the_buffer;
    int file;

    size_9 = 0xff00;
    file = _open(name, 0x8000);
    if (file == -1) {
        return *(int *)(_errno());
    }
    file_a = _open(text, 0x8502, 0x180);
    if (*(int *)(_errno()) == 0x11) {
        file_a = _open(text, 0x8302, 0x180);
    }
    if (file_a == -1) {
        return *(int *)(_errno());
    }
    if ((unsigned int)_filelength(file) < size_9) {
        size_9 = _filelength(file);
    }
    the_buffer = malloc(size_9);
    if (the_buffer == 0) {
        size_9 = 0x2ee0;
        the_buffer = malloc(size_9);
        if (the_buffer == 0) {
            return 0xc;
        }
    }
    while (_eof(file) == 0) {
        size_9 = _read(file, the_buffer, size_9);
        if (size_9 == -1) {
            return *(int *)(_errno());
        }
        size_9 = _write(file_a, the_buffer, size_9);
        if (size_9 == -1) {
            return *(int *)(_errno());
        }
    }
    _close(file);
    _close(file_a);
    free(the_buffer);
    return 0;
}
