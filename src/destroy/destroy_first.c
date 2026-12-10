/*
** EPITECH PROJECT, 2026
** organized
** File description:
** destroy_first
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"

void destroy_first(linked_list_t **begin)
{
    linked_list_t *temp = *begin;

    if (*begin == NULL)
        return;
    *begin = (*begin)->next;
    free(temp->name);
    free(temp->type);
    free(temp);
}
