#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CANDIDATE = 1842, SEED_BYTES = 20, SEED_HEX_SIZE = 2 * SEED_BYTES + 1 };

static void read_candidate(char hex[SEED_HEX_SIZE])
{
    for (int i = 0; i < SEED_BYTES; ++i) {
        unsigned int byte = (unsigned int)(lrand48() >> 23);
        snprintf(hex + 2 * i, 3, "%02x", byte);
    }
}

int main(void)
{
    const char expected[] = "c49d360886e704936a6678e1139d26b7819f7e90";
    char previous[SEED_HEX_SIZE];
    char actual[SEED_HEX_SIZE];

    srand48(871696354L);
    for (int i = 0; i < (CANDIDATE - 2) * SEED_BYTES; ++i) {
        lrand48();
    }
    read_candidate(previous);
    read_candidate(actual);

    printf("Candidate %d     %s\n", CANDIDATE - 1, previous);
    printf("Candidate %d     %s\n", CANDIDATE, actual);
    printf("SEC 2 seed         %s\n", expected);
    if (strcmp(actual, expected) != 0 || strcmp(previous, expected) == 0) {
        fprintf(stderr, "FAIL: expected a match only at candidate %d\n", CANDIDATE);
        return EXIT_FAILURE;
    }

    printf("PASS: candidate %d matches, candidate %d differs\n", CANDIDATE, CANDIDATE - 1);
    return EXIT_SUCCESS;
}
