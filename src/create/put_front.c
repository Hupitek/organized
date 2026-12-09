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
#include "../../lib/my/include/my.h"

static
void display_element(linked_list_t *node)
{
    mini_printf("%s n°%d - ", node->type, node->id);
    my_putchar('"');
    my_putstr(node->name);
    my_putchar('"');
    mini_printf(" added.\n");
}

void put_front(linked_list_t **begin, char *type, char *name, int id)
{
    linked_list_t *new_node = create_node(type, name, id);

    new_node->next = *begin;
    *begin = new_node;
    display_element(new_node);
}
