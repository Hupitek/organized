/*
** EPITECH PROJECT, 2026
** organized
** File description:
** display_list
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"

void display_list(linked_list_t *begin)
{
    linked_list_t *current = begin;

    while (current != NULL) {
        printf("Type: %s, Name: %s, ID: %d, Next: %p\n", current->type, current->name, current->id, current->next);
        current = current->next;
    }
}
