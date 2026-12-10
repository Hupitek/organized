/*
** EPITECH PROJECT, 2026
** organized
** File description:
** my_string_is_alphanum
*/

#include "my.h"

int my_string_is_alphanum(char *string)
{
    for (int i = 0; string[i] != '\0'; i++) {
        if (my_str_is_alphnum(string[i]) == 0)
            return 0;
    }
    return 1;
}
