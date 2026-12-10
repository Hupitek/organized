/*
** EPITECH PROJECT, 2026
** organized
** File description:
** del
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "func_organized.h"
#include "../../lib/my/include/my.h"
#include "struct_organized.h"
#include "return_macro.h"

int del(organized_t *orga, char **args)
{
    if (my_array_len(args) <= 0)
        return ERROR_EXIT;
    for (int i = 0; args[i] != NULL; i++) {
        if (my_getnbr(args[i]) == 0 && args[i][0] != '0')
            return ERROR_EXIT;
    }
    for (int i = 0; args[i] != NULL; i++) {
        if (destroy_in_list(&orga->list, my_getnbr(args[i])) == ERROR_EXIT)
            return ERROR_EXIT;
    }
    return SUCCESS_EXIT;
}
