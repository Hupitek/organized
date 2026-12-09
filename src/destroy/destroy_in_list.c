/*
** EPITECH PROJECT, 2026
** organized
** File description:
** destroy_in_list
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"
#include "func_organized.h"

static
void display_element(linked_list_t *node)
{
    mini_printf("%s n°%d - ", node->type, node->id);
    my_putchar('"');
    my_putstr(node->name);
    my_putchar('"');
    mini_printf(" deleted.\n");
}

void destroy_in_list(linked_list_t **begin, int id)
{
    linked_list_t *current = *begin;
    linked_list_t *temp = NULL;

    if (id < 0 || *begin == NULL)
        return;
    if ((*begin)->id == id) {
        destroy_first(begin);
        return;
    }
    while (current->next != NULL && current->next->id != id)
        current = current->next;
    if (current->next == NULL)
        return;
    temp = current->next;
    current->next = current->next->next;
    display_element(temp);
    free(temp);
}
