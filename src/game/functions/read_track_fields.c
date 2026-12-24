/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d59a0.

extern int scratch_buffer;
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
int atoi(char *);

void read_track_fields(int dialog, int index)
{
    char *base_3;
    int this_control;
    int length_2;
    char the_text[100];
    int the_list;

    base_3 = (char *)scratch_buffer;
    this_control = GetDlgItem(dialog, 0x3e8);
    length_2 = SendMessageA(this_control, 0xc4, 0, base_3 + index * 0x94);
    base_3[index * 148 + length_2] = 0;
    the_list = GetDlgItem(dialog, 0x3fe);
    *(short *)&base_3[index * 148 + 20] = SendMessageA(the_list, 0x188, 0, 0);

    this_control = GetDlgItem(dialog, 0x3f7);
    length_2 = SendMessageA(this_control, 0xc4, 0, (int)the_text);
    the_text[length_2] = 0;
    *(short *)&base_3[index * 148 + 24] = atoi(the_text);

    this_control = GetDlgItem(dialog, 0x3f8);
    length_2 = SendMessageA(this_control, 0xc4, 0, (int)the_text);
    the_text[length_2] = 0;
    *(short *)&base_3[index * 148 + 26] = atoi(the_text);

    this_control = GetDlgItem(dialog, 0x3f9);
    length_2 = SendMessageA(this_control, 0xc4, 0, (int)the_text);
    the_text[length_2] = 0;
    *(short *)&base_3[index * 148 + 28] = atoi(the_text);

    this_control = GetDlgItem(dialog, 0x3f3);
    length_2 = SendMessageA(this_control, 0xc4, 0, base_3 + index * 0x94 + 0x1e);
    base_3[index * 148 + length_2 + 30] = 0;

    this_control = GetDlgItem(dialog, 0x3f4);
    length_2 = SendMessageA(this_control, 0xc4, 0, base_3 + index * 0x94 + 0x32);
    base_3[index * 148 + length_2 + 50] = 0;

    this_control = GetDlgItem(dialog, 0x3f5);
    length_2 = SendMessageA(this_control, 0xc4, 0, base_3 + index * 0x94 + 0x46);
    base_3[index * 148 + length_2 + 70] = 0;

    this_control = GetDlgItem(dialog, 0x3f6);
    length_2 = SendMessageA(this_control, 0xc4, 0, (int)the_text);
    the_text[length_2] = 0;

    this_control = GetDlgItem(dialog, 0x3ff);
    length_2 = SendMessageA(this_control, 0xc4, 0, (int)the_text);
    the_text[length_2] = 0;
}
