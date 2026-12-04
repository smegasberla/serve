# ---------------------------------------------------------------------------
# Generic C Makefile
#   - Auto-discovers every .c file under SRC_DIR, no need to list files
#   - .o files go to build/, mirroring the src/ subdirectory structure
#   - Final binary goes to bin/
#   - `make` always cleans first, so every build is a full fresh build
#   - `make compiledb` generates compile_commands.json for clangd/LSP
# ---------------------------------------------------------------------------

TARGET_NAME := serve

SRC_DIR     := src
BUILD_DIR   := build
BIN_DIR     := bin
TARGET      := $(BIN_DIR)/$(TARGET_NAME)

CC          := clang
STD         := -std=c11
WARNINGS    := -Wall -Wextra -Wpedantic
# Add extra -I paths here (e.g. vendored/header-only deps)
INCLUDES    := -I$(SRC_DIR) -Ithird_party/os-check

CFLAGS      := $(STD) $(WARNINGS) $(INCLUDES) -MMD -MP
LDFLAGS     :=
LDLIBS      :=

# ---- Auto-discovery: every .c file under SRC_DIR, any depth ----
SRCS        := $(shell find $(SRC_DIR) -name '*.c')
OBJS        := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS        := $(OBJS:.o=.d)

# ---- Passing arguments to the program ----
#   make run -- --port 8080     arguments after '--' reach the binary
#   make run ARGS="--port 8080" same thing, no '--' needed
# The '--' is required: make parses anything starting with '-' as its own
# option, so 'make run --port 8080' fails with make's usage/help text
# before this file is even read.
ifeq (run,$(firstword $(MAKECMDGOALS)))
  RUN_ARGS := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
  ifeq ($(strip $(RUN_ARGS)),)
    RUN_ARGS := $(ARGS)
  endif
  ifneq ($(strip $(RUN_ARGS)),)
    $(eval .PHONY: $(RUN_ARGS))
    $(eval $(RUN_ARGS): ; @:)
  endif
endif

.PHONY: all clean compiledb run

# Default target: always clean, then build from scratch
all: clean $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJS) $(LDFLAGS) -o $@ $(LDLIBS)
	@echo "Built $@"

# Pattern rule: build/foo/bar.o from src/foo/bar.c
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(BUILD_DIR) $(BIN_DIR)

# Pull in auto-generated header dependencies (harmless if missing)
-include $(DEPS)

# ---------------------------------------------------------------------------
# compile_commands.json forclangd / LSP intellisense
#   Tries `bear` first (most accurate: captures the real compiler invocation).
#   Falls back to the `compiledb` Python tool if bear isn't installed.
# ---------------------------------------------------------------------------
compiledb:
	@if command -v bear >/dev/null 2>&1; then \
		bear -- $(MAKE) all; \
	elif command -v compiledb >/dev/null 2>&1; then \
		compiledb make all; \
	else \
		echo "Neither 'bear' nor 'compiledb' found."; \
		echo "Install one of:"; \
		echo "  sudo apt install bear      # Debian/Ubuntu"; \
		echo "  sudo pacman -S bear        # Arch"; \
		echo "  brew install bear          # macOS"; \
		echo "  pip install compiledb      # cross-platform fallback"; \
		exit 1; \
	fi
	@echo "compile_commands.json generated."

# example of use: make run -- --port 8080
# result: <binary> --port 8080
run: all
	./$(TARGET) $(RUN_ARGS)
	
