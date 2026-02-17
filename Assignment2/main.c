/*
reuse test frameworks, file parsing, utility functions from
assignment 1
*/
/*
Implement: 
Direct Mapping Functions: Fast conversions using bit patterns
Singed Representations: How computers actually store negative numbers
*/
/*
so octal goes to binary and hex goes to binary
binary being the goal (?) 
*/
/*
F U N C T I O N S
Function oct_to_bin:
Convert octal to binary using 3-bit mapping
void oct_to_bin(const char *oct, char *out)
oct_to_hex:
Convert octal to hexadecimal via binary
void oct_to_hex(const char *oct, char *out)
Algorithm:
Octal-> Binary->Group by 4->Hex
hex_to_bin:
Convert hexadecimal to binary using 4-bit mapping
void hex to bin(const char *hex, char *out)
Handle both uppercase and lowercase hex digits
S I G N   F U N C T I O N S
to_sign_magnitude:
// For positive : output as - is with leading zeros
// For negative : set bit 31 to 1 , keep magnitude in bits 0 -30
if ( n >= 0) {
// Regular binary with 32 bits
} else {
// Set sign bit + magnitude of absolute value
}

to_ones_complement
// For positive : output as - is with leading zeros
// For negative : flip ALL bits
if ( n >= 0) {
// Regular binary with 32 bits
} else {
// Get positive representation , then flip every bit

to_twos_complement 
// For positive : output as - is
// For negative : flip all bits and add 1
// This is how modern CPUs actually store integers!
*/

/*
S T E P S

1. Implement file parse function _done
2.Start writting new functions (?)
*/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


void div_convert(uint32_t n, int base, char *out);
void sub_convert(uint32_t n, int base, char *out);
void print_tables(uint32_t n);

//for file output
static void build_print_tables(uint32_t n, char *buf, size_t bufsz) {
    char bin[33], oct[12], hex[9];

    div_convert(n, 2, bin);
    div_convert(n, 8, oct);
    div_convert(n, 16, hex);

    int w = snprintf(buf, bufsz,
        "Original: Binary=%s Octal=%s Decimal=%u Hex=%s\n",
        bin, oct, n, hex);
    if (w < 0 || (size_t)w >= bufsz) return;

    uint32_t shifted = n << 3;
    div_convert(shifted, 2, bin);
    div_convert(shifted, 8, oct);
    div_convert(shifted, 16, hex);

    size_t used = (size_t)w;
    w = snprintf(buf + used, bufsz - used,
        "Left Shift by 3: Binary=%s Octal=%s Decimal=%u Hex=%s\n",
        bin, oct, shifted, hex);
    if (w < 0 || used + (size_t)w >= bufsz) return;
    used += (size_t)w;

    uint32_t masked = n & 0xFF;
    div_convert(masked, 2, bin);
    div_convert(masked, 8, oct);
    div_convert(masked, 16, hex);

    snprintf(buf + used, bufsz - used,
        "AND with 0xFF: Binary=%s Octal=%s Decimal=%u Hex=%s\n",
        bin, oct, masked, hex);
}
//used to find where the newline is 
static void rstrip_newline(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

int main(int argc, char **argv) {
    //replace ternary operator for if statement
    const char *test_filename;
if (argc >= 2) {
    test_filename = argv[1];
} else {
    test_filename = "A1 tests.txt";
}
//opening file 
    FILE *tests = fopen(test_filename, "r");

    if (!tests && argc < 2) {
        test_filename = "a1_test_file.txt";
        tests = fopen(test_filename, "r");
    }

    if (!tests) {
        perror("Could not open test file");
        return 1;
    }

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        perror("Could not create output.txt");
        fclose(tests);
        return 1;
    }
//?
    char line[512];
    int test_num = 0, passed = 0, failed = 0;

    while (fgets(line, sizeof line, tests)) {
        char *p = line;
        while (isspace((unsigned char)*p)) p++;

        if (*p == '\0' || *p == '\n' || *p == '#') continue;

        rstrip_newline(p);

        char *func = strtok(p, " \t");
        if (!func) continue;

        test_num++;

        if (strcmp(func, "div_convert") == 0 || strcmp(func, "sub_convert") == 0) {
            char *n_str = strtok(NULL, " \t");
            char *base_str = strtok(NULL, " \t");
            char *expected = strtok(NULL, " \t");

            if (!n_str || !base_str || !expected) {
                fprintf(out, "Test %d: %s -> FAIL (bad line format)\n", test_num, func);
                failed++;
                continue;
            }

            uint32_t n = (uint32_t)strtoul(n_str, NULL, 10);
            int base = (int)strtol(base_str, NULL, 10);

            char got[128];
            if (strcmp(func, "div_convert") == 0) div_convert(n, base, got);
            else sub_convert(n, base, got);

            if (strcmp(got, expected) == 0) {
                fprintf(out,
                    "Test %d: %s(%u, %d) -> Expected: \"%s\", Got: \"%s\" [PASS]\n",
                    test_num, func, n, base, expected, got);
                passed++;
            } else {
                fprintf(out,
                    "Test %d: %s(%u, %d) -> Expected: \"%s\", Got: \"%s\" [FAIL]\n",
                    test_num, func, n, base, expected, got);
                failed++;
            }
        }
        else if (strcmp(func, "print_tables") == 0) {
            char *n_str = strtok(NULL, " \t");
            char *marker = strtok(NULL, " \t");

            if (!n_str || !marker) {
                fprintf(out, "Test %d: print_tables -> FAIL (bad line format)\n", test_num);
                failed++;
                continue;
            }

            uint32_t n = (uint32_t)strtoul(n_str, NULL, 10);

            char formatted[512];
            build_print_tables(n, formatted, sizeof formatted);

            int ok =
                (strcmp(marker, "FORMATTED_OUTPUT") == 0) &&
                (strncmp(formatted, "Original: Binary=", 16) == 0) &&
                (strstr(formatted, "\nLeft Shift by 3: Binary=") != NULL) &&
                (strstr(formatted, "\nAND with 0xFF: Binary=") != NULL);

            if (ok) {
                fprintf(out, "Test %d: print_tables(%u) -> FORMATTED OUTPUT CHECK [PASS]\n",
                        test_num, n);
                passed++;
            } else {
                fprintf(out, "Test %d: print_tables(%u) -> FORMATTED OUTPUT CHECK [FAIL]\n",
                        test_num, n);
                fprintf(out, "Got:\n%s\n", formatted);
                failed++;
            }
        }
        else {
            fprintf(out, "Test %d: Unknown function \"%s\" [FAIL]\n", test_num, func);
            failed++;
        }
    }

    fprintf(out, "\nSummary: %d/%d tests passed\n", passed, passed + failed);

    fclose(out);
    fclose(tests);

    return (failed == 0) ? 0 : 1;

    //hard code ocal to binary
    char octalBinary [8];
    octalBinary[0]="000";
    octalBinary[1]="001";
    octalBinary[2]="010";
    octalBinary[3]="011";
    octalBinary[4]="100";
    octalBinary[5]="101";
    octalBinary[6]="110";
    octalBinary[7]="111";
    char octalNunber= 735;
//hard code hex to binary
    const char *hex_to_binary[16]={
        "0000", "0001", "0010", "0011",
    "0100", "0101", "0110", "0111",
    "1000", "1001", "1010", "1011",
    "1100", "1101", "1110", "1111"

    };
    //print a number conversion
    void oct_to_bin(char *octal) {
    for (int i = 0; octal[i] != '\0'; i++) {
        int digit = octal[i] - '0';  // Convert char '7' to int 7
        printf("%s", octal_to_binary[digit]);
    }
}

    
}
