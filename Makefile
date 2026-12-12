.DEFAULT_GOAL := all

BIN := bin
CC := clang
CFLAGS += -std=c23 -Wall -Wextra -Werror -fPIC
CPPFLAGS += -I$(CURDIR)/$(INC)
DEPS = $(OBJS:.o=.d)
INC := include
LDFLAGS += -shared
LIB := $(BIN)/libdsv-io.so
OBJ := obj
OBJS = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRCS))
SRC := src
SRCS = $(wildcard $(SRC)/*.c)

all: $(LIB)

clean:
	$(RM) -rf $(BIN) $(OBJ)

$(BIN):
	mkdir -p $@

$(LIB): $(OBJS) | $(BIN)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJ):
	mkdir -p $@

$(OBJ)/%.o: $(SRC)/%.c | $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

.PHONY: all clean
