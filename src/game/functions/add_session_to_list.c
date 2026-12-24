/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538da0.

struct Fun00538da0Copy {
    int words[4];
};

int malloc();
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

int __stdcall add_session_to_list(int *object, int unused, int flags, int window)
{
    int copy;
    int result;
    int target;

    target = window;
    if (flags & 1) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    copy = malloc(0x10);
    if (copy == 0) {
        return 0;
    }
    *(struct Fun00538da0Copy *)copy = *(struct Fun00538da0Copy *)((int)object + 8);
    result = SendMessageA(target, 0x180, 0, object[12]);
    SendMessageA(target, 0x19a, result, copy);
    return 1;
}
