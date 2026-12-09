/*
** EPITECH PROJECT, 2026
** organized
** File description:
** organized
*/

#include <stdlib.h>
#include <stdio.h>
#include "struct_linked_list.h"
// #include "libshell/shell.h"
#include "return_macro.h"
#include "func_organized.h"

int organized(void)
{
    linked_list_t *list = NULL;

    list = create_node("WIRE", "usb", 6);
    if (list == NULL)
        return ERROR_EXIT;
    put_back(&list, "SENSOR", "thermal sensor", 4);
    put_back(&list, "DEVICES", "radios", 12);
    display_list(list);
    printf("----------------------------\n");
    tree_name(&list, 0);
    display_list(list);
    return SUCCESS_EXIT;
}

int main(void)
{
    organized();
    return 0;
}
