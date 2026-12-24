/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2f80.

extern char speech_failed;
extern char speech_file_name[];
extern int speech_header;
extern char speech_wave[];
extern char mixer_wave[];
extern int speech_length;
extern int speech_time;
extern int speech_data_length;
extern char append_speech();
extern int set_speech_path();
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strchr();
extern int strcpy();

char load_speech(int tune, char *text, int number)
{
    unsigned char *mixer_wave_2;
    char *found;
    char text_5[252];
    char text_6[228];
    int flag_n;
    int this_text;
    int n;
    unsigned char *this_speech_wave;
    unsigned int sample;
    int this_file;

    strcpy((int)text_5, text);
    strcpy((int)text_6, text);
    found = (char *)strchr((int)text_6, 0x21);
    if (found != 0) {
        *found = 0;
        this_text = found + 1;
    }
    set_speech_path((int)text_6);
    this_file = _lopen((int)speech_file_name, 0);
    if (this_file == -1) {
        return 0;
    }
    _hread(this_file, (int)speech_wave, 0x38);
    speech_header = (int)speech_wave;
    speech_data_length = *(int *)(speech_header + 0x2c);
    speech_failed = 0;
    if (speech_data_length > 0x27100 || speech_data_length < 1) {
        speech_failed = 1;
        speech_data_length = *(int *)(speech_header + 0x28);
    }
    speech_length = *(int *)(speech_header + 4);
    if (speech_data_length > 0x27100 || speech_data_length < 1) {
        _lclose(this_file);
        return 0;
    }
    _hread(this_file, (int)(speech_wave + 0x38), speech_data_length);
    _lclose(this_file);
    if (this_text != 0) {
        flag_n = 0;
        while (flag_n == 0) {
            text = (char *)strchr(this_text, 0x21);
            if (text != 0 && *text != 0) {
                strcpy((int)text_6, this_text);
                found = (char *)strchr((int)text_6, 0x21);
                if (found != 0) {
                    *found = 0;
                }
                this_text = found + 1;
                set_speech_path((int)text_6);
                if ((char)append_speech(tune, (int)speech_file_name, number) == 0) {
                    return 0;
                }
            }
            else {
                flag_n = 1;
            }
        }
    }
    if (speech_length > 0x27100 || speech_length < 1) {
        return 0;
    }
    this_speech_wave = (unsigned char *)speech_wave;
    this_speech_wave += 56;
    mixer_wave_2 = (unsigned char *)mixer_wave;
    for (n = 0; n < speech_length; n++) {
        sample = ((&*mixer_wave_2)[0]) + *this_speech_wave;
        *(unsigned int *)&sample >>= 1;
        *this_speech_wave = (char)sample;
        this_speech_wave++;
        mixer_wave_2++;
    }
    append_speech(tune, "fade.wav", number);
    speech_time = (unsigned int)((speech_length - 0x38) * 0xa) / 0x2b11;
    return 1;
}
