/*
** EPITECH PROJECT, 2026
** organized
** File description:
** disp
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "func_organized.h"
#include "../../lib/my/include/my.h"
#include "struct_organized.h"
#include "return_macro.h"

int disp(organized_t *orga, char **args)
{
    if (orga->list == NULL)
        return ERROR_EXIT;
    if (my_array_len(args) == 0) {
        display_list(orga->list);
        return SUCCESS_EXIT;
    } else
        return ERROR_EXIT;
}
