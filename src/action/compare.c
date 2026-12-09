/*
** EPITECH PROJECT, 2026
** organized
** File description:
** compare
*/

#include <stdlib.h>
#include "struct_linked_list.h"
#include "struct_tree.h"
#include "func_organized.h"
#include "return_macro.h"
#include "../../lib/my/include/my.h"
#include "struct_func_compare.h"

static
int compare_id(linked_list_t *a, linked_list_t *b)
{
    if (a->id < b->id)
        return -1;
    if (a->id > b->id)
        return 1;
    return SUCCESS_EXIT;
}

static
int compare_name(linked_list_t *a, linked_list_t *b)
{
    return my_strcmp(a->name, b->name);
}

static
int compare_type(linked_list_t *a, linked_list_t *b)
{
    return my_strcmp(a->type, b->type);
}

static
int compare_arg(linked_list_t *a, linked_list_t *b, char *arg)
{
    const func_compare_t tab[] = {
        {&compare_id, "ID"},
        {&compare_name, "NAME"},
        {&compare_type, "TYPE", },
        {NULL, NULL}
    };

    for (int i = 0; tab[i].name != NULL; i++) {
        if (my_strcmp(arg, tab[i].name) == 0)
            return tab[i].func(a, b);
    }
    return SUCCESS_EXIT;
}

int compare(linked_list_t *node, tree_t *leef, char **arg, int r)
{
    int res = 0;

    for (int i = 0; arg != NULL && arg[i] != NULL && res == 0; i++) {
        res = compare_arg(node, leef->node, arg[i]);
        if (res != 0 && arg[i + 1] != NULL && my_strcmp(arg[i + 1], "-r") == 0)
            res = -res;
    }
    if (r == 0 && res < 0)
        return SUCCESS_EXIT;
    if (r == 1 && res >= 0)
        return SUCCESS_EXIT;
    return ERROR_EXIT;
}
