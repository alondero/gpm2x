/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f36f0.

extern unsigned int supplier_kind;
extern unsigned char panel_text;
extern int panel_control;
int draw_panel_control(int control, int flags);
int close_panel(int flags);
int draw_approximate_price(unsigned int redraw);
int agree_tyre_contract(void);
int agree_fuel_contract(void);
int agree_spares_contract(void);
int agree_security_contract(void);
int atoi();
int sprintf();

void supplier_offer_panel_action(void)
{
    int entered;

    switch(panel_control) {
    case 0:
        close_panel(0);
        break;
    case 1:
        switch(supplier_kind) {
        case 1:
            agree_tyre_contract();
            break;
        case 2:
            agree_fuel_contract();
            break;
        case 3:
            agree_spares_contract();
            break;
        case 4:
            agree_security_contract();
            break;
        }
        break;
    case 2:
        entered = atoi(&panel_text + 0xc8);
        if (entered < 100) {
            sprintf(&panel_text + 0xc8, "%d", entered + 1);
            draw_panel_control(4, 0);
            draw_approximate_price(1);
        }
        break;
    case 3:
        entered = atoi(&panel_text + 0xc8);
        if (1 < entered) {
            sprintf(&panel_text + 0xc8, "%d", entered - 1);
            draw_panel_control(4, 0);
            draw_approximate_price(1);
        }
        break;
    case 4:
        entered = atoi(&panel_text + 0xc8);
        entered = (entered < 100 ? entered : 100) > 1 ? (entered < 100 ? entered : 100) : 1;
        sprintf(&panel_text + 0xc8, "%d", entered);
        draw_panel_control(4, 0);
        draw_approximate_price(1);
        break;
    }
}
