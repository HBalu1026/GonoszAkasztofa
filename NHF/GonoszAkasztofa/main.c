#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "filekezeles.h"
#include "tippeles.h"
#include "info.h"
#include <string.h>
#include <ctype.h>

static void clear_console(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    Node *head = NULL;
    const char *filename = NULL;
    int dictChoice = 0;
    int wordLen = 0;
    char available[26] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
                          'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
    char notavailable[26] = {0};

    

    while (1) {
        /* tisztítjuk a konzolt minden játékindításnál / újrajátszásnál */
        clear_console();
        Node *head = NULL;
        const char *filename = NULL;
        int dictChoice = 0;
        int wordLen = 0;
        char available[26] = {'a','b','c','d','e','f','g','h','i','j','k','l','m',
                              'n','o','p','q','r','s','t','u','v','w','x','y','z'};
        char notavailable[26] = {0};

        /* Ask for dictionary choice: 0=info, 1=magyar, 2=angol */
        do {
            printf("Melyik szotart szeretned hasznalni? (0)info, (1)magyar, (2)angol: ");
            if (scanf("%d", &dictChoice) != 1) {
                int c; while ((c = getchar()) != EOF && c != '\n');
                printf("Ervenytelen bemenet. Probald ujra.\n");
                dictChoice = -1;
                continue;
            }

            if (dictChoice == 0) {
                /* show info and wait for Enter, then restart selection */
                print_info();
                int c; while ((c = getchar()) != EOF && c != '\n'); /* flush leftover */
                char tmp[8]; fgets(tmp, sizeof(tmp), stdin); /* wait for Enter */
                #ifdef _WIN32
                    system("cls");
                #else
                    system("clear");
                #endif
                filename = NULL;
                continue;
            }

            if (dictChoice == 1) {
                filename = "../szotar/magyar_ascii.txt";
            } else if (dictChoice == 2) {
                filename = "../szotar/angol.txt";
            } else {
                printf("Ervenytelen valasztas. Kerlek 1-et vagy 2-t adj meg.\n");
                filename = NULL;
            }
        } while (filename == NULL);

        /* Ask for word length */
        /* Megkeressük a fájlban szereplő leghosszabb szó hosszát, hogy kiírjuk a promptba */
        int maxWordLen = 0;
        FILE *df = fopen(filename, "r");
        if (df) {
            char buf[1024];
            while (fgets(buf, sizeof(buf), df)) {
                buf[strcspn(buf, "\r\n")] = '\0';
                int l = (int)strlen(buf);
                if (l > maxWordLen) maxWordLen = l;
            }
            fclose(df);
        }

        do {
            printf("Kerlek add meg a szo hosszat! (0 < %d): ", maxWordLen);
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

        /* Prepare revealed tömb: 0 = nem ismert; ha előkerül betű, betöltjük a karaktert */
        char *revealed = (char*)calloc((size_t)wordLen, 1);
        if (!revealed) {
            perror("Memóriafoglalás sikertelen");
            freeList(head);
            return 1;
        }

        /* fogyasztjuk a scanf után maradt sortörést, hogy a fgets a tippelésnél rendben működjön */
        int _ch; while ((_ch = getchar()) != EOF && _ch != '\n');

        /* Start guess loop (moves display/input logic into tippeles.c) */
        int res = guess_loop(&head, available, notavailable, wordLen, revealed);

        free(revealed);
        freeList(head);

        if (res == 1) {
            /* új játék */
            continue;
        } else if (res == 2) {
            /* kilépés */
            clear_console();
            return 0;
        } else {
            break;
        }
    }
    clear_console();
    return 0;
}