#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lista.h"
#include "tippeles.h"
#include "akasztofaAscii.h"

void clear_console(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int guess_loop(Node **head, char available[], char notavailable[], int wordLen, char revealed[]) {
    if (head == NULL) return 0;

    int current_case = 0; /* kezdő eset: 0 */

    while (1) {
        /* Elérhető betűk kiírása */
        printf("Elerheto betuk: ");
        for (int i = 0; i < 26; i++) {
            if (available[i] != 0)
                printf("%c ", available[i]);
        }
        printf("\n");

        /* Már tippelt / nem elérhető betűk */
        printf("Mar tippelt betuk: ");
        for (int i = 0; i < 26; i++) {
            if (notavailable[i] != 0)
                printf("%c ", notavailable[i]);
        }
        printf("\n\n");

        /* '_' karakterek kiírása; ha a revealed tömbben van betű, azt írjuk ki */
        for (int i = 0; i < wordLen; i++) {
            if (revealed[i] != 0) printf("%c", revealed[i]);
            else printf("_");
        }
        printf("\n\n");

        /* Az aktuális akasztófa eset kiírása a '_' sor alá */
        {
            int max_case = get_akasztofa_max_case();
            if (current_case == max_case - 1 && max_case > 0) {
                /* ha a végső eset kerülne kiírásra, töröljük a konzolt, kiírjuk a vesztést,
                   majd magát a végső ábrát */
                clear_console();
                printf("Vesztettel\n");
                print_akasztofa_case(current_case);
            } else {
                print_akasztofa_case(current_case);
            }
        }

        /* --- Betű bekérése --- */
        char guess;
        int valid = 0;

        do {
            char line[128];
            printf("Adj meg egy betut az elerheto listabol: ");

            if (!fgets(line, sizeof(line), stdin)) {
                /* EOF or read error */
                break;
            }

            /* Find first non-space character */
            int len = (int)strlen(line);
            int start = 0;
            while (start < len && isspace((unsigned char)line[start])) start++;
            if (start >= len) {
                /* Empty line (only whitespace), ask again */
                printf("Ures bemenet. Kerlek egy karaktert adj meg.\n");
                continue;
            }

            /* Find next non-space after the first character */
            int next = start + 1;
            while (next < len && isspace((unsigned char)line[next])) next++;

            if (next < len && line[next] != '\0' && line[next] != '\n') {
                /* More than one non-space character provided */
                printf("Kerlek egyszerre csak egy karaktert adj meg.\n");
                continue;
            }

            guess = (char)line[start];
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
                printf("Ez a betu nem elerheto. Probald ujra!\n");
            }

        } while (!valid);

        /* Konzol törlése újra */
        clear_console();

        /* Másolat a revealed tömbről, hogy ellenőrizni tudjuk, változott-e a nyilvános rész */
        char *oldRevealed = (char*)malloc((size_t)wordLen);
        if (!oldRevealed) {
            perror("Memóriafoglalás sikertelen");
            exit(1);
        }
        for (int i = 0; i < wordLen; ++i) oldRevealed[i] = revealed[i];

        /* Számláljuk az előző listaelemeket */
        int old_count = 0;
        for (Node *n = *head; n != NULL; n = n->next) old_count++;

        /* Szűrés: csoportosítjuk a szavakat pozíciókombinációk szerint és megtartjuk a legsűrűbb kombinációt */
        filterWordsByGuess(head, guess, wordLen, revealed);

        /* Számláljuk az új listaelemeket */
        int new_count = 0;
        for (Node *n = *head; n != NULL; n = n->next) new_count++;

        /* Ellenőrizzük, hogy a revealed változott-e */
        int revealedChanged = 0;
        for (int i = 0; i < wordLen; ++i) {
            if (oldRevealed[i] == 0 && revealed[i] != 0) { revealedChanged = 1; break; }
        }
        free(oldRevealed);

        /* Ha csökkent a találati lista mérete ÉS nem kerültek új karakterek a '_' sorba,
           akkor hibának tekintjük és léptetjük az akasztófa esetét */
        if (!revealedChanged) {
            current_case++;
            int max_case = get_akasztofa_max_case();
            if (current_case == max_case - 1 && max_case > 0) {
                clear_console();
                printf("Vesztettel\n");
                print_akasztofa_case(current_case);

                /* Final case printed: kérdezzük meg a játékos döntését */
                while (1) {
                    printf("Uj jatek (1) / kilepes (2): ");
                    char buf[32];
                    if (!fgets(buf, sizeof(buf), stdin)) return 2;
                    int choice = atoi(buf);
                    if (choice == 1) return 1; /* restart */
                    if (choice == 2) return 2; /* exit */
                    printf("Ervenytelen valasztas.\n");
                }
            }
        }

        /* Ellenőrizzük, hogy minden karakter fel lett-e fedve (győzelem) */
        int allRevealed = 1;
        for (int i = 0; i < wordLen; ++i) {
            if (revealed[i] == 0) { allRevealed = 0; break; }
        }
        if (allRevealed) {
            clear_console();
            printf("Gratulalok, nyertel!\n");
            /* Kérdezzük meg a játékos döntését ugyanúgy, mint a veszteség esetén */
            while (1) {
                printf("Uj jatek (1) / kilepes (2): ");
                char buf[32];
                if (!fgets(buf, sizeof(buf), stdin)) return 2;
                int choice = atoi(buf);
                if (choice == 1) return 1; /* restart */
                if (choice == 2) return 2; /* exit */
                printf("Ervenytelen valasztas.\n");
            }
        }

        if (*head == NULL) {
            printf("Nincs tobb jelolt szo. Kilepes a tippelesi ciklusbol.\n");
            return 0;
        }
    }
    return 0;
}
