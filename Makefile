TEST_SRCS := $(wildcard tests/*.c)
FLAGS := -Werror -Wextra -Wall -std=c11
BUILD = ../build/
OS_NAME := $(shell uname -s)

ifeq ($(OS_NAME),Linux)
	CHECK_CMD = valgrind --suppressions=ncurses.supp --leak-check=full ./game
	TEST_CHECK_CMD = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./main_test.out
else ifeq ($(OS_NAME),Darwin)
	CHECK_CMD = leaks --atExit -- ./game
	TEST_CHECK_CMD = leaks --atExit -- ./main_test.out
endif

all:
	make clean;
	make brick_game/tetris/s21_matrix.a
	make brick_game.a
	gcc $(FLAGS) gui/cli/game.c brick_game.a brick_game/tetris/s21_matrix.a -o game -lncurses -lm
	$(CHECK_CMD)
	make install
test:
	make clean
	make brick_game/tetris/s21_matrix.a
	make brick_game.a
	gcc $(FLAGS) $(TEST_SRCS) -Iinclude -lcheck -lm -lpthread -lsubunit -L. brick_game.a brick_game/tetris/s21_matrix.a -o main_test.out 
	$(TEST_CHECK_CMD)
brick_game.a:
	gcc -c brick_game/tetris/brick_game.c -o brick_game.o
	ar rcs brick_game.a brick_game.o

brick_game/tetris/s21_matrix.a:
	gcc -c brick_game/tetris/s21_matrix.c -o s21_matrix.o
	ar rcs brick_game/tetris/s21_matrix.a s21_matrix.o

install:
	install -d $(BUILD)
	# Устанавливаем исполняемый файл
	install -m 755 game $(BUILD)
	
	# Устанавливаем библиотеку
	install -m 644 brick_game.a $(BUILD)
	
	# Устанавливаем данные (GUI файлы и другие ресурсы)
	install -m 644 gui/cli/* $(BUILD)
	make dvi

uninstall:
	rm -rf $(BUILD)

dvi:
	install -d $(BUILD)
	install -m 644 scheme.png $(BUILD)/

dist:
	tar -czf ../game.tar.gz $(BUILD)/*


clean:
	rm -f *.o *.a  *.out game

clang:
	clang-format -i tests/*[.ch] gui/cli/*[.ch] brick_game/tetris/*[.ch]

ifeq ($(OS_NAME),Linux)
    gcov_report:
		mkdir -p $(BUILD)
		gcc -fprofile-arcs -ftest-coverage brick_game/tetris/brick_game.c $(TEST_SRCS) -o $(BUILD)/gcov_report -Iinclude brick_game.a brick_game/tetris/s21_matrix.a -lcheck -lm -lpthread -lsubunit
		$(BUILD)/gcov_report
		lcov -c -d $(BUILD) --base-directory . --ignore-errors source -o $(BUILD)/coverage.info
		genhtml -o $(BUILD)/report $(BUILD)/coverage.info
		open $(BUILD)/report/index.html

else ifeq ($(OS_NAME),Darwin)
    gcov_report:
		mkdir -p $(BUILD)
		gcc -fprofile-arcs -ftest-coverage brick_game/tetris/brick_game.c $(TEST_SRCS) -o $(BUILD)/gcov_report -Iinclude brick_game.a brick_game/tetris/s21_matrix.a -lcheck -lm -lpthread -I/opt/homebrew/include -L/opt/homebrew/lib
		$(BUILD)/gcov_report
		lcov -c -d $(BUILD) --base-directory . --ignore-errors source -o $(BUILD)/coverage.info
		genhtml -o $(BUILD)/report $(BUILD)/coverage.info
		open $(BUILD)/report/index.html
else
    $(error Unknown operating system: $(OS_NAME))
endif
