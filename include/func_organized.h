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
void put_back(linked_list_t **begin, char *type, char *name, int id);
void display_list(linked_list_t *begin);
int len_list(linked_list_t *begin);
int find_higher_id(linked_list_t *begin);
void destroy_first(linked_list_t **begin);
void destroy_back(linked_list_t **begin);
void destroy_in_list(linked_list_t **begin, int id);
void tree(linked_list_t **begin, char **args);
void tree_type(linked_list_t **begin, int course);
void tree_name(linked_list_t **begin, int course);
void course_prefixe(tree_t **tree, linked_list_t **begin_list);
void course_sufixe(tree_t **tree, linked_list_t **begin_list);
int compare(linked_list_t *node, tree_t *leef, char **arg, int r);

#endif //!FUNC_ORGANIZED_H
