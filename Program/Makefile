# Компиляторы и флаги
CXX = g++
CC = gcc
CXXFLAGS = -std=c++11 -Wall -O2 -Iinclude -Iminifb/include
CFLAGS = -Wall -O2 -Iminifb/include -Iminifb/src -Iminifb/src/x11 -DUSE_X11 -Wno-unused-function
LDFLAGS = -lX11 -lpthread -lXrandr -lXi -ldl -lm

# Директории
SRC_DIR = src
MINIFB_DIR = minifb
BUILD_DIR = build
BIN_DIR = bin

# ---- Находим все ваши .cpp файлы (включая подпапки) ----
SOURCES = $(shell find $(SRC_DIR) -type f -name "*.cpp")

# ---- Только нужные файлы minifb для Linux/X11 ----
MINIFB_SOURCES_C = \
    $(MINIFB_DIR)/src/MiniFB_common.c \
    $(MINIFB_DIR)/src/MiniFB_internal.c \
    $(MINIFB_DIR)/src/MiniFB_linux.c \
    $(MINIFB_DIR)/src/MiniFB_timer.c \
    $(MINIFB_DIR)/src/x11/X11MiniFB.c \
    $(MINIFB_DIR)/src/x11/X11MiniFB_scale_funcs.c

MINIFB_SOURCES_CPP = $(MINIFB_DIR)/src/MiniFB_cpp.cpp

# ---- Преобразуем в объектные файлы ----
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
MINIFB_OBJECTS_C = $(patsubst $(MINIFB_DIR)/src/%.c,$(BUILD_DIR)/minifb/%.o,$(MINIFB_SOURCES_C))
MINIFB_OBJECTS_CPP = $(patsubst $(MINIFB_DIR)/src/%.cpp,$(BUILD_DIR)/minifb/%.o,$(MINIFB_SOURCES_CPP))

ALL_OBJECTS = $(OBJECTS) $(MINIFB_OBJECTS_C) $(MINIFB_OBJECTS_CPP)

# Исполняемый файл
TARGET = $(BIN_DIR)/program

.PHONY: all clean run rebuild debug

all: $(TARGET)

# Создание директорий
$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $@

# ---- Правила компиляции ----
# Ваши файлы
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# C файлы minifb
$(BUILD_DIR)/minifb/%.o: $(MINIFB_DIR)/src/%.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# C++ файлы minifb
$(BUILD_DIR)/minifb/%.o: $(MINIFB_DIR)/src/%.cpp | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Линковка
$(TARGET): $(ALL_OBJECTS) | $(BIN_DIR)
	$(CXX) $^ -o $@ $(LDFLAGS)

# ---- Запуск ----
run: $(TARGET)
	./$(TARGET)

quick-run:
	./$(TARGET)

rebuild: clean all run

# ---- Очистка ----
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# ---- Отладка ----
debug:
	@echo "=== Your source files ==="
	@echo "$(SOURCES)"
	@echo ""
	@echo "=== Minifb C files ==="
	@echo "$(MINIFB_SOURCES_C)"
	@echo ""
	@echo "=== Minifb C++ files ==="
	@echo "$(MINIFB_SOURCES_CPP)"
	@echo ""
	@echo "=== All object files ==="
	@echo "$(ALL_OBJECTS)"