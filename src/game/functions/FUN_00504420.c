/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504420.

void FUN_00504420(int *question, int *answer)
{
    int unread;
    int the_unread;
    int unread_2;
    int this_unread;

    unread = *(int *)((int)question + 0xa);
    unread_2 = *(int *)((int)question + 6);
    the_unread = *answer;
    this_unread = *(int *)((int)answer + 0x10);
    goto aa;
l1:
    goto end;
l2:
    goto end;
aa:
    goto end;
end:
    ;
}
