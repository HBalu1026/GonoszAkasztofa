#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lista.h"
#include "tippeles.h"

void clear_console(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void guess_loop(Node **head, char available[], char notavailable[], int wordLen) {
    if (head == NULL) return;

    while (1) {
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

            /* whitespace-ek átugrása */
            do {
                int c = getchar();
                if (c == EOF) break;
                guess = (char)c;
            } while (isspace((unsigned char)guess));

            guess = tolower((unsigned char)guess);

            /* Ellenőrzés */
            for (int i = 0; i < 26; i++) {
                if (available[i] == guess) {
                    valid = 1;

                    /* Áthelyezés a már tippelt listába */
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
        clear_console();

        /* Szűrés: eltávolítjuk azokat a szavakat, amelyek tartalmazzák a tippet */
        removeWordsContainingChar(head, guess);

        /* Kiírjuk a maradék találatokat */
        printList(*head);

        if (*head == NULL) {
            printf("Nincs több jelölt szó. Kilépés a tippelési ciklusból.\n");
            break;
        }
    }
}
