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
    //printf("fonction id ========================================\n");
    if (r == 1) {
        if (node->id == leef->node->id) {
            return 2;
        }
        if (node->id > leef->node->id) {
            //printf("node id: %d > leef id: %d", node->id, leef->node->id);
            //printf("fin fonction id ========================================\n");
            return SUCCESS_EXIT;
        }
    } else {
        if (node->id == leef->node->id) {
            return 2;
        }
        if (node->id < leef->node->id) {
            //printf("node id: %d < leef id: %d", node->id, leef->node->id);
            //printf("fin fonction id ========================================\n");
            return SUCCESS_EXIT;
        }
    }
    //printf("fin fonction id ========================================\n");
    return SUCCESS_EXIT;
}

static
int compare_name(linked_list_t *node, tree_t *leef, int r)
{
    //printf("fonction name ========================================\n");
    if (r == 1) {
        if (my_strcmp(node->name, leef->node->name) == 0) {
            return 2;
        }
        if (my_strcmp(node->name, leef->node->name) > 0) {
            //printf("node name: %s > leef name: %s", node->name, leef->node->name);
            //printf("fin fonction name ========================================\n");
            return SUCCESS_EXIT;
        }
    } else {
        if (my_strcmp(node->name, leef->node->name) == 0) {
            return 2;
        }
        if (my_strcmp(node->name, leef->node->name) < 0) {
            //printf("node name: %s < leef name: %s", node->name, leef->node->name);
            //printf("fin fonction name ========================================\n");
            return SUCCESS_EXIT;
        }
    }
    //printf("fin fonction name ========================================\n");
    return ERROR_EXIT;
}

static
int compare_type(linked_list_t *node, tree_t *leef, int r)
{
    //printf("fonction type ========================================\n");
    if (r == 1) {
        if (my_strcmp(node->type, leef->node->type) == 0) {
            return ERROR_EXIT;
        }
        if (my_strcmp(node->type, leef->node->type) > 0) {
            //printf("node type: %s < leef type: %s", node->type, leef->node->type);
            //printf("fin fonction type ========================================\n");
            return SUCCESS_EXIT;
        }
    } else {
        if (my_strcmp(node->type, leef->node->type) == 0) {
            return ERROR_EXIT;
        }
        if (my_strcmp(node->type, leef->node->type) < 0) {
            //printf("node type: %s < leef type: %s", node->type, leef->node->type);
            //printf("fin fonction type ========================================\n");
            return SUCCESS_EXIT;
        }
    }
    //printf("fin fonction type ========================================\n");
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
    //printf("check r ===================================================\n");
    if (my_strcmp(arg, "-r") == 0) {
        //printf("arg == -r | r: %d\n", *r);
        if (*r == 1)
            *r = 0;
        else
            *r = 1;
    }
    //printf("fin check r ===================================================\n");
}

static
int check_type(linked_list_t *node, tree_t *leef, char *arg, int r)
{
    //printf("check type ===================================\n");
    //printf("node: %p && leef: %p\n", node, leef);
    for (int i = 0; tab[i].func != NULL; i++) {
        //printf("boucle for ==========================\n");
        if (my_strcmp(arg, tab[i].type) == 0) {
            //printf("type: %s\n", tab[i].type);
            //printf("va passer dans la bonne fonction compare\n");
            return tab[i].func(node, leef, r);
        }
        //printf("fin boucle for ==========================\n");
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
    int good = 0;

    for (int i = 0; arg[i] != NULL; i++) {
        //printf("boucle for ==========================\n");
        //printf("arg[i]: %s && r: %d\n", arg[i], r);
        if (arg[i + 1] != NULL) {
            check_r(arg[i + 1], &r);
            //printf("passe dans r | arg[i + 1]: %s && r: %d\n", arg[i + 1], r);
        }
        good = check_type(node, leef, arg[indice], r);
        if (good == SUCCESS_EXIT)
            return SUCCESS_EXIT;
        if (good == ERROR_EXIT)
            return ERROR_EXIT;
        if (r != temp)
            i++;
        r = temp;
        //printf("fin boucle for ==========================\n");
    }
    return ERROR_EXIT;
}
