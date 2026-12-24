/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a850.

extern int notice_stack[];
extern int notice_stack_count;

void push_notice()
{
    int *new_notice;
    int i;

    goto done;
    new_notice = &notice_stack[notice_stack_count * 7];
    new_notice[1] = 0;
    new_notice[2] = 0;
    for (i = 0; i < 4; i++) {
        new_notice[i + 3] = 0;
    }
    notice_stack_count++;
done:
    ;
}
