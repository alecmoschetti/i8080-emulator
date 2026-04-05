# Some useful docs and tutorials regarding Make if a reference or refresher is needed:
# 	- https://makefiletutorial.com/
# 	- https://www.gnu.org/software/make/
# 	- https://www.gnu.org/software/make/manual/make.pdf

CC = gcc
# Chose gnu23 as the C standard arbitrarily, we can use another C standard if preferred. E.g., C11 or C99
# -Iinclude specifies that our shared headers will be `./include` directory so we don't have to specify in the source code
CFLAGS = -std=gnu23 -Wall -Wextra -Iinclude

#TODO: When the time is necessary to build C++ files, add C++ compiler and flags

DEBUG_FLAGS = -g -O0
DEPLOY_FLAGS = -O2

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
TARGET = emulator

TEST_SRC = $(wildcard tests/*.c)
TEST_OBJ = $(TEST_SRC:.c=.o)
TEST_EXE = tests/test_emulator

.PHONY: all debug clean test

all: CFLAGS += $(DEPLOY_FLAGS)
all: $(TARGET)

debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

test: $(TEST_EXE)
	./$(TEST_EXE)

$(TEST_EXE): $(TEST_OBJ)
	$(CC) -o $@ $^

$(TARGET): $(OBJ)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

print:
	@echo "TEST_SRC: $(TEST_SRC)"
	@echo "TEST_OBJ: $(TEST_OBJ)"

clean:
	rm -f $(OBJ) $(TARGET) $(TEST_OBJ) $(TEST_EXE)
