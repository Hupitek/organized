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

int sort(organized_t *orga, char **args)
{
    tree(&orga->list, args);
    return SUCCESS_EXIT;
}
