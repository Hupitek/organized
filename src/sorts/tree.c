/*
** EPITECH PROJECT, 2026
** organized
** File description:
** tree
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "struct_tree.h"
#include "func_organized.h"
#include "return_macro.h"

static
void fill_tree(tree_t **begin, linked_list_t *node, char **args)
{
    tree_t *current = *begin;

    while (current != NULL) {
        printf("compare: %d && left: %p && right: %p\n", compare(node, current, args, 0), current->left, current->right);
        if (compare(node, current, args, 0) == 0 && current->left == NULL) {
            current->left = create_leef(node);
            return;
        }
        if (compare(node, current, args, 0) == 0 && current->left != NULL) {
            current = current->left;
        }
        if (compare(node, current, args, 1) == 0 && current->right == NULL) {
            current->right = create_leef(node);
            return;
        }
        if (compare(node, current, args, 1) == 0 && current->right != NULL) {
            current = current->right;
        }
    }
}

void tree(linked_list_t **begin, char **args)
{
    linked_list_t *current = *begin;
    tree_t *tree = NULL;

    if (*begin == NULL)
        return;
    tree = create_leef(current);
    current = current->next;
    while (current != NULL) {
        fill_tree(&tree, current, args);
        current = current->next;
    }
    course_prefixe(&tree, begin);
}
