# -----------------------------------------------------------------------------
# libdsvio: shared library and Criterion test suite
#
# Run `make help` for the list of targets.
# -----------------------------------------------------------------------------

# Project release version. API_MAJOR and ABI_MAJOR are intentionally independent:
# API_MAJOR represents the public header/API generation, while ABI_MAJOR is the
# ELF SONAME generation and should change only when binary compatibility changes.
VERSION_MAJOR := 1
VERSION_MINOR := 0
VERSION_PATCH := 0
API_MAJOR := 1
ABI_MAJOR := 1

PROJECT_VERSION := $(VERSION_MAJOR).$(VERSION_MINOR).$(VERSION_PATCH)

# Make settings ---------------------------------------------------------------

.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
.SUFFIXES:
MAKEFLAGS += --no-builtin-rules

# Options ---------------------------------------------------------------------
# Override on the command line, e.g. `make build BUILD=release`.

# debug | release. Changing it rebuilds the library objects. `install` and `dist`
# default to release so that it never silently installs a debug library.
ifneq ($(filter install dist,$(MAKECMDGOALS)),)
BUILD ?= release
endif
BUILD ?= debug
# clang, unless CC is set in the environment or on the command line.
ifeq ($(origin CC),default)
CC := clang
endif
CRITERION ?= criterion
DOXYFILE ?= $(CURDIR)/Doxyfile
DOXYGEN ?= doxygen
# Headers are versioned by API, so that API generations can be side by side.
HEADERDIR ?= $(INCLUDEDIR)/dsvio-$(API_MAJOR)
MANDIR ?= $(PREFIX)/share/man
INCLUDEDIR ?= $(PREFIX)/include
LN ?= ln
LIBDIR ?= $(PREFIX)/lib
PKG_CONFIG ?= pkg-config
PREFIX ?= /usr/local
SANITIZE_FLAGS ?= -fsanitize=address,undefined -fno-omit-frame-pointer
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

BASE_CFLAGS := -std=c23 $(WARNINGS)
CFLAGS_debug := -O0 -g
CFLAGS_release := $(RELEASE_OPTIMIZER) -DNDEBUG
# `override` keeps these paths when CPPFLAGS is set on the command line.
override CPPFLAGS := -I$(INCLUDE_DIR) -I$(SRC_DIR) $(CPPFLAGS)
# User-supplied CFLAGS come last so they can override the defaults.
LIB_CFLAGS := $(BASE_CFLAGS) -fPIC $(CFLAGS_$(BUILD)) $(CFLAGS)
TEST_CFLAGS := $(BASE_CFLAGS) -O0 -g $(CFLAGS)

# Library files ---------------------------------------------------------------

DEPS = $(OBJECTS:.o=.d)
# Records the compiler and flags of the last build. Objects depend on it, so
# changing BUILD, CC or CFLAGS rebuilds them instead of mixing flavours.
FLAGS_FILE := $(OBJ_DIR)/.flags
LIBRARY_NAME := dsvio
LIBRARY_BASENAME := lib$(LIBRARY_NAME).so
LIBRARY_SONAME := $(LIBRARY_BASENAME).$(ABI_MAJOR)
# Starts with the SONAME, so a new ABI never overwrites an older library.
LIBRARY_FILENAME := $(LIBRARY_SONAME).$(VERSION_MINOR).$(VERSION_PATCH)
LIBRARY := $(BIN_DIR)/$(LIBRARY_FILENAME)
LIBRARY_SONAME_LINK := $(BIN_DIR)/$(LIBRARY_SONAME)
LIBRARY_LINK := $(BIN_DIR)/$(LIBRARY_BASENAME)
LINK_FLAGS_FILE := $(OBJ_DIR)/.ldflags
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
SOURCES := $(sort $(shell find $(SRC_DIR) -type f -name '*.c'))

# Test files ------------------------------------------------------------------

CRITERION_CFLAGS := $(shell $(PKG_CONFIG) --cflags criterion 2>/dev/null)
CRITERION_LIBS := $(shell $(PKG_CONFIG) --libs criterion 2>/dev/null)
TEST_BINARIES = $(TEST_NAMES:%=$(TEST_BIN_DIR)/%)
TEST_DEPS = $(TEST_OBJECTS:.o=.d)
TEST_FLAGS_FILE := $(TEST_OBJ_DIR)/.flags
TEST_LINK_FLAGS_FILE := $(TEST_OBJ_DIR)/.ldflags
TEST_LDLIBS := $(CRITERION_LIBS) -ldl
TEST_NAMES = $(patsubst $(TEST_SRC_DIR)/%.c,%,$(TEST_SOURCES))
TEST_OBJECTS = $(TEST_NAMES:%=$(TEST_OBJ_DIR)/%.o)
# test/src/shared/ holds support code, not test programs.
TEST_SOURCES := $(sort $(shell find $(TEST_SRC_DIR) -type f -name '*.c' ! -path '$(TEST_SRC_DIR)/shared/*'))

# Packaging and installation --------------------------------------------------
# `make install` and release packages share one staging layout and one script.

ARCH := $(shell uname -m)
PACKAGE := dsvio-$(PROJECT_VERSION)-linux-$(ARCH)
DIST_DIR := $(CURDIR)/dist
STAGE_DIR := $(DIST_DIR)/$(PACKAGE)
SCRIPTS_DIR := $(CURDIR)/scripts
PACKAGE_SCRIPTS := $(addprefix $(SCRIPTS_DIR)/,common.sh install.sh uninstall.sh)
RELEASE_FILES := CHANGELOG LICENSE README.md
INSTALL_ENV = PREFIX="$(PREFIX)" LIBDIR="$(LIBDIR)" INCLUDEDIR="$(INCLUDEDIR)" \
  HEADERDIR="$(HEADERDIR)" MANDIR="$(MANDIR)" DESTDIR="$(DESTDIR)"

# Reusable recipes ------------------------------------------------------------

# Rewrites $@ only when the content changes, so dependents rebuild only then.
define write_if_changed
@printf '%s\n' $(1) | cmp -s - $@ || printf '%s\n' $(1) > $@
endef

define require_command
@command -v $(1) >/dev/null 2>&1 || { \
  printf 'error: %s is required to %s\n' '$(1)' '$(2)' >&2; exit 1; }
endef

# $(1) is an optional wrapper such as Valgrind. The first failure stops the run.
define run_tests
@set -e; for binary in $(TEST_BINARIES); do \
  printf 'Running %s\n' "$$binary"; \
  $(1) "$$binary"; \
done
endef

# Special targets -------------------------------------------------------------

.PHONY: all build shared ci clean docs docs-clean help install uninstall
.PHONY: test-build test-clean test-run test-run-valgrind sanitize stage man dist dist-clean
.PHONY: check-release
.PHONY: check-pkg-config check-clang check-criterion check-doxygen check-valgrind FORCE
.SECONDARY: $(TEST_OBJECTS)

# Public targets --------------------------------------------------------------

all: ## Build the library (default)
all: build

build: ## Build the shared library (BUILD=debug|release)
build: shared
	@printf 'Built %s library: %s\n' "$(BUILD)" "$(LIBRARY)"

shared: ## Build the versioned shared library and symbolic links
shared: $(LIBRARY_LINK)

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

stage: $(LIBRARY)
	$(RM) -r "$(STAGE_DIR)"
	mkdir -p "$(STAGE_DIR)/lib" "$(STAGE_DIR)/include/dsvio-$(API_MAJOR)"
	cp "$(LIBRARY)" "$(STAGE_DIR)/lib/"
	cp -R "$(INCLUDE_DIR)/." "$(STAGE_DIR)/include/dsvio-$(API_MAJOR)/"
	cp $(PACKAGE_SCRIPTS) "$(STAGE_DIR)/"
	printf '%s\n' 'VERSION=$(PROJECT_VERSION)' 'API_MAJOR=$(API_MAJOR)' \
	  'ABI_MAJOR=$(ABI_MAJOR)' > "$(STAGE_DIR)/package.env"

man: ## Generate man pages for the public headers
man: check-doxygen | $(DOCS_DIR)
	(cat "$(DOXYFILE)"; printf '%s\n' 'INPUT=$(INCLUDE_DIR)' 'RECURSIVE=YES' \
	  'OUTPUT_DIRECTORY=$(DOCS_DIR)' 'STRIP_FROM_PATH=$(INCLUDE_DIR)' \
	  'GENERATE_HTML=NO' 'GENERATE_LATEX=NO' 'GENERATE_MAN=YES' \
	  'MAN_OUTPUT=man') | $(DOXYGEN) -

dist: ## Build the release archive and its checksum
dist: check-release stage docs man
	mkdir -p "$(STAGE_DIR)/docs"
	cp -R "$(DOCS_DIR)/html" "$(DOCS_DIR)/man" "$(STAGE_DIR)/docs/"
	cp $(RELEASE_FILES) "$(STAGE_DIR)/"
	tar -C "$(DIST_DIR)" -czf "$(DIST_DIR)/$(PACKAGE).tar.gz" "$(PACKAGE)"
	cd "$(DIST_DIR)" && sha256sum "$(PACKAGE).tar.gz" > "$(PACKAGE).tar.gz.sha256"

dist-clean: ## Remove dist/
	$(RM) -r "$(DIST_DIR)"

install: ## Build (release by default) and install under PREFIX
install: stage
	$(INSTALL_ENV) sh "$(STAGE_DIR)/install.sh"

uninstall: ## Remove the installed ABI
	$(INSTALL_ENV) sh "$(SCRIPTS_DIR)/uninstall.sh" $(ABI_MAJOR)

# Test targets ----------------------------------------------------------------

test-build: ## Build the test binaries
test-build: $(TEST_BINARIES)
	@printf '%s\n' 'Test binaries are built.'

test-clean: ## Remove test/bin/ and test/obj/
	@printf '%s\n' 'Cleaning test build outputs.'
	$(RM) -r $(TEST_BIN_DIR) $(TEST_OBJ_DIR)

test-run: ## Build and run the tests
test-run: test-build $(LIBRARY_LINK)
	$(call run_tests,)

test-run-valgrind: ## Run the tests under Valgrind
test-run-valgrind: check-valgrind test-build $(LIBRARY_LINK)
	$(call run_tests,$(VALGRIND) $(VALGRIND_FLAGS))

sanitize: ## Run the tests with AddressSanitizer and UBSan
	$(MAKE) BUILD=debug CFLAGS='$(CFLAGS) $(SANITIZE_FLAGS)' \
	  LDFLAGS='$(LDFLAGS) $(SANITIZE_FLAGS)' test-run

# Build rules -----------------------------------------------------------------

$(BIN_DIR) $(DOCS_DIR) $(OBJ_DIR) $(TEST_BIN_DIR) $(TEST_OBJ_DIR):
	mkdir -p $@

LIBRARY_COMPILE_SETTINGS = $(CC) $(CPPFLAGS) $(LIB_CFLAGS)
TEST_COMPILE_SETTINGS = $(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(TEST_CFLAGS)
TEST_LINK_SETTINGS = $(CC) $(LDFLAGS) $(TEST_LDLIBS)

$(FLAGS_FILE): FORCE | $(OBJ_DIR)
	$(call write_if_changed,'$(LIBRARY_COMPILE_SETTINGS)')

# Records link settings and the object list, so changing either one relinks.
LINK_SETTINGS = $(CC) $(LDFLAGS) $(LIBRARY_SONAME) $(OBJECTS) $(LDLIBS)

$(LINK_FLAGS_FILE): FORCE | $(OBJ_DIR)
	$(call write_if_changed,'$(LINK_SETTINGS)')

$(LIBRARY): $(OBJECTS) $(LINK_FLAGS_FILE) | $(BIN_DIR) check-clang
	$(CC) $(LDFLAGS) -shared -Wl,-soname,$(LIBRARY_SONAME) -o $@ $(OBJECTS) $(LDLIBS)

$(LIBRARY_SONAME_LINK): $(LIBRARY)
	$(LN) -sfn "$(LIBRARY_FILENAME)" "$@"

$(LIBRARY_LINK): $(LIBRARY_SONAME_LINK)
	$(LN) -sfn "$(LIBRARY_SONAME)" "$@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(FLAGS_FILE) | $(OBJ_DIR) check-clang
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(LIB_CFLAGS) -MMD -MP -c $< -o $@

$(TEST_FLAGS_FILE): FORCE | $(TEST_OBJ_DIR)
	$(call write_if_changed,'$(TEST_COMPILE_SETTINGS)')

$(TEST_LINK_FLAGS_FILE): FORCE | $(TEST_OBJ_DIR)
	$(call write_if_changed,'$(TEST_LINK_SETTINGS)')

$(TEST_BIN_DIR)/%: $(TEST_OBJ_DIR)/%.o $(TEST_LINK_FLAGS_FILE) | $(TEST_BIN_DIR) check-clang
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $< $(TEST_LDLIBS)

$(TEST_OBJ_DIR)/%.o: $(TEST_SRC_DIR)/%.c $(TEST_FLAGS_FILE) \
  | $(TEST_OBJ_DIR) check-clang check-criterion
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CRITERION_CFLAGS) $(TEST_CFLAGS) \
	  -MMD -MP -c $< -o $@

# Tool checks -----------------------------------------------------------------

check-pkg-config:
	$(call require_command,$(PKG_CONFIG),build tests)

check-clang:
	$(call require_command,$(CC),build the project)

check-criterion: check-pkg-config
	@$(PKG_CONFIG) --exists $(CRITERION) || { \
	  printf 'error: %s development files are required\n' '$(CRITERION)' >&2; exit 1; }

check-doxygen:
	$(call require_command,$(DOXYGEN),build docs)

check-valgrind:
	$(call require_command,$(VALGRIND),run tests under Valgrind)

# Fails early if a release package could not be completed.
check-release:
	@test '$(BUILD)' = release || { echo 'error: dist needs BUILD=release' >&2; exit 1; }
	@for file in $(RELEASE_FILES); do \
	  test -f "$$file" || { echo "error: $$file is missing" >&2; exit 1; }; \
	done

FORCE:

# Generated dependency files --------------------------------------------------

-include $(DEPS) $(TEST_DEPS)
