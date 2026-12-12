.DEFAULT_GOAL := help

CC := clang
CFLAGS += -std=c23 -Wall -Wextra -Werror -fPIC
CPPFLAGS += -I$(CURDIR)/include

# Library
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)
LIBRARY := $(BIN_DIR)/libdsv-io.so

# Tests
TEST_SRC_DIR := tests/src
TEST_OBJ_DIR := tests/obj
TEST_BIN_DIR := tests/bin
TEST_SOURCES := $(wildcard $(TEST_SRC_DIR)/*.c)
TEST_OBJECTS := $(patsubst $(TEST_SRC_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_SOURCES))
TEST_DEPS := $(TEST_OBJECTS:.o=.d)
TEST_EXECUTABLES := $(patsubst $(TEST_SRC_DIR)/%.c,$(TEST_BIN_DIR)/%,$(TEST_SOURCES))
CRITERION_CFLAGS := $(shell pkg-config --cflags criterion 2>/dev/null)
CRITERION_LIBS := $(shell pkg-config --libs criterion 2>/dev/null)

# Valgrind
VALGRIND ?= valgrind
VALGRIND_FLAGS ?= --leak-check=full --error-exitcode=1

.PHONY: all build clean help test-build test-clean test-run test-run-valgrind
.PHONY: check-clang check-criterion check-valgrind
.SECONDARY: $(TEST_OBJECTS)

# User-facing targets
all: clean build test-clean test-build test-run test-run-valgrind

build: $(LIBRARY)

clean:
	$(RM) -r $(BIN_DIR) $(OBJ_DIR)

help:
	@printf '%s\n' \
		'Usage: make <target>' \
		'' \
		'  all                Run the full clean, build, test, and Valgrind workflow' \
		'  build              Build the shared library' \
		'  clean              Remove bin/ and obj/' \
		'  help               Show this help (default)' \
		'  test-build         Build test executables' \
		'  test-clean         Remove tests/bin/ and tests/obj/' \
		'  test-run           Run tests' \
		'  test-run-valgrind  Run tests under Valgrind'

test-build: $(TEST_EXECUTABLES)

test-clean:
	$(RM) -r $(TEST_BIN_DIR) $(TEST_OBJ_DIR)

test-run:
	@set -e; for executable in $(TEST_EXECUTABLES); do ./$$executable; done

test-run-valgrind: check-valgrind
	@set -e; for executable in $(TEST_EXECUTABLES); do $(VALGRIND) $(VALGRIND_FLAGS) ./$$executable; done

# Build rules
$(BIN_DIR) $(OBJ_DIR) $(TEST_BIN_DIR) $(TEST_OBJ_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR) check-clang
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(LIBRARY): $(OBJECTS) | $(BIN_DIR) check-clang
	$(CC) -shared -o $@ $^

$(TEST_OBJ_DIR)/%.o: $(TEST_SRC_DIR)/%.c | $(TEST_OBJ_DIR) check-clang check-criterion
	$(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(TEST_BIN_DIR)/%: $(TEST_OBJ_DIR)/%.o | $(TEST_BIN_DIR) check-clang
	$(CC) -o $@ $^ $(CRITERION_LIBS) -ldl

# Tool checks
check-clang:
	@command -v $(CC) >/dev/null 2>&1 || { echo "$(CC) is required to build the project" >&2; exit 1; }

check-criterion:
	@command -v pkg-config >/dev/null 2>&1 || { echo "pkg-config is required to build tests" >&2; exit 1; }
	@pkg-config --exists criterion || { echo "Criterion development files are required to build tests" >&2; exit 1; }

check-valgrind:
	@command -v $(VALGRIND) >/dev/null 2>&1 || { echo "$(VALGRIND) is required to run tests under Valgrind" >&2; exit 1; }

# Generated dependency files
-include $(DEPS) $(TEST_DEPS)
