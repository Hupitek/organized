/*
** EPITECH PROJECT, 2026
** organized
** File description:
** struct_linked_list
*/

#ifndef STRUCT_LINKED_LIST_H_
    #define STRUCT_LINKED_LIST_H_

typedef struct linked_list_s {
    char *type;
    char *name;
    int id;
    struct linked_list_s *next;
} linked_list_t;

#endif /* !STRUCT_LINKED_LIST_H_ */
