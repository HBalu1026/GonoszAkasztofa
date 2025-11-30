#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filekezeles.h"
#include "debugmalloc.h"

void loadWordsFromFile(Node **head, const char *filename, int wordLen) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Nem sikerült megnyitni a fájlt");
        exit(1);
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == (size_t)wordLen)
            append(head, buffer);
    }

    fclose(file);
}