/*
** EPITECH PROJECT, 2026
** organized
** File description:
** display_list
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"

void display_list(linked_list_t *begin)
{
    linked_list_t *current = begin;

    while (current != NULL) {
        mini_printf("%s n°%d - ", current->type, current->id);
        my_putchar('"');
        my_putstr(current->name);
        my_putchar('"');
        my_putchar('\n');
        current = current->next;
    }
}
