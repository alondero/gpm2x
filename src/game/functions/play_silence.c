/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3f60.

int play_sound_file();

int play_silence()
{
    return play_sound_file("null.wav", 0);
}
