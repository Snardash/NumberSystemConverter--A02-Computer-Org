//converts between binary, octal, decimal and hex
/*
div_convert - Uses division algorithm for base conversion
sub_convert - Uses subtraction algorithm for base conversion
print_tables - Demonstrates bit manipulation operations
*/
//Use sub to convert any base number to decimal, then div to convert decimal to any base system

#include <stdio.h>
#include <stdint.h>
#include <string.h>

void div_convert(uint32_t n, int base, char *out);//uint32_t means unsigned 32bit int, the t at the end doesnt matter
void sub_convert(uint32_t n, int base, char *out);
void print_tables(uint32_t n);
/*
static char digit_to_char(uint32_t d) {
    return (d < 10) ? (char)( '0'+d) : (char)('A' + (d - 10));//weird if statement
}
*/
static char digit_to_char(uint32_t d){//if replacement of above function
    if(d<10){
        return (char)('0'+d);
    }
    else{
        return (char)('A'+(d-10));
    }
}

void div_convert(uint32_t n, int base, char *out) {
    char temp[65];
    int pos = 0;

    if (base < 2 || base > 16) { 
        strcpy(out, "?"); 
        return; 
    }

    if (n == 0) { 
        strcpy(out, "0"); 
        return; 
    }
    while (n > 0) {
        uint32_t r = n % (uint32_t)base;
        n /= (uint32_t)base;
        temp[pos++] = digit_to_char(r);
    }

    for (int i = 0; i < pos; i++) {
        out[i] = temp[pos - 1 - i];
    }
    out[pos] = '\0';
}

void sub_convert(uint32_t n, int base, char *out) {
    if (base < 2 || base > 16) { strcpy(out, "?"); return; }
    if (n == 0) { strcpy(out, "0"); return; }

    uint32_t power = 1;
    while (power <= n / (uint32_t)base) {
        power *= (uint32_t)base;
    }

    int pos = 0;
    while (power > 0) {
        uint32_t digit = 0;

        while (n >= power) {
            n -= power;
            digit++;
        }

        out[pos++] = digit_to_char(digit);
        power /= (uint32_t)base;
    }

    out[pos] = '\0';
}

void print_tables(uint32_t n) {
    char bin[33], oct[12], hex[9];

    div_convert(n, 2, bin);
    div_convert(n, 8, oct);
    div_convert(n, 16, hex);
    printf("Original: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, n, hex);

    uint32_t shifted = n << 3;
    div_convert(shifted, 2, bin);
    div_convert(shifted, 8, oct);
    div_convert(shifted, 16, hex);
    printf("Left Shift by 3: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, shifted, hex);

    uint32_t masked = n & 0xFF;
    div_convert(masked, 2, bin);
    div_convert(masked, 8, oct);
    div_convert(masked, 16, hex);
    printf("AND with 0xFF: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, masked, hex);
}
