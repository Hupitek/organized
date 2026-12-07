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

    list = create_node("WIRE", "usb", 1);
    if (list == NULL)
        return ERROR_EXIT;
    put_back(&list, "SENSOR", "thermal sensor", 2);
    put_back(&list, "DEVICES", "radios", 3);
    display_list(list);
    destroy_first(&list);
    destroy_back(&list);
    printf("test\n");
    display_list(list);
    return SUCCESS_EXIT;
}

int main(void)
{
    organized();
    return 0;
}
