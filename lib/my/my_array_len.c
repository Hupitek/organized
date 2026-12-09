/*
** EPITECH PROJECT, 2026
** organized
** File description:
** my_array_len
*/

#include <stdlib.h>

int my_array_len(char **array)
{
    int res = 0;

    if (array == NULL)
        return 0;
    for (; array[res] != NULL; res++);
    return res;
}
