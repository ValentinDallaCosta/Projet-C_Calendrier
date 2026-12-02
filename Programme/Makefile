CC := gcc
CFLAGS := -std=c11 -pedantic -Wall -Wextra -Iheader

SRC_DIR := code
BUILD_DIR := build
TARGET := testcalendrier

MODULE_SRC := $(SRC_DIR)/date.c $(SRC_DIR)/evenement.c $(SRC_DIR)/calendrier.c $(SRC_DIR)/trieurcalendrier.c
TEST_SRC := $(SRC_DIR)/testcalendrier.c
MODULE_OBJ := $(MODULE_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
TEST_OBJ := $(BUILD_DIR)/testcalendrier.o

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(MODULE_OBJ) $(TEST_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

test: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)
