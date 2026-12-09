/*
** EPITECH PROJECT, 2026
** organized
** File description:
** compare
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "struct_tree.h"
#include "func_organized.h"
#include "return_macro.h"
#include "../../lib/my/include/my.h"
#include "struct_func_compare.h"

static
int compare_id(linked_list_t *node, tree_t *leef, int r)
{
    if (r == 1) {
        if (node->id > leef->node->id)
            return SUCCESS_EXIT;
    } else {
        if (node->id < leef->node->id)
            return SUCCESS_EXIT;
    }
    return ERROR_EXIT;
}

static
int compare_name(linked_list_t *node, tree_t *leef, int r)
{
    if (r == 1) {
        if (my_strcmp(node->name, leef->node->name) > 0)
            return SUCCESS_EXIT;
    } else {
        if (my_strcmp(node->name, leef->node->name) < 0)
            return SUCCESS_EXIT;
    }
    return ERROR_EXIT;
}

static
int compare_type(linked_list_t *node, tree_t *leef, int r)
{
    if (r == 1) {
        if (my_strcmp(node->type, leef->node->type) > 0)
            return SUCCESS_EXIT;
    } else {
        if (my_strcmp(node->type, leef->node->type) < 0)
            return SUCCESS_EXIT;
    }
    return ERROR_EXIT;
}

func_compare_t const tab[] = {
    {&compare_id, "ID"},
    {&compare_name, "NAME"},
    {&compare_type, "TYPE"},
    {NULL, 0}
};

static
void check_r(char *arg, int *r)
{
    if (my_strcmp(arg, "-r") == 0) {
        printf("test2\n");
        if (*r == 1)
            *r = 0;
        else
            *r = 1;
    }
}

static
int check_type(linked_list_t *node, tree_t *leef, char *arg, int r)
{
    for (int i = 0; tab[i].func != NULL; i++) {
        if (my_strcmp(arg, tab[i].type) == 0)
            return tab[i].func(node, leef, r);
    }
    return ERROR_EXIT;
}

// int compare(linked_list_t *node, tree_t *leef, char **arg, int r)
// {
//     int indice = 0;
//     int temp = r;

//     for (; arg[indice] != NULL; indice++) {
//         if (arg[indice + 1] != NULL)
//             check_r(arg[indice + 1], &r);
//         if (check_type(node, leef, arg[indice], r) == SUCCESS_EXIT)
//             return SUCCESS_EXIT;
//         r = temp;
//     }
//     return ERROR_EXIT;
// }

int compare(linked_list_t *node, tree_t *leef, char **arg, int r)
{
    int indice = 0;
    int temp = r;

    for (int i = 0; arg[i] != NULL; i++) {
        if (arg[i + 1] != NULL)
            check_r(arg[i + 1], &r);
        if (check_type(node, leef, arg[indice], r) == SUCCESS_EXIT) {
            printf("test1\n");
            return SUCCESS_EXIT;
        }
        if (r != temp)
            i++;
        r = temp;
    }
    return ERROR_EXIT;
}