#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filekezeles.h"

void loadWordsFromFile(Node **head, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Nem sikerült megnyitni a fájlt");
        exit(1);
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = '\0';  // Újsor eltávolítása
        if (strlen(buffer) > 0)
            append(head, buffer);
    }

    fclose(file);
}