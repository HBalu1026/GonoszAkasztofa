#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "filekezeles.h"
#include "tippeles.h"
#include <string.h>
#include <ctype.h>

int main() {
    Node *head = NULL;
    const char *filename = NULL;
    int dictChoice = 0;
    int wordLen = 0;
    char available[26] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
                          'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
    char notavailable[26] = {0};

    /* Ask for dictionary choice: 1=magyar, 2=angol */
    do {
        printf("Melyik szótárt szeretnéd használni? (1)magyar, (2)angol: ");
        if (scanf("%d", &dictChoice) != 1) {
            int c; while ((c = getchar()) != EOF && c != '\n');
            dictChoice = 0;
            continue;
        }
        if (dictChoice == 1) {
            filename = "../szotar/magyar_ascii.txt";
        } else if (dictChoice == 2) {
            filename = "../szotar/angol.txt";
        } else {
            printf("Érvénytelen választás. Kérlek 1-et vagy 2-t adj meg.\n");
            filename = NULL;
        }
    } while (filename == NULL);

    /* Ask for word length */
    do {
        printf("Kérlek add meg a szó hosszát! (0 < hossz): ");
        if (scanf("%d", &wordLen) != 1) {
            int c; while ((c = getchar()) != EOF && c != '\n');
            wordLen = 0;
            continue;
        }
    } while (wordLen <= 0);

    loadWordsFromFile(&head, filename, wordLen);

    #ifdef _WIN32
    system("cls");
    #else
        system("clear");
    #endif

    /* Start guess loop (moves display/input logic into guess.c) */
    guess_loop(&head, available, notavailable, wordLen);








    freeList(head);
    return 0;
}