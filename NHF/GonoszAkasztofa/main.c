#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "filekezeles.h"
#include "tippeles.h"
#include "info.h"
#include "kontrol.h"
#include <string.h>
#include <ctype.h>

/* Temporaries used when loading a saved game before entering main loop */
static char *s_loaded_revealed = NULL;
static Node *s_loaded_head = NULL;
static int s_init_case = 0;
static int s_init_attempts = 3;
static int s_loaded_wordLen = 0;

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

        /* Ask for dictionary choice: 0=info, 1=magyar, 2=angol, 3=betoltott jatek */
        do {
            printf("Melyik szotart szeretned hasznalni? (0)info, (1)magyar, (2)angol, (3)mentes betoltese: ");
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
            } else if (dictChoice == 3) {
                /* Load saved game */
                int _ch; while ((_ch = getchar()) != EOF && _ch != '\n'); /* flush */
                char path[512];
                printf("Add meg a betoltendo fajl eleresi utjat: ");
                if (!fgets(path, sizeof(path), stdin)) { filename = NULL; continue; }
                path[strcspn(path, "\r\n")] = '\0';
                /* prepare arrays */
                for (int i = 0; i < 26; ++i) { available[i] = 0; notavailable[i] = 0; }
                int init_case = 0;
                int init_attempts = 3;
                char *loaded_revealed = NULL;
                Node *loaded_head = NULL;
                int loaded_wordLen = 0;
                if (kontrol_load_game(path, &loaded_head, &loaded_wordLen, &loaded_revealed, &init_case, &init_attempts, available, notavailable)) {
                    /* success: store in temporary statics for use after loop */
                    s_loaded_revealed = loaded_revealed;
                    s_loaded_head = loaded_head;
                    s_init_case = init_case;
                    s_init_attempts = init_attempts;
                    s_loaded_wordLen = loaded_wordLen;
                    /* mark success by setting filename to sentinel */
                    filename = "__LOADED__";
                } else {
                    printf("Nem sikerult betolteni a fajlt.\n");
                    filename = NULL;
                }
                if (filename == NULL) continue;
            } else {
                printf("Ervenytelen valasztas. Kerlek 1-et vagy 2-t adj meg.\n");
                filename = NULL;
            }
        } while (filename == NULL);

        /* Ask for word length */
        /* Megkeressük a fájlban szereplő leghosszabb szó hosszát, hogy kiírjuk a promptba */
            int maxWordLen = 0;
            char *revealed = NULL;
            int init_case = 0;
            int init_attempts = 3;
            /* The sentinel filename "__LOADED__" indicates the previous block stored statics we can use. */
            if (filename && strcmp(filename, "__LOADED__") == 0) {
                /* access the static temporaries we set earlier */
                head = s_loaded_head;
                wordLen = s_loaded_wordLen;
                revealed = s_loaded_revealed;
                init_case = s_init_case;
                init_attempts = s_init_attempts;
                filename = NULL; /* mark that we bypass loading from dictionary */
            }

            /* Megkeressük a fájlban szereplő leghosszabb szó hosszát, hogy kiírjuk a promptba */
            FILE *df = NULL;
            if (filename) df = fopen(filename, "r");
            if (df) {
                char buf[1024];
                while (fgets(buf, sizeof(buf), df)) {
                    buf[strcspn(buf, "\r\n")] = '\0';
                    int l = (int)strlen(buf);
                    if (l > maxWordLen) maxWordLen = l;
                }
                fclose(df);
            }

            if (revealed == NULL) {
                /* normal path: ask for word length */
                do {
                    printf("Kerlek add meg a szo hosszat! (0 < %d): ", maxWordLen);
                    if (scanf("%d", &wordLen) != 1) {
                        int c; while ((c = getchar()) != EOF && c != '\n');
                        wordLen = 0;
                        continue;
                    }
                } while (wordLen <= 0);

                loadWordsFromFile(&head, filename, wordLen);
                revealed = (char*)calloc((size_t)wordLen, 1);
                init_case = 0; init_attempts = 3;
            }

        /* Continue with the prepared `revealed` (either loaded or allocated above) */
        #ifdef _WIN32
        system("cls");
        #else
            system("clear");
        #endif

        /* fogyasztjuk a scanf után maradt sortörést, hogy a fgets a tippelésnél rendben működjön */
        int _ch; while ((_ch = getchar()) != EOF && _ch != '\n');

        /* Start guess loop (moves display/input logic into tippeles.c) */
        int res = guess_loop(&head, available, notavailable, wordLen, revealed, init_case, init_attempts);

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