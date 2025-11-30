#include "akasztofaAscii.h"
#include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
#include "debugmalloc.h"
#include <stdio.h>

#define MAX_MISTAKE 11

void print_akasztofa_case(int mistake)
{
    if (mistake < 0 || mistake > MAX_MISTAKE) {
        printf("Vesztettel\n");
        return;
    }

    printf("Hibak szama: %d/%d\n\n", mistake, MAX_MISTAKE);

    switch (mistake) {
        case 0:
            printf("===========\n\n");
            break;

        case 1:
            printf("  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "===========\n\n");
            break;

        case 2:
            printf("  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 3:
            printf("  +----+\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 4:
            printf("  +----+\n"
                   "  | /\n"
                   "  |/\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 5:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |\n"
                   "  |\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 6:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |    O\n"
                   "  |\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 7:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |    O\n"
                   "  |    |\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 8:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |    O\n"
                   "  |   /|\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 9:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |    O\n"
                   "  |   /|\\\n"
                   "  |\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 10:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |    O\n"
                   "  |   /|\\\n"
                   "  |   /\n"
                   "  |\\\n"
                   "===========\n\n");
            break;

        case 11:
            printf("  +----+\n"
                   "  | /  |\n"
                   "  |/   |\n"
                   "  |    O\n"
                   "  |   /|\\\n"
                   "  |   / \\\n"
                   "  |\\\n"
                   "===========\n\n");
            break;
    }
}

int get_akasztofa_max_case(void)
{
    return MAX_MISTAKE + 1;   // 12 állapot (0..11)
}
