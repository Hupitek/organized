/*
** EPITECH PROJECT, 2026
** organized
** File description:
** destroy_back
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"

void destroy_back(linked_list_t **begin)
{
    linked_list_t *current = *begin;

    if (*begin == NULL)
        return;
    if ((*begin)->next == NULL) {
        free((*begin)->type);
        free((*begin)->name);
        free(*begin);
        *begin = NULL;
        return;
    }
    while (current->next->next != NULL)
        current = current->next;
    free(current->next->type);
    free(current->next->name);
    free(current->next);
    current->next = NULL;
}
