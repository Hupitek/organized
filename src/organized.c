/*
** EPITECH PROJECT, 2026
** organized
** File description:
** organized
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
#include "shell.h"
#include "return_macro.h"
#include "func_organized.h"
#include "struct_organized.h"

int organized(void)
{
    organized_t orga;

    orga.list = NULL;
    orga.id = 0;
    if (workshop_shell(&orga) == ERROR_EXIT)
        return ERROR_EXIT;
    while (orga.list != NULL)
        destroy_back(&orga.list);
    return SUCCESS_EXIT;
}

int main(void)
{
    if (organized() == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
