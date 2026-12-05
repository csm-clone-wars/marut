
# ==========================================
# Configuration
# ==========================================

CC       := gcc
TARGET   := marut

STD      := c11

WARNINGS := -Wall -Wextra -Wpedantic
CPPFLAGS := -Iinclude -MMD -MP

DEBUG_FLAGS   := -g -O0 -fno-omit-frame-pointer
RELEASE_FLAGS := -O2

BUILD := build

# ==========================================
# Source files
# ==========================================

SOURCES := $(wildcard src/*.c)

# ==========================================
# Build directories and objects
# ==========================================

DEBUG_DIR := $(BUILD)/debug
RELEASE_DIR := $(BUILD)/release

DEBUG_TARGET := $(TARGET)-debug
RELEASE_TARGET := $(TARGET)

DEBUG_OBJECTS := $(patsubst src/%.c,$(DEBUG_DIR)/%.o,$(SOURCES))
RELEASE_OBJECTS := $(patsubst src/%.c,$(RELEASE_DIR)/%.o,$(SOURCES))

DEBUG_DEPS := $(DEBUG_OBJECTS:.o=.d)
RELEASE_DEPS := $(RELEASE_OBJECTS:.o=.d)

# ==========================================
# Build rules
# ==========================================

.PHONY: all debug release clean rebuild

# Default build
all: debug

debug: $(DEBUG_TARGET)

release: $(RELEASE_TARGET)

# ==========================================
# Debug build
# ==========================================

$(DEBUG_TARGET): $(DEBUG_OBJECTS)
	@echo "  LINK    $@"
	@$(CC) -o $@ $^

$(DEBUG_DIR)/%.o: src/%.c | $(DEBUG_DIR)
	@echo "  CC      $< (debug)"
	@$(CC) $(CPPFLAGS) -std=$(STD) $(WARNINGS) $(DEBUG_FLAGS) -c $< -o $@

# ==========================================
# Release build
# ==========================================

$(RELEASE_TARGET): $(RELEASE_OBJECTS)
	@echo "  LINK    $@"
	@$(CC) -o $@ $^

$(RELEASE_DIR)/%.o: src/%.c | $(RELEASE_DIR)
	@echo "  CC      $< (release)"
	@$(CC) $(CPPFLAGS) -std=$(STD) $(WARNINGS) $(RELEASE_FLAGS) -c $< -o $@

# ==========================================
# Create build directories
# ==========================================

$(DEBUG_DIR) $(RELEASE_DIR):
	@mkdir -p $@

# ==========================================
# Utilities
# ==========================================

clean:
	@echo "  CLEAN"
	@rm -rf $(BUILD) $(DEBUG_TARGET) $(RELEASE_TARGET)

rebuild: clean debug

# ==========================================
# Header dependencies
# ==========================================

-include $(DEBUG_DEPS)
-include $(RELEASE_DEPS)
