CC = gcc
CFLAGS = -Wall -Wextra -Werror -ggdb -std=c23 -Iinclude -MMD -MP
LDFLAGS = -lraylib -lm 

SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
OUTPUT = $(BIN_DIR)/game

SRC = $(shell find $(SRC_DIR) -name '*.c')
OBJ = $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP = $(OBJ:.o=.d)

all: $(OUTPUT)

$(OUTPUT): $(OBJ)
	@mkdir -p $(BIN_DIR)
	@echo "[LINK] $@"
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "[CC] $<"
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean
