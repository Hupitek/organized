/*
** EPITECH PROJECT, 2026
** organized
** File description:
** add
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "func_organized.h"
#include "../../lib/my/include/my.h"
#include "struct_organized.h"
#include "return_macro.h"

static
int check_type(char *type)
{
    char *tab[] = {
        "ACTUATOR",
        "DEVICE",
        "PROCESSOR",
        "SENSOR",
        "WIRE",
        NULL};

    for (int i = 0; tab[i] != NULL; i++) {
        if (my_strcmp(type, tab[i]) == 0)
            return SUCCESS_EXIT;
    }
    return ERROR_EXIT;
}

int add(organized_t *orga, char **args)
{
    if (my_array_len(args) == 0)
        return ERROR_EXIT;
    if ((my_array_len(args)) % 2 != 0 && my_array_len(args) > 1)
        return ERROR_EXIT;
    for (int i = 0; args[i] != NULL && args[i + 1] != NULL; i += 2) {
        if (check_type(args[i]) == ERROR_EXIT)
            return ERROR_EXIT;
        if (my_string_is_alphanum(args[i + 1]) == 0)
            return ERROR_EXIT;
    }
    for (int i = 0; args[i] != NULL && args[i + 1] != NULL; i += 2) {
        put_front(&orga->list, args[i], args[i + 1], orga->id);
        orga->id += 1;
    }
    return SUCCESS_EXIT;
}
