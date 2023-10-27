# lcov - поставить как утилиту

NAME := s21_decimal.a
HEADER := s21_decimal.h
HEADER_TEST := tests/tests_suite.h #нужен отдельно main и все фаилы со стрингов
SRC_TEST := main.c \
			negate_test.c \
			truncate_test.c \
			round_test.c \
			floor_test.c
SRC_TEST := $(addprefix tests/, $(SRC_TEST))
REPORT := GcovReport

CC := gcc
GCOVFLAGS := -fprofile-arcs -ftest-coverage
CFLAGS := -std=c11 -Wall -Werror -Wextra -g #-fsanitize=leak -fsanitize=address
TEST := test

OS = $(shell uname) #команда для определения типо операционной системы
ifeq ($(OS),Darwin) #нужно провериь на мак, как подставляются флаги
	CHECK_FLAGS := -lcheck
else
	CHECK_FLAGS := -lcheck -lpthread -lrt -lm -lsubunit
endif

ifeq ($(OS),Linux)
    LEAKS := valgrind -s --leak-check=full --show-leak-kinds=all --track-origins=yes ./test
endif
ifeq ($(OS),Darwin)
    LEAKS := leaks --atExit -- ./test
endif

SRCS := add_functions.c \
		s21_negate.c \
		s21_truncate.c \
		s21_round.c \
		s21_floor.c
OBJS := $(SRCS:.c=.o)

.PHONY: clean gcov_report test

all: s21_decimal.a

s21_decimal.a: $(OBJS) $(HEADER)
	ar rcs $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 

test: $(NAME) $(SRC_TEST)
	make clean
	echo $(OS)
	$(CC) $(CFLAGS) $^ $(CHECK_FLAGS) -o $(TEST)
	./$(TEST)

lint: $(SRC_TEST) $(SRCS) $(HEADER) $(HEADER_TEST) 
	clang-format -i $^

check: clean $(NAME) $(SRC_TEST)
	clang-format -n *.c *.h */*.h */*.c
	cppcheck --enable=all --force --suppress=missingIncludeSystem *.h *.c */*.c */*.h
	$(CC) $(CFLAGS) $(SRC_TEST) $(NAME) $(CHECK_FLAGS) -o $(TEST)
	$(LEAKS)

gcov_report: $(SRC_TEST) $(SRCS)
	$(CC) $(CFLAGS) $(GCOVFLAGS) $(SRC_TEST) $(SRCS) $(CHECK_FLAGS) -o $(REPORT)
	chmod +x *
	./GcovReport
	lcov -t "$(REPORT)" -o $(REPORT).info -c -d .
	genhtml -o report $(REPORT).info
	rm -rf ./*.gcno ./*.gcda ./$(REPORT).*s

rebuild: clean all

clean: 
	rm -rf report GcovReport GcovReport.info *.o *.a *.gcno *.gcda test