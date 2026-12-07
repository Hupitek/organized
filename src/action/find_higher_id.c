/*
** EPITECH PROJECT, 2026
** organized
** File description:
** find_higher_id
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "../../lib/my/include/my.h"

int find_higher_id(linked_list_t *begin)
{
    linked_list_t *current = begin;
    int res = 0;

    while (current != NULL) {
        if (current->id > res)
            res = current->id;
        current = current->next;
    }   
    return res;
}
