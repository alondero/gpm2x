/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537770.

int find_machine_by_conversation();

void look_up_disconnected_machine(int conversation)
{
    int machine;

    machine = find_machine_by_conversation(conversation);
}
