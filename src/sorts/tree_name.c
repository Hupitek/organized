/*
** EPITECH PROJECT, 2026
** organized
** File description:
** tree_name
*/

#include <stdlib.h>
#include <stdio.h>
#include "../../lib/my/include/my.h"
#include "struct_linked_list.h"
#include "struct_tree.h"
#include "func_organized.h"

static
void fill_tree(tree_t **begin, linked_list_t *node)
{
    tree_t *current = *begin;

    while (current != NULL) {
        if (my_strcmp(node->name, current->node->name) < 0 && current->left == NULL) {
            printf("a\n");
            current->left = create_leef(node);
            return;
        }
        if (my_strcmp(node->name, current->node->name) < 0 && current->left != NULL) {
            printf("b\n");
            current = current->left;
        }
        if (my_strcmp(node->name, current->node->name) >= 0 && current->right == NULL) {
            printf("c\n");
            current->right = create_leef(node);
            return;
        }
        if (my_strcmp(node->name, current->node->name) >= 0 && current->right != NULL) {
            printf("d\n");
            current = current->right;
        }
    }
}

void tree_name(linked_list_t **begin, int course)
{
    linked_list_t *current = *begin;
    tree_t *tree = NULL;

    if (*begin == NULL)
        return;
    tree = create_leef(current);
    current = current->next;
    while (current != NULL) {
        fill_tree(&tree, current);
        current = current->next;
    }
    if (course == 1)
        course_sufixe(&tree, begin);
    else
        course_prefixe(&tree, begin);
}
