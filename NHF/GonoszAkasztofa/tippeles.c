#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "lista.h"
#include "tippeles.h"
#include "akasztofaAscii.h"
#include "kontrol.h"

#include <stdint.h>

void clear_console(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Nyomtat egy random szot a jelenlegi jelolt listabol (ha van) */
static void print_random_solution(Node *h) {
    if (h == NULL) return;
    int count = 0;
    for (Node *n = h; n != NULL; n = n->next) count++;
    if (count == 0) return;
    int idx = rand() % count;
    Node *n = h;
    for (int i = 0; i < idx; ++i) n = n->next;
    if (n && n->word) printf("A megoldas: %s-volt\n", n->word);
}



int guess_loop(Node **head, char available[], char notavailable[], int wordLen, char revealed[], int init_case, int init_wordGuessAttempts) {
    if (head == NULL) return 0;

    /* Inicializáljuk a véletlenszám-generátort a megoldás véletlenszerű kiválasztásához */
    srand((unsigned)time(NULL));

    int current_case = init_case; /* kezdő eset: use init_case */
    int wordGuessAttempts = init_wordGuessAttempts; /* full-word guesses allowed */

    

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

        /* Teljes-szo tippelesek szamlaloja (megjelenik a '_' sor alatt, az akasztofa elott) */
        printf("Szo tippelesi lehetoseg: %d/3\n\n", wordGuessAttempts);

        /* Az aktuális akasztófa eset kiírása a '_' sor alá */
        {
            int max_case = get_akasztofa_max_case();
            if (current_case == max_case - 1 && max_case > 0) {
                /* ha a végső eset kerülne kiírásra, töröljük a konzolt, kiírjuk a vesztést,
                   majd magát a végső ábrát */
                clear_console();
                printf("Vesztettel\n");
                print_random_solution(*head);
                print_akasztofa_case(current_case);
            } else {
                print_akasztofa_case(current_case);
            }
        }

        /* --- Bemenet bekérése: lehet egy betű vagy teljes szó (wordLen hosszú) --- */
        char guess;
        int gotLetter = 0;

        while (1) {
            char line[256];
            printf("Adj meg egy betut az elerheto listabol, vagy tippelj teljes szot (%d betu): ", wordLen);
            if (!fgets(line, sizeof(line), stdin)) {
                /* EOF or read error */
                return 2;
            }

            int len = (int)strlen(line);
            int start = 0;
            while (start < len && isspace((unsigned char)line[start])) start++;
            if (start >= len) {
                printf("Ures bemenet. Probald ujra.\n");
                continue;
            }

            int end = start;
            while (end < len && !isspace((unsigned char)line[end]) && line[end] != '\0' && line[end] != '\n') end++;
            int tokenLen = end - start;

            /* Speciális egyjegyű parancsok: 4=mentés, 5=újrajátszás, 9=kilépés */
            if (tokenLen == 1) {
                char cmdch = line[start];
                if (cmdch == '4' || cmdch == '5' || cmdch == '9') {
                    int cmdRes = kontrol_command(cmdch, head, wordLen, revealed, &current_case, &wordGuessAttempts, available, notavailable);
                    if (cmdRes == 1) return 1; /* restart */
                    if (cmdRes == 2) return 2; /* exit */
                    /* cmdRes == 0 -> saved or ignored, continue input loop */
                    if (cmdch == '4') continue;
                }
            }

            /* Teljes szó tippelése */
            if (tokenLen == wordLen) {
                /* Kivesszük a tokent és kisbetűssé alakítjuk */
                char token[256];
                for (int i = 0; i < tokenLen; ++i) token[i] = tolower((unsigned char)line[start + i]);
                token[tokenLen] = '\0';

                /* Megszámoljuk a lista elemeit és ellenőrizzük, hogy a szó szerepel-e */
                int nodeCount = 0;
                int found = 0;
                for (Node *n = *head; n != NULL; n = n->next) {
                    nodeCount++;
                    /* kis/nagybetűtől független összehasonlítás */
                    int equal = 1;
                    for (int k = 0; k < tokenLen; ++k) {
                        char a = tolower((unsigned char)n->word[k]);
                        char b = token[k];
                        if (a != b) { equal = 0; break; }
                    }
                    if (equal && (int)strlen(n->word) == tokenLen) { found = 1; }
                }

                /* Ha a lista már csak azt a szót tartalmazza -> győzelem */
                if (nodeCount == 1 && found) {
                    clear_console();
                    printf("Gratulalok, nyertel!\n");
                    while (1) {
                        printf("Valassz: (5) ujratoltes / (9) kilepes: ");
                        char buf[32];
                        if (!fgets(buf, sizeof(buf), stdin)) return 2;
                        int choice = atoi(buf);
                        if (choice == 5) return 1; /* reload */
                        if (choice == 9) return 2; /* exit */
                        printf("Ervenytelen valasztas.\n");
                    }
                }

                     /* Ellenkező esetben ez egy hibás teljes-szó tipp: eltávolítjuk a jelöltek közül ha jelen van,
                         csökkentjük a próbálkozások számát, és szükség esetén automatikus veszteséget okozunk */
                     printf("Helytelen tipp\n");
                if (found) {
                    removeExactWord(head, token);
                }
                wordGuessAttempts--;
                if (wordGuessAttempts <= 0) {
                        /* Automatikus vereség */
                    int max_case = get_akasztofa_max_case();
                    int final_case = (max_case > 0) ? (max_case - 1) : 0;
                    clear_console();
                    printf("Vesztettel\n");
                    print_random_solution(*head);
                    print_akasztofa_case(final_case);
                    while (1) {
                        printf("Valassz: (5) ujratoltes / (9) kilepes: ");
                        char buf[32];
                        if (!fgets(buf, sizeof(buf), stdin)) return 2;
                        int choice = atoi(buf);
                        if (choice == 5) return 1; /* reload */
                        if (choice == 9) return 2; /* exit */
                        printf("Ervenytelen valasztas.\n");
                    }
                }

                /* Folytatjuk a fő ciklust a teljes-szó tipp feldolgozása után */
                gotLetter = 0;
                break; /* go to top of while(1) outer loop */
            }

            /* Egybetűs tipp feldolgozása */
            if (tokenLen == 1) {
                guess = (char)tolower((unsigned char)line[start]);
                int valid = 0;
                for (int i = 0; i < 26; i++) {
                    if (available[i] == guess) {
                        valid = 1;
                        notavailable[i] = guess;
                        available[i] = 0;
                        break;
                    }
                }
                if (!valid) {
                    printf("Ez a betu nem elerheto. Probald ujra!\n");
                    continue;
                }
                gotLetter = 1;
                break;
            }

            /* Minden egyéb token-hossz érvénytelen */
            printf("Ervenytelen bemenet. Adj meg egy betut vagy pontosan %d betu szot.\n", wordLen);
            continue;
        }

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
                print_random_solution(*head);
                print_akasztofa_case(current_case);

                /* Final case printed: kérdezzük meg a játékos döntését */
                while (1) {
                    printf("Valassz: (5) ujratoltes / (9) kilepes: ");
                    char buf[32];
                    if (!fgets(buf, sizeof(buf), stdin)) return 2;
                    int choice = atoi(buf);
                    if (choice == 5) return 1; /* reload */
                    if (choice == 9) return 2; /* exit */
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
                printf("Valassz: (5) ujratoltes / (9) kilepes: ");
                char buf[32];
                if (!fgets(buf, sizeof(buf), stdin)) return 2;
                int choice = atoi(buf);
                if (choice == 5) return 1; /* reload */
                if (choice == 9) return 2; /* exit */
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
