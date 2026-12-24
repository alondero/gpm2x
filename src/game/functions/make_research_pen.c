/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void make_research_pen(int step, int steps)
{
    int amount;
    amount = (int)(0x78 / (int)steps) * step;
    if (amount < 10) {
        CreatePen(0, 1, 0xd0d4f);
        return;
    }
    else if (amount < 0x14) {
        CreatePen(0, 1, 0x81c70);
        return;
    }
    else if (amount < 0x1e) {
        CreatePen(0, 1, 0x80f80);
        return;
    }
    else if (amount < 0x28) {
        CreatePen(0, 1, 0xd1c96);
        return;
    }
    else if (amount < 0x32) {
        CreatePen(0, 1, 0x81cb0);
        return;
    }
    else if (amount < 0x3c) {
        CreatePen(0, 1, 0x833b3);
        return;
    }
    else if (amount < 0x46) {
        CreatePen(0, 1, 0xd17cf);
        return;
    }
    else if (amount < 0x50) {
        CreatePen(0, 1, 0x830d4);
        return;
    }
    else if (amount < 0x5a) {
        CreatePen(0, 1, 0x1454f0);
        return;
    }
    else if (amount < 100) {
        CreatePen(0, 1, 0x3057fa);
        return;
    }
    else if (amount < 0x6e) {
        CreatePen(0, 1, 0x176bf2);
        return;
    }
    else {
        CreatePen(0, 1, 0x148ff2);
        return;
    }
}
