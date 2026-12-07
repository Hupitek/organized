/*
** EPITECH PROJECT, 2026
** organized
** File description:
** create_leef
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "struct_tree.h"

tree_t *create_leef(linked_list_t *node)
{
    tree_t *leef = NULL;

    leef = malloc(sizeof(tree_t));
    if (leef == NULL)
        return NULL;
    leef->node = node;
    leef->left = NULL;
    leef->right = NULL;
    return leef;
}
