/*
** EPITECH PROJECT, 2026
** organized
** File description:
** put_back
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "func_organized.h"

void put_front(linked_list_t **begin, char *type, char *name, int id)
{
    linked_list_t *new_node = create_node(type, name, id);

    new_node->next = *begin;
    *begin = new_node;
}
