/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e0b10.

extern unsigned char advice_number;
extern int draw_text_file();
extern int strcpy();

void draw_advice_panel(void)
{
    char this_text[24];
    int x;
    int y;

    switch (advice_number) {
    case 0x24:
        strcpy((int)this_text, "helpins.pcx");
        break;
    case 0x1b:
        strcpy((int)this_text, "helpsec.pcx");
        break;
    case 0x15:
    case 0x1c:
    case 0x20:
    case 0x22:
    case 0x25:
        strcpy((int)this_text, "helpcomm.pcx");
        break;
    case 0x17:
    case 0x1d:
    case 0x21:
    case 0x27:
    case 0x28:
    case 0x29:
        strcpy((int)this_text, "helpdesi.pcx");
        break;
    case 0x14:
        strcpy((int)this_text, "helpdriv.pcx");
        break;
    default:
        strcpy((int)this_text, "helpengi.pcx");
        break;
    }
    x = 0xa1;
    y = 0x24;
    x = 0xf;
    switch (advice_number) {
    case 0x28:
        draw_text_file("NEWCAR.TXT", x, y, 0, 0xdc);
        return;
    case 0x26:
    case 0x27:
        draw_text_file("", x, y, 0, 0xdc);
        return;
    case 0x15:
        draw_text_file("BANK.TXT", x, y, 0, 0xdc);
        return;
    case 0x24:
        draw_text_file("INSURANC.TXT", x, y, 0, 0xdc);
        return;
    case 0x23:
        draw_text_file("ACQUIRE.TXT", x, y, 0, 0xdc);
        return;
    case 0x22:
        draw_text_file("OFERDEAL.TXT", x, y, 0, 0xdc);
        return;
    case 0x21:
        draw_text_file("RANDD.TXT", x, y, 0, 0xdc);
        return;
    case 0x25:
        draw_text_file("SPONSORS.TXT", x, y, 0, 0xdc);
        return;
    case 0x1f:
        draw_text_file("FUEL.TXT", x, y, 0, 0xdc);
        return;
    case 0x19:
        draw_text_file("TYRE.TXT", x, y, 0, 0xdc);
        return;
    case 0x1a:
        draw_text_file("SPARES.TXT", x, y, 0, 0xdc);
        return;
    case 0x1b:
        draw_text_file("SECURITY.TXT", x, y, 0, 0xdc);
        return;
    case 0x1c:
        draw_text_file("MERCHAN.TXT", x, y, 0, 0xdc);
        return;
    case 0x1d:
        draw_text_file("FACILITY.TXT", x, y, 0, 0xdc);
        return;
    case 0x1e:
        draw_text_file("ENGINE.TXT", x, y, 0, 0xdc);
        return;
    case 0x29:
        draw_text_file("MANUFACT.TXT", x, y, 0, 0xdc);
        return;
    case 0x16:
        draw_text_file("CARINT.TXT", x, y, 0, 0xdc);
        return;
    case 0x20:
        draw_text_file("SPONS.TXT", x, y, 0, 0xdc);
        return;
    case 0x17:
        draw_text_file("CAREXT.TXT", x, y, 0, 0xdc);
        return;
    case 0x14:
        draw_text_file("TESTT.TXT", x, y, 0, 0xdc);
        return;
    default:
        draw_text_file("DRAID.TXT", x, y, 0, 0xdc);
        return;
    }
}
