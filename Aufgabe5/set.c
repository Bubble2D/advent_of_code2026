#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <err.h>

typdef struct  {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

typdef struct {
    Node *root;
} Set;

bool insert(Set *this, int value) {
    Node **tree = &this->root;   
    if (*tree == NULL) {
        *tree = malloc(sizeof(Node));
        if (*tree == NULL) err(EXIT_FAILURE, "memory hard :(");
        (*tree)->value = value;
        (*tree)->left = (*tree)->right = NULL;
        return true;
    }

    Node *previous = NULL;
    Node *current  = *tree;
    while (current != NULL) {
        previous = current;
        if (current->value == value) return false;
        current = (value < current->value) ? current->left : current->right;
    }

    Node **slot = (value < previous->value) ? &previous->left : &previous->right;
    *slot = malloc(sizeof(Node));
    if (*slot == NULL) err(EXIT_FAILURE, "memory hard :(");
    (*slot)->value = value;
    (*slot)->left = (*slot)->right = NULL;

    return true;
}       

int SumOfSet(Set *this){
    return traverseSum(this->root);
}

int traverseSum(Node *temp){
    if (temp == NULL) return 0;
    return temp->value + SumOfSet(temp->left) + SumOfSet(temp->right);
}

void deleteSet(Set *this){
    // free memory
    Node **tree = this->root;

    
}