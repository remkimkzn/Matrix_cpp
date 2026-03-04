CC = g++
CFLAGS = -Wall -Werror -Wextra -std=c++17
LDFLAGS = -lgtest -lgtest_main -pthread
SRC_DIR = .
BUILD_DIR = build

SRCS = $(SRC_DIR)/s21_matrix_oop.cc
OBJS = $(SRCS:.cc=.o)
TEST_SRC = $(SRC_DIR)/s21_matrix_oop_test.cc

LIB = s21_matrix_oop.a

TEST_BIN = unit_test

OS = $(shell uname)

all: s21_matrix_oop.a

s21_matrix_oop.a: $(OBJS)
	ar rcs $(LIB) $(OBJS)
	ranlib $(LIB)

$(OBJS): $(SRCS)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB) $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) $(LIB) $(LDFLAGS) -o $(TEST_BIN)
	./$(TEST_BIN)

gcov_report: $(LIB)
	$(CC) --coverage $(TEST_SRC) $(LIB) $(LDFLAGS) -o unit-test
	./unit-test
	lcov -t "test" -o test.info --no-external -c -d .
	genhtml -o report test.info
	@if [ "$(OS)" = "Darwin" ]; then \
		open report/index.html; \
	elif [ "$(OS)" = "Linux" ]; then \
		xdg-open report/index.html; \
	fi

clean:
	rm -rf $(BUILD_DIR) *.o *.a *.gc* test unit-test gcov_report report test.info unit_test

checks: cppcheck style leaks


cppcheck:
	cppcheck --language=c++ $(SRC_DIR)/*.cc $(SRC_DIR)/*.h


leaks:
ifeq ($(OS), Darwin)
	leaks --atExit -- ./$(TEST_BIN)
else
	valgrind --leak-check=full --track-origins=yes ./$(TEST_BIN)
endif

style:
	clang-format -i $(SRC_DIR)/*.cc $(SRC_DIR)/*.h
