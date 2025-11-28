#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "filekezeles.h"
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

    start_display:   // ide ugrunk vissza frissítés után

    /* Elérhető betűk kiírása */
    printf("Elérhető betűk: ");
    for (int i = 0; i < 26; i++) {
        if (available[i] != 0)
            printf("%c ", available[i]);
    }
    printf("\n");

    /* Már tippelt / nem elérhető betűk */
    printf("Már tippelt betűk: ");
    for (int i = 0; i < 26; i++) {
        if (notavailable[i] != 0)
            printf("%c ", notavailable[i]);
    }
    printf("\n\n");

    /* '_' karakterek kiírása */
    for (int i = 0; i < wordLen; i++) {
        printf("_");
    }
    printf("\n\n");

    /* --- Betű bekérése --- */
    char guess;
    int valid = 0;

    do {
        printf("Adj meg egy betűt az elérhető listából: ");

        // whitespace-ek átugrása
        do {
            guess = getchar();
        } while (isspace(guess));

        guess = tolower(guess);

        // Ellenőrzés
        for (int i = 0; i < 26; i++) {
            if (available[i] == guess) {
                valid = 1;

                // Áthelyezés a már tippelt listába
                notavailable[i] = guess;
                available[i] = 0;
                break;
            }
        }

        if (!valid) {
            printf("Ez a betű nem elérhető. Próbáld újra!\n");
        }

    } while (!valid);

    /* Konzol törlése újra */
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    /* Újra kiírás a frissített tömbökkel */
    goto start_display;








    //printList(head);
    freeList(head);
    return 0;
}