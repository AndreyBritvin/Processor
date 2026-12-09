#include <stdio.h>
#include <string.h>
#include "my_processor.h"

int main(const int argc, const char **argv) {
    // printf("=== RISC-V Interpreter Started ===\n");
    
    if (argc < 2) {
        printf("Usage: %s <program.elf> [args...]\n", argv[0]);
        return 1;
    }

    CPU cpu;
    const char* elf_path = argv[1];
    
    // Prepare arguments for the guest program
    int guest_argc = argc - 1;
    const char** guest_argv = argv + 1;

    // Make the guest program think its argv[0] is the ELF file name
    char** mutable_guest_argv = const_cast<char**>(guest_argv);
    mutable_guest_argv[0] = const_cast<char*>(elf_path);

    // printf("Loading ELF: %s...\n", elf_path);
    if (!load_elf(cpu, elf_path, guest_argc, mutable_guest_argv)) {
        printf("Failed to load ELF file.\n");
        return 1;
    }

    // printf("ELF loaded successfully.\n");
    // printf("Entry point (PC): 0x%08X\n", cpu.pc);
    // printf("Stack pointer (SP): 0x%08X\n", cpu.regs[2]);
    // printf("Starting execution...\n\n");

    // RUN
    run_code(cpu);

    // printf("\n=== Execution Finished ===\n");
    // printf("Exit code: %d\n", cpu.exit_code);
    // printf("Total cycles: %lu\n", (unsigned long)cpu.cycles);
    
    return cpu.exit_code;
}