/*
** EPITECH PROJECT, 2026
** organized
** File description:
** struct_bst
*/

#ifndef STRUCT_BST_H_
    #define STRUCT_BST_H_
    #include "struct_linked_list.h"

typedef struct tree_s {
    linked_list_t *node;
    struct tree_s *left;
    struct tree_s *right;
} tree_t;

#endif /* !STRUCT_BST_H_ */
