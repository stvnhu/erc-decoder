
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <inttypes.h>

void split_erc(uint32_t *erc1, uint32_t *erc2, char *erc, int len);
uint32_t reverse_bits(uint32_t hex);

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "usage: %s <16 character hex>\n", argv[0]);
        return 1;
    }

    size_t len = strlen(argv[1]);

    if (len != 16) {
        fprintf(stderr, "error: invalid length (expected 16 characters, got %zu)\n", len);
        return 1;
    }

    uint32_t erc1 = 0;
    uint32_t erc2 = 0;

    split_erc(&erc1, &erc2, argv[1], len);

    uint32_t reversed = reverse_bits(erc2);
    uint32_t xor = erc1 ^ reversed;
    uint32_t decoded = xor - 0xE010A11;

    printf("%" PRIX32 "\n", decoded);

    return 0;
}

void split_erc(uint32_t *erc1, uint32_t *erc2, char *erc, int len) {

    size_t half_len = len / 2;

    char *str_erc1 = malloc(sizeof(char) * (half_len + 1));
    char *str_erc2 = malloc(sizeof(char) * (half_len + 1));

    if (str_erc1 == NULL) {
        fprintf(stderr, "error: malloc failed for str_erc1\n");
        exit(1);
    }
    if (str_erc2 == NULL) {
        fprintf(stderr, "error: malloc failed for str_erc2\n");
        exit(1);
    }

    for (size_t i = 0; i < half_len; i++) {
        str_erc1[i] = toupper((unsigned char)erc[i]);
    }
    str_erc1[half_len] = '\0';

    for (size_t i = 0; i < half_len; i++) {
        str_erc2[i] = toupper((unsigned char)erc[half_len + i]);
    }
    str_erc2[half_len] = '\0';

    *erc1 = (uint32_t)strtoul(str_erc1, NULL, 16);
    *erc2 = (uint32_t)strtoul(str_erc2, NULL, 16);

    free(str_erc1);
    free(str_erc2);
}

uint32_t reverse_bits(uint32_t hex) {

    uint32_t reversed = 0;

    for (size_t i = 0; i < 32; i++) {
        reversed <<= 1;
        reversed |= (hex & 1);
        hex >>= 1;
    }

    return reversed;
}
