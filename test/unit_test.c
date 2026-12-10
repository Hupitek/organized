#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "func_organized.h"
#include "return_macro.h"
#include "shell.h"
#include "struct_linked_list.h"
#include "struct_organized.h"
#include "struct_tree.h"

static void quiet(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static void quiet_input(const char *commands)
{
    FILE *file = tmpfile();

    fputs(commands, file);
    rewind(file);
    dup2(fileno(file), STDIN_FILENO);
}

static linked_list_t *build_list(void)
{
    linked_list_t *list = NULL;

    put_front(&list, "WIRE", "c", 0);
    put_front(&list, "DEVICE", "b", 1);
    put_front(&list, "SENSOR", "a", 2);
    return list;
}

static organized_t build_organized(void)
{
    organized_t orga;

    orga.list = NULL;
    orga.id = 0;
    return orga;
}

Test(create_node, sets_type)
{
    linked_list_t *node = create_node("WIRE", "cable", 4);

    cr_assert_str_eq(node->type, "WIRE");
}

Test(create_node, sets_name)
{
    linked_list_t *node = create_node("WIRE", "cable", 4);

    cr_assert_str_eq(node->name, "cable");
}

Test(create_node, sets_id)
{
    linked_list_t *node = create_node("WIRE", "cable", 4);

    cr_assert_eq(node->id, 4);
}

Test(create_node, next_is_null)
{
    linked_list_t *node = create_node("WIRE", "cable", 4);

    cr_assert_null(node->next);
}

Test(create_node, copies_strings)
{
    char name[] = "cable";
    linked_list_t *node = create_node("WIRE", name, 4);

    cr_assert_neq(node->name, name);
}

Test(create_leef, sets_node)
{
    linked_list_t *node = create_node("WIRE", "cable", 4);
    tree_t *leef = create_leef(node);

    cr_assert_eq(leef->node, node);
}

Test(create_leef, children_are_null)
{
    tree_t *leef = create_leef(NULL);

    cr_assert_null(leef->left);
    cr_assert_null(leef->right);
}

Test(put_front, adds_first, .init = quiet)
{
    linked_list_t *list = NULL;

    put_front(&list, "WIRE", "cable", 0);
    cr_assert_str_eq(list->name, "cable");
}

Test(put_front, keeps_old_next, .init = quiet)
{
    linked_list_t *list = NULL;

    put_front(&list, "WIRE", "one", 0);
    put_front(&list, "DEVICE", "two", 1);
    cr_assert_str_eq(list->next->name, "one");
}

Test(put_front, displays_message, .init = quiet)
{
    linked_list_t *list = NULL;

    put_front(&list, "WIRE", "cable", 0);
    cr_assert_stdout_eq_str("WIRE n°0 - \"cable\" added.\n");
}

Test(display_list, empty_list, .init = quiet)
{
    display_list(NULL);
    cr_assert_stdout_eq_str("");
}

Test(display_list, one_node, .init = quiet)
{
    linked_list_t *list = create_node("SENSOR", "temp", 3);

    display_list(list);
    cr_assert_stdout_eq_str("SENSOR n°3 - \"temp\"\n");
}

Test(display_list, two_nodes, .init = quiet)
{
    linked_list_t *list = create_node("SENSOR", "temp", 3);

    list->next = create_node("WIRE", "cable", 4);
    display_list(list);
    cr_assert_stdout_eq_str("SENSOR n°3 - \"temp\"\nWIRE n°4 - \"cable\"\n");
}

Test(destroy_first, null_list)
{
    linked_list_t *list = NULL;

    destroy_first(&list);
    cr_assert_null(list);
}

Test(destroy_first, single_node)
{
    linked_list_t *list = create_node("WIRE", "cable", 0);

    destroy_first(&list);
    cr_assert_null(list);
}

Test(destroy_first, moves_begin, .init = quiet)
{
    linked_list_t *list = build_list();

    destroy_first(&list);
    cr_assert_eq(list->id, 1);
}

Test(destroy_back, null_list)
{
    linked_list_t *list = NULL;

    destroy_back(&list);
    cr_assert_null(list);
}

Test(destroy_back, single_node)
{
    linked_list_t *list = create_node("WIRE", "cable", 0);

    destroy_back(&list);
    cr_assert_null(list);
}

Test(destroy_back, removes_last, .init = quiet)
{
    linked_list_t *list = build_list();

    destroy_back(&list);
    cr_assert_null(list->next->next);
}

Test(destroy_back, keeps_first, .init = quiet)
{
    linked_list_t *list = build_list();

    destroy_back(&list);
    cr_assert_eq(list->id, 2);
}

Test(destroy_in_list, negative_id)
{
    linked_list_t *list = create_node("WIRE", "cable", 0);

    cr_assert_eq(destroy_in_list(&list, -1), ERROR_EXIT);
}

Test(destroy_in_list, empty_list)
{
    linked_list_t *list = NULL;

    cr_assert_eq(destroy_in_list(&list, 0), ERROR_EXIT);
}

Test(destroy_in_list, first_node, .init = quiet)
{
    linked_list_t *list = build_list();

    cr_assert_eq(destroy_in_list(&list, 2), SUCCESS_EXIT);
    cr_assert_eq(list->id, 1);
}

Test(destroy_in_list, first_node_message, .init = quiet)
{
    linked_list_t *list = create_node("WIRE", "usb", 0);

    destroy_in_list(&list, 0);
    cr_assert_stdout_eq_str("WIRE n°0 - \"usb\" deleted.\n");
}

Test(destroy_in_list, middle_node, .init = quiet)
{
    linked_list_t *list = build_list();

    cr_assert_eq(destroy_in_list(&list, 1), SUCCESS_EXIT);
    cr_assert_eq(list->next->id, 0);
}

Test(destroy_in_list, last_node, .init = quiet)
{
    linked_list_t *list = build_list();

    cr_assert_eq(destroy_in_list(&list, 0), SUCCESS_EXIT);
    cr_assert_null(list->next->next);
}

Test(destroy_in_list, unknown_id, .init = quiet)
{
    linked_list_t *list = build_list();

    cr_assert_eq(destroy_in_list(&list, 42), ERROR_EXIT);
}

Test(destroy_in_list, displays_message, .init = quiet)
{
    linked_list_t *list = build_list();

    destroy_in_list(&list, 1);
    cr_assert_stdout_eq_str("WIRE n°0 - \"c\" added.\nDEVICE n°1 - \"b\" added.\nSENSOR n°2 - \"a\" added.\nDEVICE n°1 - \"b\" deleted.\n");
}

Test(compare, id_smaller)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));
    char *args[] = {"ID", NULL};

    cr_assert_eq(compare(a, leef, args, 0), SUCCESS_EXIT);
}

Test(compare, id_bigger)
{
    linked_list_t *a = create_node("WIRE", "a", 3);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));
    char *args[] = {"ID", NULL};

    cr_assert_eq(compare(a, leef, args, 0), ERROR_EXIT);
}

Test(compare, id_bigger_right)
{
    linked_list_t *a = create_node("WIRE", "a", 3);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));
    char *args[] = {"ID", NULL};

    cr_assert_eq(compare(a, leef, args, 1), SUCCESS_EXIT);
}

Test(compare, id_smaller_right)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));
    char *args[] = {"ID", NULL};

    cr_assert_eq(compare(a, leef, args, 1), ERROR_EXIT);
}

Test(compare, name_smaller)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "b", 1));
    char *args[] = {"NAME", NULL};

    cr_assert_eq(compare(a, leef, args, 0), SUCCESS_EXIT);
}

Test(compare, type_smaller)
{
    linked_list_t *a = create_node("DEVICE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "a", 1));
    char *args[] = {"TYPE", NULL};

    cr_assert_eq(compare(a, leef, args, 0), SUCCESS_EXIT);
}

Test(compare, reversed)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));
    char *args[] = {"ID", "-r", NULL};

    cr_assert_eq(compare(a, leef, args, 0), ERROR_EXIT);
}

Test(compare, second_key_breaks_tie)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "b", 2));
    char *args[] = {"TYPE", "NAME", NULL};

    cr_assert_eq(compare(a, leef, args, 0), SUCCESS_EXIT);
}

Test(compare, unknown_key)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));
    char *args[] = {"UNKNOWN", NULL};

    cr_assert_eq(compare(a, leef, args, 0), ERROR_EXIT);
}

Test(compare, null_args)
{
    linked_list_t *a = create_node("WIRE", "a", 1);
    tree_t *leef = create_leef(create_node("WIRE", "a", 2));

    cr_assert_eq(compare(a, leef, NULL, 1), SUCCESS_EXIT);
}

Test(add, one_element, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"WIRE", "cable", NULL};

    cr_assert_eq(add(&orga, args), SUCCESS_EXIT);
    cr_assert_str_eq(orga.list->name, "cable");
}

Test(add, increments_id, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"WIRE", "cable", NULL};

    add(&orga, args);
    cr_assert_eq(orga.id, 1);
}

Test(add, two_elements, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"WIRE", "cable", "SENSOR", "temp", NULL};

    cr_assert_eq(add(&orga, args), SUCCESS_EXIT);
    cr_assert_eq(orga.id, 2);
}

Test(add, invalid_type, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"BANANA", "cable", NULL};

    cr_assert_eq(add(&orga, args), ERROR_EXIT);
}

Test(add, odd_arguments, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"WIRE", "cable", "SENSOR", NULL};

    cr_assert_eq(add(&orga, args), ERROR_EXIT);
}

Test(add, no_arguments, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {NULL};

    cr_assert_eq(add(&orga, args), SUCCESS_EXIT);
    cr_assert_null(orga.list);
}

Test(del, no_arguments)
{
    organized_t orga = build_organized();
    char *args[] = {NULL};

    cr_assert_eq(del(&orga, args), ERROR_EXIT);
}

Test(del, not_a_number)
{
    organized_t orga = build_organized();
    char *args[] = {"abc", NULL};

    cr_assert_eq(del(&orga, args), ERROR_EXIT);
}

Test(del, id_zero, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"0", NULL};

    orga.list = create_node("WIRE", "cable", 0);
    cr_assert_eq(del(&orga, args), SUCCESS_EXIT);
    cr_assert_null(orga.list);
}

Test(del, unknown_id, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"7", NULL};

    orga.list = build_list();
    cr_assert_eq(del(&orga, args), ERROR_EXIT);
}

Test(del, several_ids, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"1", "0", NULL};

    orga.list = build_list();
    cr_assert_eq(del(&orga, args), SUCCESS_EXIT);
    cr_assert_null(orga.list->next);
}

Test(disp, no_arguments, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {NULL};

    orga.list = create_node("WIRE", "cable", 0);
    cr_assert_eq(disp(&orga, args), SUCCESS_EXIT);
    cr_assert_stdout_eq_str("WIRE n°0 - \"cable\"\n");
}

Test(disp, empty_list, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {NULL};

    cr_assert_eq(disp(&orga, args), ERROR_EXIT);
}

Test(disp, with_arguments, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"ID", NULL};

    orga.list = create_node("WIRE", "cable", 0);
    cr_assert_eq(disp(&orga, args), ERROR_EXIT);
}

Test(sort, empty_list)
{
    organized_t orga = build_organized();
    char *args[] = {"ID", NULL};

    cr_assert_eq(sort(&orga, args), SUCCESS_EXIT);
    cr_assert_null(orga.list);
}

Test(sort, unknown_tag, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"BANANA", NULL};

    orga.list = build_list();
    cr_assert_eq(sort(&orga, args), ERROR_EXIT);
}

Test(sort, unknown_tag_keeps_list, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"ID", "BANANA", NULL};

    orga.list = build_list();
    sort(&orga, args);
    cr_assert_eq(orga.list->id, 2);
}

Test(sort, lowercase_tag, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"name", NULL};

    orga.list = build_list();
    cr_assert_eq(sort(&orga, args), ERROR_EXIT);
}

Test(sort, no_tag, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {NULL};

    orga.list = build_list();
    cr_assert_eq(sort(&orga, args), SUCCESS_EXIT);
}

Test(sort, by_id, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"ID", NULL};

    orga.list = build_list();
    sort(&orga, args);
    cr_assert_eq(orga.list->id, 0);
    cr_assert_eq(orga.list->next->id, 1);
    cr_assert_eq(orga.list->next->next->id, 2);
}

Test(sort, by_name, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"NAME", NULL};

    orga.list = build_list();
    sort(&orga, args);
    cr_assert_str_eq(orga.list->name, "a");
    cr_assert_str_eq(orga.list->next->name, "b");
    cr_assert_str_eq(orga.list->next->next->name, "c");
}

Test(sort, by_type, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"TYPE", NULL};

    orga.list = build_list();
    sort(&orga, args);
    cr_assert_str_eq(orga.list->type, "DEVICE");
    cr_assert_str_eq(orga.list->next->type, "SENSOR");
    cr_assert_str_eq(orga.list->next->next->type, "WIRE");
}

Test(sort, by_id_reversed, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"ID", "-r", NULL};

    orga.list = build_list();
    sort(&orga, args);
    cr_assert_eq(orga.list->id, 2);
    cr_assert_eq(orga.list->next->next->id, 0);
}

Test(tree, single_node, .init = quiet)
{
    linked_list_t *list = create_node("WIRE", "cable", 0);
    char *args[] = {"ID", NULL};

    tree(&list, args);
    cr_assert_eq(list->id, 0);
    cr_assert_null(list->next);
}

Test(tree, empty_list)
{
    linked_list_t *list = NULL;
    char *args[] = {"ID", NULL};

    tree(&list, args);
    cr_assert_null(list);
}

Test(course_prefixe, empty_tree)
{
    tree_t *root = NULL;
    linked_list_t *list = NULL;

    course_prefixe(&root, &list);
    cr_assert_null(list);
}

Test(course_prefixe, single_leef)
{
    tree_t *root = create_leef(create_node("WIRE", "cable", 0));
    linked_list_t *list = NULL;

    course_prefixe(&root, &list);
    cr_assert_eq(list->id, 0);
    cr_assert_null(list->next);
}

Test(course_prefixe, left_before_root)
{
    tree_t *root = create_leef(create_node("WIRE", "b", 1));
    linked_list_t *list = NULL;

    root->left = create_leef(create_node("WIRE", "a", 0));
    course_prefixe(&root, &list);
    cr_assert_eq(list->id, 0);
    cr_assert_eq(list->next->id, 1);
}

Test(course_prefixe, right_after_root)
{
    tree_t *root = create_leef(create_node("WIRE", "b", 1));
    linked_list_t *list = NULL;

    root->right = create_leef(create_node("WIRE", "c", 2));
    course_prefixe(&root, &list);
    cr_assert_eq(list->id, 1);
    cr_assert_eq(list->next->id, 2);
}

Test(sort, several_tags, .init = quiet)
{
    organized_t orga = build_organized();
    char *args[] = {"NAME", "ID", "-r", NULL};

    put_front(&orga.list, "WIRE", "b", 0);
    put_front(&orga.list, "WIRE", "a", 1);
    put_front(&orga.list, "WIRE", "b", 2);
    sort(&orga, args);
    cr_assert_eq(orga.list->id, 1);
    cr_assert_eq(orga.list->next->id, 2);
    cr_assert_eq(orga.list->next->next->id, 0);
}

Test(organized, empty_input, .init = quiet)
{
    quiet_input("");
    cr_assert_eq(organized(), SUCCESS_EXIT);
}

Test(organized, exit_command, .init = quiet)
{
    quiet_input("exit\n");
    cr_assert_eq(organized(), SUCCESS_EXIT);
}

Test(organized, add_then_exit, .init = quiet)
{
    quiet_input("add WIRE usb\ndisp\nexit\n");
    cr_assert_eq(organized(), SUCCESS_EXIT);
}

Test(organized, invalid_command, .init = quiet)
{
    quiet_input("add BANANA usb\nexit\n");
    cr_assert_eq(organized(), ERROR_EXIT);
}

Test(organized, sort_and_delete, .init = quiet)
{
    quiet_input("add WIRE b, WIRE a\nsort NAME\ndel 0, 1\nexit\n");
    cr_assert_eq(organized(), SUCCESS_EXIT);
}
