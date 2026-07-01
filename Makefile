CC := gcc
FLAGS := -Wall -Wextra -ansi -pedantic-errors -Iinclude
DFLAGS := -g
RFLAGS := -DNDEBUG -O3

SRC_DIR := src
TEST_DIR := test
BIN_DIR := bin
DEBUG_DIR := debug

SRC_FILES := $(wildcard $(SRC_DIR)/*.c)
TEST_FILES := $(wildcard $(TEST_DIR)/*.c)

RELEASE_OBJECTS := $(patsubst $(SRC_DIR)/%.c, $(DEBUG_DIR)/%.o, $(SRC_FILES))
TEST_BINARIES := $(patsubst $(TEST_DIR)/%.c, $(BIN_DIR)/%, $(TEST_FILES))

all: test

$(BIN_DIR)/%: $(TEST_DIR)/%.c $(RELEASE_OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(FLAGS) $(DFLAGS) $^ -o $@ -lm

$(DEBUG_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(DEBUG_DIR)
	$(CC) -c $(FLAGS) $(DFLAGS) $< -o $@

test: $(TEST_BINARIES)

run: test
	./$(BIN_DIR)/scheduler_test

clean:
	rm -rf $(DEBUG_DIR) $(BIN_DIR)

.PHONY: all test run clean
