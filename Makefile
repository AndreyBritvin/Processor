# ============================================================================
# Top-level Makefile for RISC-V Interpreter
# ============================================================================

.PHONY: all build test clean run_tests help

# Цели по умолчанию
all: build test

# Сборка интерпретатора и тестов
build:
	@echo "=== Building RISC-V Interpreter ==="
	@$(MAKE) -C processor
	@echo ""
	@echo "=== Building Test Binaries ==="
	@$(MAKE) -C riscv-interpreter-task

# Запуск всех тестов (CI/CD style)
test: build
	@echo ""
	@echo "=== Running All Tests ==="
	@$(MAKE) run_tests

# Целевой запуск тестов
run_tests:
	make -C riscv-interpreter-task test INTERPRETER=../processor/proc.out

# Очистка
clean:
	@echo "=== Cleaning up ==="
	@$(MAKE) -C processor clean
	@$(MAKE) -C riscv-interpreter-task clean
	@echo "=== Clean complete ==="

# Помощь
help:
	@echo "Available targets:"
	@echo "  all    - Build everything and run tests (default)"
	@echo "  build  - Build interpreter and test binaries"
	@echo "  test   - Run all tests"
	@echo "  clean  - Remove all build artifacts"
	@echo "  help   - Show this help message"