# -----------------------------------------------------------------------------
# libdsvio: shared library and Criterion test suite
#
# Run `make help` for the list of targets.
# -----------------------------------------------------------------------------

# Make settings ---------------------------------------------------------------

.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
.SUFFIXES:
MAKEFLAGS += --no-builtin-rules

# Options ---------------------------------------------------------------------
# Override on the command line, e.g. `make build BUILD=release`.

# debug | release. Changing it rebuilds the library objects.
BUILD ?= debug
CC := clang
DIR_MODE ?= u=rwx,go=rx
DOXYFILE ?= $(CURDIR)/Doxyfile
DOXYGEN ?= doxygen
HEADERDIR ?= $(INCLUDEDIR)/dsvio
HEADER_MODE ?= u=rw,go=r
INCLUDEDIR ?= $(PREFIX)/include
INSTALL ?= install
LIBDIR ?= $(PREFIX)/lib
LIB_MODE ?= u=rwx,go=rx
PKG_CONFIG ?= pkg-config
PREFIX ?= /usr/local
RELEASE_OPTIMIZER ?= -O3
VALGRIND ?= valgrind
VALGRIND_FLAGS ?= --leak-check=full --error-exitcode=1
WARNINGS ?= -Wall -Wextra -Werror

ifeq ($(filter $(BUILD),debug release),)
$(error BUILD must be 'debug' or 'release', got '$(BUILD)')
endif

# Project directories ---------------------------------------------------------

BIN_DIR := $(CURDIR)/bin
DOCS_DIR := $(CURDIR)/docs
INCLUDE_DIR := $(CURDIR)/include
OBJ_DIR := $(CURDIR)/obj
SRC_DIR := $(CURDIR)/src
TEST_DIR := $(CURDIR)/test
TEST_BIN_DIR := $(TEST_DIR)/bin
TEST_OBJ_DIR := $(TEST_DIR)/obj
TEST_SRC_DIR := $(TEST_DIR)/src

# Compiler flags --------------------------------------------------------------

BASE_CFLAGS := -std=c23 $(WARNINGS) -fPIC
CFLAGS_debug := -O0 -g
CFLAGS_release := $(RELEASE_OPTIMIZER) -DNDEBUG
# include/: public headers, as <dsvio/...>. src/: internal headers, for tests.
# `override` keeps these paths when CPPFLAGS is set on the command line.
override CPPFLAGS := -I$(INCLUDE_DIR) -I$(SRC_DIR) $(CPPFLAGS)
# User-supplied CFLAGS come last so they can override the defaults.
LIB_CFLAGS := $(BASE_CFLAGS) $(CFLAGS_$(BUILD)) $(CFLAGS)
TEST_CFLAGS := $(BASE_CFLAGS) -O0 -g $(CFLAGS)

# Library files ---------------------------------------------------------------

DEPS = $(OBJECTS:.o=.d)
# Records the compiler and flags of the last build. Objects depend on it, so
# changing BUILD, CC or CFLAGS rebuilds them instead of mixing flavours.
FLAGS_FILE := $(OBJ_DIR)/.flags
LIBRARY := $(BIN_DIR)/libdsvio.so
LIBRARY_NAME := $(notdir $(LIBRARY))
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
SOURCES := $(wildcard $(SRC_DIR)/*.c)

# Only these headers are installed. Headers in src/ are internal.
PUBLIC_HEADERS := $(addprefix $(INCLUDE_DIR)/dsvio/,\
  dsv.h dsv_data_types.h dsv_reader.h dsv_writer.h)

# Test files ------------------------------------------------------------------

CRITERION_CFLAGS := $(shell $(PKG_CONFIG) --cflags criterion 2>/dev/null)
CRITERION_LIBS := $(shell $(PKG_CONFIG) --libs criterion 2>/dev/null)
TEST_BINARIES = $(TEST_NAMES:%=$(TEST_BIN_DIR)/%)
TEST_DEPS = $(TEST_OBJECTS:.o=.d)
TEST_FLAGS_FILE := $(TEST_OBJ_DIR)/.flags
TEST_LDLIBS := $(CRITERION_LIBS) -ldl
TEST_NAMES = $(basename $(notdir $(TEST_SOURCES)))
TEST_OBJECTS = $(TEST_NAMES:%=$(TEST_OBJ_DIR)/%.o)
TEST_SOURCES := $(wildcard $(TEST_SRC_DIR)/*.c)

# Installation destinations ---------------------------------------------------

DEST_HEADERDIR = $(DESTDIR)$(HEADERDIR)
DEST_LIBDIR = $(DESTDIR)$(LIBDIR)

# Special targets -------------------------------------------------------------

.PHONY: all build ci clean docs docs-clean help install uninstall
.PHONY: test-build test-clean test-run test-run-valgrind
.PHONY: check-clang check-criterion check-doxygen check-valgrind FORCE
.SECONDARY: $(TEST_OBJECTS)

# Public targets --------------------------------------------------------------

all: ## Build the library (default)
all: build

build: ## Build the shared library (BUILD=debug|release)
build: $(LIBRARY)
	@printf 'Built %s library: %s\n' "$(BUILD)" "$(LIBRARY)"

ci: ## Full flow: debug tests, then release tests under Valgrind
	$(MAKE) clean test-clean
	$(MAKE) BUILD=debug test-run
	$(MAKE) clean
	$(MAKE) BUILD=release test-run-valgrind
	@printf '%s\n' 'All requested build and test steps completed.'

clean: ## Remove bin/ and obj/
	@printf '%s\n' 'Cleaning library build outputs.'
	$(RM) -r $(BIN_DIR) $(OBJ_DIR)

docs: ## Generate the HTML documentation with Doxygen
docs: check-doxygen | $(DOCS_DIR)
	cd $(CURDIR) && $(DOXYGEN) $(DOXYFILE)
	@printf 'Documentation generated in %s/html\n' "$(DOCS_DIR)"

docs-clean: ## Remove docs/
	$(RM) -r $(DOCS_DIR)

help: ## Show this help
	@printf '%s\n' 'Usage: make [BUILD=debug|release] <target>' ''
	@awk 'BEGIN { FS = ":.*## " } \
	  /^[a-zA-Z_-]+:.*## / { printf "  %-20s %s\n", $$1, $$2 }' \
	  $(MAKEFILE_LIST)

install: ## Install the library and headers under PREFIX
install: $(LIBRARY)
	$(INSTALL) -d -m $(DIR_MODE) $(DEST_LIBDIR) $(DEST_HEADERDIR)
	$(INSTALL) -m $(LIB_MODE) $(LIBRARY) $(DEST_LIBDIR)/$(LIBRARY_NAME)
	$(INSTALL) -m $(HEADER_MODE) $(PUBLIC_HEADERS) $(DEST_HEADERDIR)

uninstall: ## Remove the installed library and headers
	$(RM) $(DEST_LIBDIR)/$(LIBRARY_NAME)
	$(RM) -r $(DEST_HEADERDIR)

# Test targets ----------------------------------------------------------------

test-build: ## Build the test binaries
test-build: $(TEST_BINARIES)
	@printf '%s\n' 'Test binaries are built.'

test-clean: ## Remove test/bin/ and test/obj/
	@printf '%s\n' 'Cleaning test build outputs.'
	$(RM) -r $(TEST_BIN_DIR) $(TEST_OBJ_DIR)

test-run: ## Build and run the tests
test-run: test-build $(LIBRARY)
	@set -e; \
	for binary in $(TEST_BINARIES); do \
		printf 'Running %s\n' "$$binary"; \
		"$$binary"; \
	done

test-run-valgrind: ## Run the tests under Valgrind
test-run-valgrind: check-valgrind test-build $(LIBRARY)
	@set -e; \
	for binary in $(TEST_BINARIES); do \
		printf 'Running %s under Valgrind\n' "$$binary"; \
		$(VALGRIND) $(VALGRIND_FLAGS) "$$binary"; \
	done

# Build rules -----------------------------------------------------------------

$(BIN_DIR) $(DOCS_DIR) $(OBJ_DIR) $(TEST_BIN_DIR) $(TEST_OBJ_DIR):
	mkdir -p $@

$(FLAGS_FILE): FORCE | $(OBJ_DIR)
	@printf '%s\n' '$(CC) $(CPPFLAGS) $(LIB_CFLAGS)' | cmp -s - $@ || \
	  printf '%s\n' '$(CC) $(CPPFLAGS) $(LIB_CFLAGS)' > $@

$(LIBRARY): $(OBJECTS) | $(BIN_DIR) check-clang
	$(CC) $(LDFLAGS) -shared -o $@ $^ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(FLAGS_FILE) | $(OBJ_DIR) check-clang
	$(CC) $(CPPFLAGS) $(LIB_CFLAGS) -MMD -MP -c $< -o $@

$(TEST_FLAGS_FILE): FORCE | $(TEST_OBJ_DIR)
	@printf '%s\n' '$(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(TEST_CFLAGS)' | cmp -s - $@ || \
	  printf '%s\n' '$(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(TEST_CFLAGS)' > $@

$(TEST_BIN_DIR)/%: $(TEST_OBJ_DIR)/%.o | $(TEST_BIN_DIR) check-clang
	$(CC) $(LDFLAGS) -o $@ $^ $(TEST_LDLIBS)

$(TEST_OBJ_DIR)/%.o: $(TEST_SRC_DIR)/%.c $(TEST_FLAGS_FILE) \
  | $(TEST_OBJ_DIR) check-clang check-criterion
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(TEST_CFLAGS) \
	  -MMD -MP -c $< -o $@

# Tool checks -----------------------------------------------------------------

check-clang:
	@command -v $(CC) >/dev/null 2>&1 || { \
		printf '%s\n' "$(CC) is required to build the project" >&2; \
		exit 1; \
	}

check-criterion:
	@command -v $(PKG_CONFIG) >/dev/null 2>&1 || { \
		printf '%s\n' "$(PKG_CONFIG) is required to build tests" >&2; \
		exit 1; \
	}
	@$(PKG_CONFIG) --exists criterion || { \
		printf '%s\n' "Criterion development files are required" >&2; \
		exit 1; \
	}

check-doxygen:
	@command -v $(DOXYGEN) >/dev/null 2>&1 || { \
		printf '%s\n' "$(DOXYGEN) is required to build docs" >&2; \
		exit 1; \
	}

check-valgrind:
	@command -v $(VALGRIND) >/dev/null 2>&1 || { \
		printf '%s\n' "$(VALGRIND) is required to run tests" >&2; \
		exit 1; \
	}

FORCE:

# Generated dependency files --------------------------------------------------

-include $(DEPS) $(TEST_DEPS)
