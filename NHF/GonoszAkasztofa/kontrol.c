#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kontrol.h"
#include <ctype.h>
#include "debugmalloc.h"

/* Belső mentés segédfüggvény: egyszerű pillanatképet ír a megadott útvonalra. */
static int kontrol_save_game(const char *path, Node *h, int wordLenLocal, char revealedLocal[], int current_case_local, int wordGuessAttemptsLocal, char availableLocal[], char notavailableLocal[]) {
    FILE *fp = fopen(path, "w");
    if (!fp) return 0;
    fprintf(fp, "%d %d %d\n", wordLenLocal, current_case_local, wordGuessAttemptsLocal);
    for (int i = 0; i < 26; ++i) fputc(availableLocal[i] ? availableLocal[i] : '-', fp);
    fputc('\n', fp);
    for (int i = 0; i < 26; ++i) fputc(notavailableLocal[i] ? notavailableLocal[i] : '-', fp);
    fputc('\n', fp);
    for (int i = 0; i < wordLenLocal; ++i) fputc(revealedLocal[i] ? revealedLocal[i] : '-', fp);
    fputc('\n', fp);
    for (Node *n = h; n != NULL; n = n->next) fprintf(fp, "%s\n", n->word);
    fclose(fp);
    return 1;
}

int kontrol_command(char cmd, Node **head, int wordLen, char revealed[], int *current_case, int *wordGuessAttempts, char available[], char notavailable[]) {
    if (!head) return 0;
    if (cmd == '4') {
        /* Kérjük be a felhasználótól a mentés nevét (csak fájlnév, útvonal nélkül) */
        char name[128];
        printf("Adj meg egy fajlnevet a menteshez (kiterjesztes nelkul vagy .txt): ");
        if (!fgets(name, sizeof(name), stdin)) {
            printf("Mentes megszakitva\n");
            return 0;
        }
        /* Levágjuk a sortörést és a környező szóközöket */
        size_t ln = strlen(name);
        while (ln > 0 && (name[ln-1] == '\n' || name[ln-1] == '\r' || isspace((unsigned char)name[ln-1]))) { name[ln-1] = '\0'; ln--; }
        size_t start = 0; while (start < ln && isspace((unsigned char)name[start])) start++;
        if (start > 0) memmove(name, name + start, ln - start + 1);

        if (name[0] == '\0') {
            strcpy(name, "savegame.txt");
        } else {
            /* ellenőrzés: engedélyezzük az alfanumerikus, '-', '_', '.' karaktereket, egyébként '_' karakterre cseréljük */
            for (size_t i = 0; name[i]; ++i) {
                unsigned char c = (unsigned char)name[i];
                if (!(isalnum(c) || c == '-' || c == '_' || c == '.')) name[i] = '_';
            }
            /* biztosítjuk a .txt kiterjesztést */
            if (strlen(name) < 4 || strcmp(name + strlen(name) - 4, ".txt") != 0) {
                if (strlen(name) + 4 < sizeof(name)) strcat(name, ".txt");
                else {
                    /* visszaesés (alapértelmezett) */
                    strncpy(name + sizeof(name) - 8, ".txt", 5);
                }
            }
        }

        char savepath[256];
        snprintf(savepath, sizeof(savepath), "..\\szotar\\%s", name);
        if (kontrol_save_game(savepath, *head, wordLen, revealed, *current_case, *wordGuessAttempts, available, notavailable)) {
            printf("Jatekallas elmentve: %s\n", savepath);
        } else {
            printf("Mentes sikertelen\n");
        }
        return 0; /* continue */
    }
    if (cmd == '5') return 1; /* restart */
    if (cmd == '9') return 2; /* exit */
    return 0;
}

int kontrol_load_game(const char *path, Node **head, int *wordLen, char **revealed, int *current_case, int *wordGuessAttempts, char available[], char notavailable[]) {
    if (!path || !head || !wordLen || !revealed || !current_case || !wordGuessAttempts) return 0;
    FILE *fp = fopen(path, "r");
    if (!fp) return 0;

    int wl=0, cc=0, wga=0;
    if (fscanf(fp, "%d %d %d", &wl, &cc, &wga) != 3) { fclose(fp); return 0; }
    /* fogyasztjuk a sor végét, hogy a következő fgets a következő sor elejét olvassa */
    int _ch;
    while ((_ch = fgetc(fp)) != EOF && _ch != '\n');

    /* beolvassuk a következő sort (elérhető betűk) */
    char line[1024];
    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return 0; }
    /* eltávolítjuk a sortörést */
    line[strcspn(line, "\r\n")] = '\0';
    for (int i = 0; i < 26; ++i) {
        char ch = (i < (int)strlen(line)) ? line[i] : '-';
        available[i] = (ch == '-') ? 0 : ch;
    }

    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return 0; }
    line[strcspn(line, "\r\n")] = '\0';
    for (int i = 0; i < 26; ++i) {
        char ch = (i < (int)strlen(line)) ? line[i] : '-';
        notavailable[i] = (ch == '-') ? 0 : ch;
    }

    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return 0; }
    line[strcspn(line, "\r\n")] = '\0';
    /* a revealed sor hossza wl kell legyen */
    char *rev = (char*)calloc((size_t)wl, 1);
    if (!rev) { fclose(fp); return 0; }
    for (int i = 0; i < wl; ++i) {
        char ch = (i < (int)strlen(line)) ? line[i] : '-';
        rev[i] = (ch == '-') ? 0 : ch;
    }

    /* felszabadítjuk a meglévő listát, ha van */
    if (*head) freeList(*head);
    *head = NULL;

    /* a maradék sorokat szavakként olvassuk be */
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;
        append(head, line);
    }

    fclose(fp);

    *wordLen = wl;
    *revealed = rev;
    *current_case = cc;
    *wordGuessAttempts = wga;
    return 1;
}