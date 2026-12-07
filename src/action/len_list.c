/*
** EPITECH PROJECT, 2026
** organized
** File description:
** len_list
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"

int len_list(linked_list_t *begin)
{
    linked_list_t *current = begin;
    int res = 0;

    while (current != NULL) {
        res++;
        current = current->next;
    }
    return res;
}
