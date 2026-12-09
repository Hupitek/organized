/*
** EPITECH PROJECT, 2026
** organized
** File description:
** course_sufixe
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
    if (current->left != NULL)
        *begin = current->left;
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

    if (current->right == NULL || current->left == NULL)
        return one_leef(begin);
    while (current->right != NULL) {
        leef = current;
        current = current->right;
    }
    temp = current->node;
    leef->right = current->left;
    free(current);
    return temp;
}

void course_sufixe(tree_t **tree, linked_list_t **begin_list)
{
    linked_list_t *first = NULL;
    linked_list_t *current = NULL;

    if (*tree == NULL)
        return;
    first = get_leef(tree);
    current = first;
    while (*tree != NULL) {
        current->next = get_leef(tree);
        current = current->next;
    }
    current->next = NULL;
    *begin_list = first;
    return;
}
