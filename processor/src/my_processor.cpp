#include "my_processor.h"
#include <stdio.h>
#include <stdlib.h>

// ============================================================================
// ОТЛАДОЧНЫЙ ДАМП СОСТОЯНИЯ CPU
// ============================================================================
void cpu_dump(const CPU& cpu) {
    printf("\n========== CPU DUMP ==========\n");
    printf("PC     : 0x%08X\n", cpu.pc);
    printf("Cycles : %lu\n", (unsigned long)cpu.cycles);
    printf("Halted : %s\n", cpu.is_halted ? "YES" : "NO");
    printf("----------------------------\n");
    
    // Печать регистров по 4 в строку для компактности
    for (int i = 0; i < 32; i += 4) {
        printf("x%-2d: 0x%08X  x%-2d: 0x%08X  x%-2d: 0x%08X  x%-2d: 0x%08X\n",
            i,   cpu.regs[i],
            i + 1, cpu.regs[i + 1],
            i + 2, cpu.regs[i + 2],
            i + 3, cpu.regs[i + 3]);
    }
    
    printf("----------------------------\n");
    // Дамп верхушки стека (адрес в x2)
    uint32_t sp = cpu.regs[2];
    printf("SP (x2): 0x%08X\n", sp);
    if (sp < CPU::MEMORY_SIZE) {
        printf("Mem[SP]: 0x%08X\n", *(uint32_t*)&cpu.mem[sp]);
        printf("Mem[SP+4]: 0x%08X\n", *(uint32_t*)&cpu.mem[sp + 4]);
    }
    printf("==============================\n\n");
}

// ============================================================================
// ОСНОВНОЙ ЦИКЛ ИНТЕРПРЕТАЦИИ
// ============================================================================
void run_code(CPU& cpu) {
    bool is_valid_code = true;

    while (!cpu.is_halted && is_valid_code) {
        uint32_t instr = 0;
        if ((uint64_t) cpu.pc + 10 >= CPU::MEMORY_SIZE) {
            printf("Error: PC out of bounds (0x%08X)\n", cpu.pc);
            is_valid_code = false;
            break;
        }
        memcpy(&instr, &cpu.mem[cpu.pc], 4);

        uint32_t opcode = RV_OPCODE(instr);
        uint32_t rd     = RV_RD(instr);
        uint32_t rs1    = RV_RS1(instr);
        uint32_t rs2    = RV_RS2(instr);
        uint32_t funct3 = RV_FUNCT3(instr);
        uint32_t funct7 = RV_FUNCT7(instr);

        bool executed = false;
        // Execute the instruction using the macro definitions from command_descriptions.cpp
        #include "../command_descriptions.cpp"

        if (!executed) {
            printf("\n[ERROR] Unknown instruction 0x%08X at PC 0x%08X. Halting.\n", instr, cpu.pc);
            is_valid_code = false;
        } 
        else {
            // Update PC. In branches-macros already we are making "-4", so here "+4" gives totally "+0" and only jump address is left
            cpu.pc += 4;
            cpu.regs[0] = 0;
            cpu.cycles++;
        }
        
        // if (cpu.cycles % 1000 == 0) cpu_dump(cpu);
    }

    if (!is_valid_code) {
        cpu_dump(cpu);
        // printf("Fatal error: Invalid instruction 0x%08X at PC 0x%08X\n", 
        //         *(uint32_t*)&cpu.mem[cpu.pc], cpu.pc);
    }
}