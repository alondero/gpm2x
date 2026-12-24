/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char speech_failed;
extern int speech_header;
extern char speech_wave;
extern int appended_speech;
extern int speech_length;
extern int speech_data_length;

char append_speech(unsigned int tune, LPCSTR name)
{
    HFILE hFile;

    if ((0x27100 < speech_length) || (speech_length < 1)) {
        return 0;
    }
    hFile = _lopen(name, 0);
    if (hFile == -1) {
        return 0;
    }
    _hread(hFile, &speech_wave + speech_length, 0x38);
    appended_speech = &speech_wave + speech_length;
    speech_data_length = *(int *)(appended_speech + 0x2c);
    if ((160000 < speech_data_length) || (speech_data_length < 1)) {
        speech_data_length = *(int *)(appended_speech + 0x28);
    }
    if ((0x27100 < speech_data_length) || (speech_data_length < 1)) {
        _lclose(hFile);
        return 0;
    }
    if (speech_failed == 0) {
        *(int *)(speech_header + 4) = *(int *)(speech_header + 4) + speech_data_length;
        *(int *)(speech_header + 0x2c) = *(int *)(speech_header + 0x2c) + speech_data_length;
        *(int *)(speech_header + 0x34) = *(int *)(speech_header + 0x34) + speech_data_length;
    }
    else {
        *(int *)(speech_header + 0x28) = *(int *)(speech_header + 0x28) + speech_data_length;
    }
    _hread(hFile, &speech_wave + speech_length, speech_data_length);
    _lclose(hFile);
    speech_length = speech_length + speech_data_length;
    return 1;
}
