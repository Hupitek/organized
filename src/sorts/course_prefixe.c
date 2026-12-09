/*
** EPITECH PROJECT, 2026
** organized
** File description:
** course_prefixe
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "struct_tree.h"
#include "func_organized.h"

static
linked_list_t *one_leef(tree_t **begin)
{
    linked_list_t *temp = NULL;
    tree_t *current = *begin;

    temp = current->node;
    if (current->right != NULL)
        *begin = current->right;
    else
        *begin = NULL;
    free(current);
    return temp;
}

static
linked_list_t *get_leef(tree_t **begin)
{
    linked_list_t *temp = NULL;
    tree_t *current = *begin;
    tree_t *leef = NULL;

    if (current->left == NULL || current->right == NULL)
        return one_leef(begin);
    while (current->left != NULL) {
        leef = current;
        current = current->left;
    }
    temp = current->node;
    leef->left = current->right;
    free(current);
    return temp;
}

void course_prefixe(tree_t **tree, linked_list_t **begin_list)
{
    linked_list_t *first = NULL;
    linked_list_t *current = NULL;

    if (*tree == NULL)
        return;
    first = get_leef(tree);
    current = first;
    // printf("left: %p && right: %p\n", (*tree)->left, (*tree)->right);
    while (*tree != NULL) {
        current->next = get_leef(tree);
        // printf("test: %s\n", current->name);
        current = current->next;
    }
    current->next = NULL;
    *begin_list = first;
    return;
}
