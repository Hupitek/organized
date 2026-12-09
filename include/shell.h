/*
** EPITECH PROJECT, 2026
** Setting Up Shell
** File description:
** shell.h, prototypes
*/

#ifndef SHELL_H
    #define SHELL_H
    #include "struct_organized.h"

// To be implemented
int add(organized_t *orga, char **args);
int del(organized_t *orga, char **args);
int sort(organized_t *orga, char **args);
int disp(organized_t *orga, char **args);

// Already implemented
int workshop_shell(void *data);

#endif /* SHELL_H */
