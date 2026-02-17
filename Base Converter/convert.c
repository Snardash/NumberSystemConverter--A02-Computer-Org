#include <stdio.h>
#include <stdint.h>
#include <string.h>

/*
  A1 - Number Base Conversion Utility

  Functions required (per spec):
  1) div_convert  - division/remainder algorithm
  2) sub_convert  - subtraction of powers algorithm
  3) print_tables - bit manipulation demo (original, left shift by 3, AND with 0xFF)

  Notes:
  - Output strings are uppercase for hex digits A-F.
  - Caller must provide a large-enough output buffer (see main.c).
*/

static char digit_to_char(uint32_t d) {
    return (d < 10) ? (char)('0' + d) : (char)('A' + (d - 10));
}

void div_convert(uint32_t n, int base, char *out) {
    char temp[65];
    int pos = 0;

    if (base < 2 || base > 16) {
        strcpy(out, "ERROR");
        return;
    }

    if (n == 0) {
        strcpy(out, "0");
        return;
    }

    // Extract digits right-to-left
    while (n > 0) {
        uint32_t rem = n % (uint32_t)base;
        temp[pos++] = digit_to_char(rem);
        n /= (uint32_t)base;
    }

    // Reverse into out
    for (int i = 0; i < pos; i++) {
        out[i] = temp[pos - 1 - i];
    }
    out[pos] = '\0';
}

void sub_convert(uint32_t n, int base, char *out) {
    if (base < 2 || base > 16) {
        strcpy(out, "ERROR");
        return;
    }

    if (n == 0) {
        strcpy(out, "0");
        return;
    }

    // Find highest power of base <= n
    uint32_t power = 1;
    while (power <= n / (uint32_t)base) {
        power *= (uint32_t)base;
    }

    // Build digits from most significant to least significant
    int idx = 0;
    while (power > 0) {
        uint32_t digit = 0;

        // subtract multiples of power
        while (n >= power) {
            n -= power;
            digit++;
        }

        out[idx++] = digit_to_char(digit);

        // next lower power
        power /= (uint32_t)base;
    }

    // Trim leading zeros just in case (shouldn't happen with our power selection,
    // but safe if someone changes logic later).
    int start = 0;
    while (out[start] == '0' && out[start + 1] != '\0') start++;

    if (start > 0) {
        memmove(out, out + start, (size_t)(idx - start));
        idx -= start;
    }

    out[idx] = '\0';
}

void print_tables(uint32_t n) {
    char bin[33], oct[12], hex[9];

    // Original
    div_convert(n, 2, bin);
    div_convert(n, 8, oct);
    div_convert(n, 16, hex);
    printf("Original: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, n, hex);

    // Left shift by 3
    uint32_t shifted = n << 3;
    div_convert(shifted, 2, bin);
    div_convert(shifted, 8, oct);
    div_convert(shifted, 16, hex);
    printf("Left Shift by 3: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, shifted, hex);

    // AND with 0xFF
    uint32_t masked = n & 0xFFu;
    div_convert(masked, 2, bin);
    div_convert(masked, 8, oct);
    div_convert(masked, 16, hex);
    printf("AND with 0xFF: Binary=%s Octal=%s Decimal=%u Hex=%s\n", bin, oct, masked, hex);
}
