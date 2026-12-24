/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a6450.

int memchr();
int sprintf();
int strcpy();
int strlen();

void format_money(char currency, char *text, char *prefix, unsigned int amount)
{
    unsigned char zero_2;
    unsigned char this_count;
    unsigned char len_6;
    char digits[20];
    void *this_scan;

    this_scan = memchr(digits, 0, 100);
    zero_2 = 0;
    sprintf(digits, "%ld", amount);
    len_6 = (unsigned char)strlen(digits);
    this_count = (unsigned char)((len_6 - 1) / 3);
    if (0 < this_count) {
        digits[(unsigned int)(len_6) + (unsigned int)this_count] = 0;
        while (0 < this_count) {
            len_6--;
            digits[(unsigned int)(len_6) + (unsigned int)this_count] = digits[len_6];
            len_6--;
            digits[(unsigned int)(len_6) + (unsigned int)this_count] = digits[len_6];
            len_6--;
            digits[(unsigned int)(len_6) + (unsigned int)this_count] = digits[len_6];
            this_count--;
            digits[(unsigned int)(len_6) + (unsigned int)this_count] = ',';
        }
    }
    if (*prefix == '~') {
        strcpy(text, digits);
    }
    else {
        sprintf(text, "%s%c%s", prefix, (int)currency, digits);
    }
}
