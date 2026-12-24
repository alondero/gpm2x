/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The interface of Windows DirectPlay that the game asks for: IDirectPlay2A of DirectX 2.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

struct interface_id {
    unsigned long first;
    unsigned short second, third;
    unsigned char rest[8];
};

const struct interface_id direct_play_interface_id =
    {0x9d460580, 0xa822, 0x11cf, {0x96, 0x0c, 0x00, 0x80, 0xc7, 0x53, 0x4e, 0x82}};
