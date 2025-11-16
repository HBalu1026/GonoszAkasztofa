#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

Node* createNode(const char *word) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("Memóriafoglalás sikertelen");
        exit(1);
    }
    newNode->word = strdup(word);
    newNode->next = NULL;
    return newNode;
}

void append(Node **head, const char *word) {
    Node *newNode = createNode(word);
    if (*head == NULL) {
        *head = newNode;
        return;
    }

    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
}

void freeList(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

void printList(const Node *head) {
    const Node *current = head;

    if (current == NULL) {
        printf("A lista üres.\n");
        return;
    }

    printf("Beolvasott szavak:\n");
    while (current != NULL) {
        printf("%s\n", current->word);
        current = current->next;
    }
}