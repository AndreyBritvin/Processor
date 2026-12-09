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
	@echo ""
	@echo "----------------------------------------"
	@echo "Running RV32I tests..."
	@echo "----------------------------------------"
	@for test in riscv-interpreter-task/bin/rv32i/*; do \
		if [ -f "$$test" ] && [ -x "$$test" ]; then \
			echo "Running: $$test"; \
			./processor/proc.out "$$test" || exit 1; \
			echo ""; \
		fi \
	done
	@echo ""
	@echo "----------------------------------------"
	@echo "Running RV32IM tests..."
	@echo "----------------------------------------"
	@for test in riscv-interpreter-task/bin/rv32im/*; do \
		if [ -f "$$test" ] && [ -x "$$test" ]; then \
			echo "Running: $$test"; \
			./processor/proc.out "$$test" || exit 1; \
			echo ""; \
		fi \
	done
	@echo ""
	@echo "----------------------------------------"
	@echo "Running ALGO tests..."
	@echo "----------------------------------------"
	@for test in riscv-interpreter-task/bin/algo/*; do \
		if [ -f "$$test" ] && [ -x "$$test" ]; then \
			echo "Running: $$test"; \
			./processor/proc.out "$$test" || exit 1; \
			echo ""; \
		fi \
	done
	@echo ""
	@echo "----------------------------------------"
	@echo "Running ECHO tests..."
	@echo "----------------------------------------"
	@for test in riscv-interpreter-task/bin/echo/*; do \
		if [ -f "$$test" ] && [ -x "$$test" ]; then \
			echo "Running: $$test"; \
			./processor/proc.out "$$test" || exit 1; \
			echo ""; \
		fi \
	done
	@echo ""
	@echo "----------------------------------------"
	@echo "Running EXIT_CODE_ARGV tests..."
	@echo "----------------------------------------"
	@for test in riscv-interpreter-task/bin/exit_code_argv/*; do \
		if [ -f "$$test" ] && [ -x "$$test" ]; then \
			echo "Running: $$test"; \
			./processor/proc.out "$$test" || exit 1; \
			echo ""; \
		fi \
	done
	@echo ""
	@echo "----------------------------------------"
	@echo "Running RECURSIVE tests..."
	@echo "----------------------------------------"
	@for test in riscv-interpreter-task/bin/rec/*; do \
		if [ -f "$$test" ] && [ -x "$$test" ]; then \
			echo "Running: $$test"; \
			./processor/proc.out "$$test" || exit 1; \
			echo ""; \
		fi \
	done
	@echo ""
	@echo "=== All Tests Passed ==="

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