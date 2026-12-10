/*
** EPITECH PROJECT, 2026
** organized
** File description:
** sort
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "func_organized.h"
#include "../../lib/my/include/my.h"
#include "struct_organized.h"
#include "return_macro.h"

static
int check_arg(char *type)
{
    char *tab[] = {
        "ID",
        "NAME",
        "TYPE",
        "-r",
        NULL};

    for (int i = 0; tab[i] != NULL; i++) {
        if (my_strcmp(type, tab[i]) == 0)
            return SUCCESS_EXIT;
    }
    return ERROR_EXIT;
}

int sort(organized_t *orga, char **args)
{
    if (my_array_len(args) == 0)
        return ERROR_EXIT;
    for (int i = 0; args[i] != NULL; i++) {
        if (check_arg(args[i]) == ERROR_EXIT)
            return ERROR_EXIT;
    }
    tree(&orga->list, args);
    return SUCCESS_EXIT;
}
