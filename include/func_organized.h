/*
** EPITECH PROJECT, 2026
** organized
** File description:
** func_organized
*/

#ifndef FUNC_ORGANIZED_H_
    #define FUNC_ORGANIZED_H_
    #include "struct_linked_list.h"
    #include "struct_tree.h"

linked_list_t *create_node(char *type, char *name, int id);
tree_t *create_leef(linked_list_t *node);
void put_front(linked_list_t **begin, char *type, char *name, int id);
void display_list(linked_list_t *begin);
void destroy_first(linked_list_t **begin);
void destroy_back(linked_list_t **begin);
int destroy_in_list(linked_list_t **begin, int id);
void tree(linked_list_t **begin, char **args);
void course_prefixe(tree_t **tree, linked_list_t **begin_list);
int compare(linked_list_t *node, tree_t *leef, char **arg, int r);
int organized(void);

#endif //!FUNC_ORGANIZED_H
