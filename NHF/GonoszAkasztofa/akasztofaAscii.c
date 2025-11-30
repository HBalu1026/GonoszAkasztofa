#include "akasztofaAscii.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "debugmalloc.h"

#define AKASZTOFA_PATH "akasztofa/akasztofaAscii.txt"

/* A fájl betöltése és a #-sorok alapján a szakaszok előállítása.
   A belső tömb indextől (0) megfeleltethető a fájlban található #1..#N számozásnak úgy,
   hogy `headers[0]` tartalmazza a `#1`-hez tartozó szöveget, `headers[1]` a `#2`-höz stb.
*/
static char **headers = NULL;
static int header_count = -1;

static void load_headers(void) {
    if (header_count != -1) return; /* már betöltve */

    FILE *f = fopen(AKASZTOFA_PATH, "rb");
    if (!f) {
        header_count = 0;
        return;
    }

    fseek(f, 0, SEEK_END);
    long fsz = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = (char*)malloc((size_t)fsz + 1);
    if (!buf) {
        fclose(f);
        header_count = 0;
        return;
    }
    size_t r = fread(buf, 1, (size_t)fsz, f);
    buf[r] = '\0';
    fclose(f);

    /* Felosztjuk a fájlt szakaszokra: az első szakasz a fájl elejétől az első '#' előtti rész (esetleg üres),
       majd minden '#' kezdetű blokk külön szakasz. Így az első szakasz indexe 0 lesz (kezdeti ábra). */
    int alloc = 8;
    headers = (char**)malloc(sizeof(char*) * alloc);
    if (!headers) { free(buf); header_count = 0; return; }
    header_count = 0;

    char *first_hash = NULL;
    for (char *q = buf; *q; ++q) {
        if (*q == '#') {
            if (q == buf || *(q-1) == '\n') { first_hash = q; break; }
        }
    }

    /* Ha van előtte szöveg (pl. 'alap:'), azt külön szakaszként adjuk hozzá (index 0) */
    char *start = buf;
    if (first_hash && first_hash != buf) {
        size_t len0 = (size_t)(first_hash - buf);
        char *seg0 = (char*)malloc(len0 + 1);
        if (seg0) {
            memcpy(seg0, buf, len0);
            seg0[len0] = '\0';
            headers[header_count++] = seg0;
        }
        start = first_hash;
    } else if (!first_hash) {
        /* nincs '#', az egész fájl egy szakasz */
        size_t len0 = (size_t)r;
        char *seg0 = (char*)malloc(len0 + 1);
        if (seg0) {
            memcpy(seg0, buf, len0);
            seg0[len0] = '\0';
            headers[header_count++] = seg0;
        }
        free(buf);
        return;
    }

    /* most start az első # pozíciója (vagy buf, ha az első char '#') */
    char *p = start;
    while (*p) {
        /* p a '#' pozíciójára mutat */
        char *next_hash = NULL;
        for (char *q = p + 1; *q; ++q) {
            if (*q == '#') {
                if (*(q-1) == '\n') { next_hash = q; break; }
            }
        }
        char *end = next_hash ? next_hash - 1 : buf + r - 1;
        /* copy from p to end */
        size_t len = (size_t)(end - p + 1);
        char *seg = (char*)malloc(len + 1);
        if (!seg) break;
        memcpy(seg, p, len);
        seg[len] = '\0';
        if (header_count >= alloc) {
            alloc *= 2;
            char **tmp = (char**)realloc(headers, sizeof(char*) * alloc);
            if (!tmp) break;
            headers = tmp;
        }
        headers[header_count++] = seg;
        if (!next_hash) break;
        p = next_hash;
    }

    free(buf);
}

void print_akasztofa_case(int n) {
    load_headers();
    if (header_count <= 0) { printf("Vesztettel\n"); return; }
    if (n < 0 || n >= header_count) {
        printf("Vesztettel\n");
        return;
    }
    /* Kiírjuk a hibák számát (n 0-al kezdődik), majd a blokk tartalmát.
       Ha a blokk egy fejlécsorral (#...) kezdődik, azt kihagyjuk, mert
       a saját "Hibák száma: n" sort írjuk helyette. */
    if (n < 11)
    {
        printf("Hibak szama: %d/11\n\n", n);
    }
    char *blk = headers[n];
    if (blk == NULL) return;
    char *p = blk;
    if (*p == '#') {
        char *nl = strchr(p, '\n');
        if (nl) p = nl + 1; else p = "";
    }
    fputs(p, stdout);
    printf("\n");
}

int get_akasztofa_max_case(void) {
    load_headers();
    return header_count;
}
