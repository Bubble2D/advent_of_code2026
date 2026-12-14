#include <stdio.h>
#include <stdlib.h>

typedef struct crate {
  int ID;
  int count;
  struct crate *next;
} crate;

crate *head = NULL;
crate *current = NULL;

void insert_crate(int ID);
crate *pop_biggest(void);

int main() {
    FILE *fp = fopen("./input.txt", "r");
    if (fp == NULL) {
        perror("Fehler beim Öffnen");
        exit(EXIT_FAILURE);
    }

    int ID = 0;
    while (fscanf(fp, "%d", &ID) == 1) {
        insert_crate(ID);
    }
    fclose(fp);

    /*
    current = head;
    while (current->next != NULL){
      if (current->count >= 5) printf("ID|%d|count|%d\n", current->ID, current->count);
      current = current->next;
    }
    */

    long long result = 1;
    for (int i = 0; i < 3; i++) {
        crate *top = pop_biggest();
        printf("ID: %d (count: %d)\n", top->ID, top->count);
          if (top != NULL) {
              result *= top->ID;
            free(top);
        }
    }

    printf("Numb: %lld\n", result);

    while (head != NULL) {
        crate *tmp = head;
        head = head->next;
        free(tmp);
    }

    return 0;
}

crate *pop_biggest(void) {
    if (head == NULL) return NULL;

    crate *biggest = head;
    crate *before_biggest = NULL;
    crate *prev = head;

    while (prev->next != NULL) {
        if (prev->next->count > biggest->count) {
            biggest = prev->next;
            before_biggest = prev;
        }
        prev = prev->next;
    }

    if (before_biggest == NULL) {
        head = biggest->next;
    } else {
        before_biggest->next = biggest->next;
    }
    biggest->next = NULL;

    return biggest;
}

void insert_crate(int ID) {
    if (head == NULL) {
        head = malloc(sizeof(crate));
        if (head == NULL) exit(EXIT_FAILURE);
        head->ID = ID;
        head->count = 1;
        head->next = NULL;
        current = head;
        return;
    }

    current = head;
    if (current->ID == ID) {
        current->count++;
        return;
    }

    crate *previous = current;
    while (previous->next != NULL && previous->next->ID != ID) {
        previous = previous->next;
    }

    if (previous->next == NULL) {
        crate *new_node = malloc(sizeof(crate));
        if (new_node == NULL) exit(EXIT_FAILURE);
        new_node->ID = ID;
        new_node->count = 1;
        new_node->next = NULL;
        previous->next = new_node;
        current = new_node;
    } else {
        previous->next->count++;
        current = previous->next;
    }
}
