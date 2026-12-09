##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## test Makefile
##

CC	= 	 clang

CFLAGS 	=	-Iinclude/

LDFLAGS  = 	-Llib/my -L./libshell

LDLIBS   = 	-lmy -lshell

SRC 	=	src/organized.c	\
			src/create/create_node.c	\
			src/create/put_back.c	\
			src/create/create_leef.c	\
			src/destroy/destroy_first.c	\
			src/destroy/destroy_back.c	\
			src/destroy/destroy_in_list.c	\
			src/action/display_list.c	\
			src/action/len_list.c	\
			src/action/find_higher_id.c	\
			src/action/compare.c	\
			src/sorts/tree.c	\
			src/sorts/tree_type.c	\
			src/sorts/tree_name.c	\
			src/sorts/course_prefixe.c	\
			src/sorts/course_sufixe.c	\
			src/func_libshell/add.c	\
			src/func_libshell/del.c	\
			src/func_libshell/disp.c	\
			src/func_libshell/sort.c	\

TEST_SRC	=	src/organized.c	\
				src/create/create_node.c	\
				src/create/put_back.c	\
				src/create/create_leef.c	\
				src/destroy/destroy_first.c	\
				src/destroy/destroy_back.c	\
				src/destroy/destroy_in_list.c	\
				src/action/display_list.c	\
				src/action/len_list.c	\
				src/action/find_higher_id.c	\
				src/action/compare.c	\
				src/sorts/tree.c	\
				src/sorts/tree_type.c	\
				src/sorts/tree_name.c	\
				src/sorts/course_prefixe.c	\
				src/sorts/course_sufixe.c	\
				src/func_libshell/add.c	\
				src/func_libshell/del.c	\
				src/func_libshell/disp.c	\
				src/func_libshell/sort.c	\

OBJ_DIR	=	obj

OBJ	 = 	$(SRC:src/%.c=$(OBJ_DIR)/%.o)

NAME	 = 	organized

TEST_NAME	=	unit_tests

RED	=	\033[0;31m

GREEN =	\033[2;32m

CYAN	=	\033[1;36m

BLUE	=	\033[0;34m

WHITE	=	\033[0;37m

NC	=	\033[0m

all: 	$(NAME)

$(NAME):	$(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@ && echo "${CYAN}[ OK ]${WHITE} $< ${NC}" || echo "${RED}[ KO ]${WHITE} $< ${NC}"

.NOTPARALLEL: debug
debug: CFLAGS += -g
debug: $(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: codingstyle
codingstyle: CC = epiclang
codingstyle: CFLAGS += -Wall -Wextra -Werror
codingstyle: fclean $(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: fanalyzer
fanalyzer: CC = gcc -fanalyzer
fanalyzer: fclean $(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: sudo
sudo:	$(NAME)
	@sudo chown root $(NAME)
	@sudo chmod +s $(NAME)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Perm complete      ${NC}"
	@echo "${BLUE}=========================${NC}"

.NOTPARALLEL: unit_tests
unit_tests: CC = gcc
unit_tests: $(OBJ) $(NAME)
	@$(CC) -o $(TEST_NAME) $(TEST_SRC) test/unit_test.c $(CFLAGS) $(LDFLAGS) $(LDLIBS) --coverage -lcriterion
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}   Unit test complete    ${NC}"
	@echo "${BLUE}=========================${NC}"

.NOTPARALLEL: tests_run
tests_run: CC = gcc
tests_run: $(OBJ) $(NAME) unit_tests
	@./$(TEST_NAME)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}    Test run complete    ${NC}"
	@echo "${BLUE}=========================${NC}"

clean:
	@rm -rf $(OBJ_DIR)
	@make clean --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}     Clean complete      ${NC}"
	@echo "${BLUE}=========================${NC}"

fclean: clean
	@rm -rf $(NAME)
	@rm -rf ./$(NAME)
	@rm -f *.gcno
	@rm -f *.gcda
	@rm -f $(TEST_NAME)
	@make fclean --no-print-directory -C lib/my
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}     Fclean complete     ${NC}"
	@echo "${BLUE}=========================${NC}"

.NOTPARALLEL: re
re: 	fclean all

.PHONY: all debug codingstyle clean fclean re sudo