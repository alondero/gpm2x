/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5ca0.

extern int scratch_buffer;
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void fill_track_fields(int dialog, int index)
{
    int the_list;
    char the_text[100];
    short *base_3;
    int this_control;

    base_3 = (short *)scratch_buffer;
    the_list = GetDlgItem(dialog, 0x3fe);
    SendMessageA(the_list, 0x186, base_3[index * 74 + 10], 0);

    this_control = GetDlgItem(dialog, 0x3e8);
    SendMessageA(this_control, 0xc, 0, (int)base_3 + index * 0x94);

    sprintf(the_text, "%d", base_3[index * 74 + 12]);
    this_control = GetDlgItem(dialog, 0x3f7);
    SendMessageA(this_control, 0xc, 0, (int)the_text);

    sprintf(the_text, "%d", base_3[index * 74 + 13]);
    this_control = GetDlgItem(dialog, 0x3f8);
    SendMessageA(this_control, 0xc, 0, (int)the_text);

    sprintf(the_text, "%d", base_3[index * 74 + 14]);
    this_control = GetDlgItem(dialog, 0x3f9);
    SendMessageA(this_control, 0xc, 0, (int)the_text);

    this_control = GetDlgItem(dialog, 0x3f3);
    SendMessageA(this_control, 0xc, 0, (int)base_3 + index * 0x94 + 0x1e);

    this_control = GetDlgItem(dialog, 0x3f4);
    SendMessageA(this_control, 0xc, 0, (int)base_3 + index * 0x94 + 0x32);

    this_control = GetDlgItem(dialog, 0x3f5);
    SendMessageA(this_control, 0xc, 0, (int)base_3 + index * 0x94 + 0x46);

    this_control = GetDlgItem(dialog, 0x3f6);
    SendMessageA(this_control, 0xc, 0, (int)the_text);

    this_control = GetDlgItem(dialog, 0x3ff);
    SendMessageA(this_control, 0xc, 0, (int)the_text);
}
