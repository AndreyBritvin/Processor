# === Конфигурация компилятора ===
CXX := g++
CXXFLAGS := -std=c++17 -g3 -O0 -Wall -Wextra -Wpedantic
#SANITIZE_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer
# CXXFLAGS += $(SANITIZE_FLAGS)
CXXFLAGS := -std=c++17 -g3 -O2 -Wall -Wextra -Wpedantic


# === Пути и заголовки ===
INCLUDES := -Iinclude -I../../Stack/include -I../include
LDFLAGS := -lm

# === Целевой файл ===
TARGET := proc.out

# === Исходные файлы ===
# Основные файлы проекта
SRCS := src/main.cpp src/elf_loader.cpp src/my_processor.cpp
# Файлы стека #TODO: remove
STACK_SRCS := ../../Stack/src/my_stack.cpp \
              ../../Stack/src/my_stack_protection.cpp \
              ../../Stack/src/my_stack_print.cpp

ALL_SRCS := $(SRCS) $(STACK_SRCS)

# === Объектные файлы (все кладем в папку build/) ===
# notdir убирает пути, patsubst меняет .cpp на build/%.o
OBJS := $(patsubst %.cpp,build/%.o,$(notdir $(ALL_SRCS)))

# === Автоматическое создание зависимостей от заголовков (.d файлы) ===
DEPFLAGS = -MMD -MP -MF $(@:.o=.d)

# === Цели ===
.PHONY: all clean run run_reg run_jump run_ram

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking $@"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $^ $(LDFLAGS)

# Правило для компиляции файлов из src/
build/%.o: src/%.cpp | build_dir
	@echo "Compiling $<"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(DEPFLAGS) -c $< -o $@

# Правило для компиляции файлов из Stack/
build/%.o: ../../Stack/src/%.cpp | build_dir
	@echo "Compiling $<"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) $(DEPFLAGS) -c $< -o $@

build_dir:
	@mkdir -p build

clean:
	@echo "Cleaning up..."
	@rm -rf build $(TARGET)

# Цели для запуска (можно расширять)
run: $(TARGET)
	@./$(TARGET) ../riscv-interpreter-task/bin/rv32i/test_add

run_sub: $(TARGET)
	@./$(TARGET) ../riscv-interpreter-task/bin/rv32i/test_sub
#@./$(TARGET) ../compiled/comp_test.txt

run_reg: $(TARGET)
	@./$(TARGET) ../compiled/registers_code_asm.txt

# Подключаем сгенерированные файлы зависимостей (если они есть)
-include $(OBJS:.o=.d)