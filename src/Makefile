CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra
CHECK_FLAGS = -lcheck -lm -lpthread -lrt -lsubunit

BUILD_DIR = ./build
SRC = ./maze.c
MAIN = ./main.c
HEADER = maze.h
TEST = ./tests/maze_test.c
TEST_TARGET = $(BUILD_DIR)/maze_test

all: install

install: $(BUILD_DIR)/maze

$(BUILD_DIR)/maze: $(MAIN) $(SRC) $(HEADER) | $(BUILD_DIR)
	@$(CC) $(CFLAGS) -o $(BUILD_DIR)/maze $(MAIN) $(SRC)


$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

uninstall: clean
	@rm -rf $(BUILD_DIR)

test: uninstall clean
	@mkdir -p $(BUILD_DIR)
	@$(CC) $(CFLAGS) -o $(TEST_TARGET) --coverage $(SRC) $(TEST) $(CHECK_FLAGS)
	@./$(TEST_TARGET)

style:
	clang-format -n $(SRC) $(TEST) $(MAIN)
	cppcheck ./

leaks: test
	@CK_FORK=no valgrind --tool=memcheck --leak-check=yes  \
	--log-file="tests/valgrind.log" -v --verbose -q --quiet -s ./$(TEST_TARGET)

clean:
	@rm -rf $(BUILD_DIR)
	@rm -f tests/*.txt tests/*.log

rebuild: clean all