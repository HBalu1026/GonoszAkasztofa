#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kontrol.h"

/* Internal save helper: write a minimal snapshot to path. */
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
        const char *savepath = "../szotar/savegame.txt";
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
