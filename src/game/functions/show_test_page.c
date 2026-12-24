/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a090.

extern int page_choice_1;
extern int letter_y;
extern char staff_kind;
extern int test_letter;
int show_main_page(void);
int draw_page_background(char background);
int draw_staff_letter(int letter_number, unsigned int amount, unsigned int races);
int show_illegal_car_letter_page(int letter_number);
int draw_driver_letter(int letter_number, unsigned int amount, unsigned int races);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void show_test_page(void)
{
    switch(test_letter) {
    case 0:
        show_illegal_car_letter_page(0x48);
        break;
    case 1:
        show_illegal_car_letter_page(0x4a);
        break;
    case 2:
        show_illegal_car_letter_page(0x49);
        break;
    case 3:
        show_illegal_car_letter_page(0x47);
        break;
    default:
        if (test_letter < 0x11) {
            page_choice_1 = 4;
            draw_page_background(8);
            letter_y = 0x100;
            draw_driver_letter(test_letter - 4, 10000, 1, 500, 5000);
            show_area(0, 0, 0x280, 0x1cc);
        }
        else if (test_letter < 0x88) {
            page_choice_1 = 2;
            staff_kind = 6;
            draw_page_background(7);
            letter_y = 0x100;
            draw_staff_letter((int)(test_letter - 0x11) / 4, 10000, 1,
                500, 5000);
            show_area(0, 0, 0x280, 0x1cc);
        }
        else {
            show_main_page();
        }
        break;
    }
}
