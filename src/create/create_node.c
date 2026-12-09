/*
** EPITECH PROJECT, 2026
** organized
** File description:
** create_node
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"

linked_list_t *create_node(char *type, char *name, int id)
{
    linked_list_t *new_node = NULL;

    new_node = malloc(sizeof(linked_list_t));
    if (new_node == NULL)
        return NULL;
    new_node->type = my_strdup(type);
    new_node->name = my_strdup(name);
    new_node->id = id;
    new_node->next = NULL;
    return new_node;
}
