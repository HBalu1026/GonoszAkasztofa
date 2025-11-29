#ifndef LISTA_H
#define LISTA_H

typedef struct Node {
    char *word;
    struct Node *next;
} Node;

Node* createNode(const char *word);
void append(Node **head, const char *word);
void freeList(Node *head);

void printList(const Node *head);
void removeWordsContainingChar(Node **head, char ch);
/* Szűrés a tippelés alapján: megtartja a leggyakoribb pozíciós kombinációnak megfelelő szavakat
    és frissíti a `revealed` tömböt a megtalált pozíciókkal. */
void filterWordsByGuess(Node **head, char ch, int wordLen, char revealed[]);
#endif