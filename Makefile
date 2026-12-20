# Food Expiry and Waste Reduction System
CC       := gcc
CXX      := g++
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -Iinclude -MMD -MP
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -MMD -MP
LDLIBS   := -lm
GTEST_LIBS := -lgtest -lgtest_main -lpthread

BUILD_DIR := build
APP       := $(BUILD_DIR)/food_waste_manager
TEST_BIN  := $(BUILD_DIR)/run_tests

LIB_SRCS  := $(filter-out src/main.c,$(wildcard src/*.c))
LIB_OBJS  := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(LIB_SRCS))
MAIN_OBJ  := $(BUILD_DIR)/main.o
TEST_SRCS := $(wildcard tests/*.cpp)
TEST_OBJS := $(patsubst tests/%.cpp,$(BUILD_DIR)/tests/%.o,$(TEST_SRCS))

.PHONY: all run test clean

all: $(APP)

$(APP): $(MAIN_OBJ) $(LIB_OBJS)
	$(CC) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/tests/%.o: tests/%.cpp | $(BUILD_DIR)/tests
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_BIN): $(TEST_OBJS) $(LIB_OBJS)
	$(CXX) $^ -o $@ $(GTEST_LIBS) $(LDLIBS)

$(BUILD_DIR) $(BUILD_DIR)/tests:
	mkdir -p $@

run: $(TARGET)
	if not exist data mkdir data
	if not exist build\data mkdir build\data
	xcopy /E /I /Y data build\data
	.\build\food_waste_manager.exe	

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf $(BUILD_DIR) data/report.txt

-include $(wildcard $(BUILD_DIR)/*.d) $(wildcard $(BUILD_DIR)/tests/*.d)
