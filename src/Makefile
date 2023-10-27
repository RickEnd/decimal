.PHONY: all clean test s21_string.a gcov_report

COVERAGE= #--coverage
ASAN= #-fsanitize=address
CC= gcc #-g
CFLAGS= -Wall -Wextra -Werror -std=c11 $(ASAN)
LDFLAGS= -lm
EXEC= a.out

TESTSOURCES= \
	$(wildcard arithmetic/tests/funcs/*.c) \
	$(wildcard compare/tests/funcs/*.c) \
	$(wildcard convert/tests/funcs/*.c) \
	$(wildcard methods/tests/*.c) \
	$(wildcard test/*.c)

TESTOBJECTS= $(TESTSOURCES:.c=.o)
LIBSOURCES= \
 $(wildcard arithmetic/*.c) \
 $(wildcard common/*.c) \
 $(wildcard compare/*.c) \
 $(wildcard convert/*.c) \
 $(wildcard methods/*.c)
LIBOBJECTS= $(LIBSOURCES:.c=.o)

all:
	make -j test --no-print-directory
	make gcov_report --no-print-directory

test: $(TESTOBJECTS) s21_decimal.a
	$(CC) $(CFLAGS) -g $(COVERAGE) $^ -lm `pkg-config --cflags --libs check` -o $(EXEC)
	exec ./$(EXEC)

s21_decimal.a: $(LIBOBJECTS)
	ar rc s21_decimal.a $^
	ranlib s21_decimal.a

%.o: %.c
	$(CC) $< -c $(COVERAGE) $(CFLAGS) -o $@

gcov_report: test
	lcov -t "test" -o test.info -c -d .
	# --rc lcov_branch_coverage=1
	genhtml -o report test.info --rc lcov_branch_coverage=1

clean:
	find . -name '*.gcno' -type f -delete
	find . -name '*.gcda' -type f -delete
	find . -name '*.a' -type f -delete
	find . -name '*.o' -type f -delete
	find . -name '*.info' -type f -delete
	find . -name '*.out' -type f -delete
	rm -rf a.out.dSYM
	rm -f $(EXEC)
	rm -rf report
