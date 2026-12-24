/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531720.

int memcpy();

unsigned char *write_car_setup_bytes(unsigned char *car, unsigned char *buffer)
{
    *buffer++ = car[0x5e];
    *buffer++ = car[0x5f];
    *buffer++ = car[0x60];
    *buffer++ = car[0x61];
    *buffer++ = car[0x511];
    *buffer++ = car[0x510];
    *buffer++ = car[0x16];
    *buffer++ = car[0x6e];
    *buffer++ = car[0x70];
    *buffer++ = car[0x72];
    *buffer++ = car[0x64];
    *buffer++ = (*(short *)(car + 0x64) & 0xff00) >> 8;
    *buffer++ = car[0x7e];
    *buffer++ = car[0x1e];
    *buffer++ = car[0x514];
    *buffer++ = car[0x5a1];
    memcpy(buffer, car + 0x517, 0x18);
    buffer += 0x18;
    return buffer;
}
