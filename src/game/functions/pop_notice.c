/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050aac0.

extern int notice_stack[];
extern int notice_stack_count;

void pop_notice()
{
    char packet[20];

    goto done;
    if (notice_stack_count != 0) {
        *(int *)&packet[14] = notice_stack[(notice_stack_count - 1) * 7];
        *(int *)&packet[2] = 0xc;
        packet[0] = 1;
        notice_stack_count--;
    }
done:
    ;
}
