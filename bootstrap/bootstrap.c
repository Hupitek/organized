/*
** EPITECH PROJECT, 2026
** organized
** File description:
** bootstrap
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "bootstrap.h"

//clang bootstrap.c -Iinclude

int print_typed_value(void *data, type_t type)
{
    player_t *player;

    if (type == CHAR)
        printf("%c\n", *(char*)data);
    if (type == STRING)
        printf("%s\n", (char*)data);
    if (type == INTEGER)
        printf("%d\n", *(int*)data);
    if (type == PLAYER) {
        player = (player_t*)data;
        printf("%s\n%d\n", player->name, player->lvl);
    }
    return 0;
}

void push_to_list(linked_list_t **begin, void *data)
{
    linked_list_t *new_node = malloc(sizeof(linked_list_t));

    if (new_node == NULL)
        return;
    new_node->data = data;
    new_node->next = *begin;
    *begin = new_node;
}

void display_list(linked_list_t *begin, void (*disp_fct)())
{
    while(begin->next != NULL) {
        disp_fct(begin->data);
        begin = begin->next;
    }
}

void delete_in_list(linked_list_t **begin, void const *ref, int (*cmp_fct)())
{
    linked_list_t *node = *begin;
    linked_list_t *prev_node = NULL;

    while(node != ref) {
        prev_node = node;
        node = node->next;
    }
    if (node == *begin) {
        begin = &node->next;
        return;
    }
    prev_node->next = node->next;
    free(node);
}

int main(void)
{
    int nb = 3;
    char c = 'k';
    char *str = strdup("Jonathan");
    player_t player = {strdup("Nau"), 98};
    print_typed_value(&nb, INTEGER);
    print_typed_value(&c, CHAR);
    print_typed_value(str, STRING);
    print_typed_value(&player, PLAYER);
    return 0;
}
