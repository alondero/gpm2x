/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00412f40.

#define WIN32_LEAN_AND_MEAN
#define _ltoa _ltoa_hidden
#define atol atol_hidden
#include <windows.h>
#undef _ltoa
#undef atol

extern int unused_0;
extern int input_dialog_proc;
extern unsigned char grouped_text;
extern unsigned int main_window;
extern int app_instance;
unsigned int ask_amount_dialog();
int _ltoa();
int atol();

int ask_amount(long amount, int lowest, int highest)
{
    long result;

    _ltoa(amount, &grouped_text, 10);
    input_dialog_proc = (void *)ask_amount_dialog;
    DialogBoxParamA(app_instance, "EditAmount", main_window, input_dialog_proc, 0);
    result = atol(&grouped_text);
    if (lowest < result) {
        return lowest;
    }
    else {
        if (result < highest) {
            return highest;
        }
    }
    return result;
}
