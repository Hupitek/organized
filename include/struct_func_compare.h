/*
** EPITECH PROJECT, 2026
** organized
** File description:
** struct_func_compare
*/

#ifndef STRUCT_FUNC_COMPARE_H_
    #define STRUCT_FUNC_COMPARE_H_
    #include "struct_linked_list.h"
    #include "struct_tree.h"

typedef struct func_compare_s {
    int(*func)(linked_list_t *node, tree_t *leef, int r);
    char *type;
} func_compare_t;

#endif /* !STRUCT_FUNC_COMPARE_H_ */
