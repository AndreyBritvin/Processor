# PROG_NAME = factorial_v2

all:
	make -C processor
# 	processor/proc.out compiled/$(PROG_NAME)_asm.txt

	make -C riscv-interpreter-task test
