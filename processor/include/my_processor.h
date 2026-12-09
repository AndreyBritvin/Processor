#ifndef MY_PROCESSOR_H_
#define MY_PROCESSOR_H_

#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <vector>
#include <string>

// ============================================================================
// МАКРОСЫ ДЛЯ ДЕКОДИРОВАНИЯ RISC-V (RV32I)
// ============================================================================
#define RV_OPCODE(instr)  ((instr) & 0x7F)
#define RV_RD(instr)      (((instr) >> 7) & 0x1F)
#define RV_FUNCT3(instr)  (((instr) >> 12) & 0x7)
#define RV_RS1(instr)     (((instr) >> 15) & 0x1F)
#define RV_RS2(instr)     (((instr) >> 20) & 0x1F)
#define RV_FUNCT7(instr)  (((instr) >> 25) & 0x7F)

// Immediate values with sign extension
#define RV_IMM_I(instr)   ((int32_t)(instr) >> 20)
#define RV_IMM_S(instr)   (((int32_t)((instr) & 0xFE000000) >> 20) | (((instr) >> 7) & 0x1F))
#define RV_IMM_B(instr)   (((int32_t)((instr) & 0x80000000) >> 19) | ((instr) & 0x800) | (((instr) >> 20) & 0x7E0) | (((instr) >> 7) & 0x1E))
#define RV_IMM_B(instr)   ( \
    (((int32_t)(instr) >> 31) << 12) | \
    (((instr) >> 20) & 0x7E0) | \
    (((instr) >> 7) & 0x1E) | \
    (((instr) << 4) & 0x800) \
)
#define RV_IMM_U(instr)   ((instr) & 0xFFFFF000)
#define RV_IMM_J(instr)   (((int32_t)((instr) & 0x80000000) >> 11) | ((instr) & 0xFF000) | (((instr) >> 9) & 0x800) | (((instr) >> 20) & 0x7FE))

// ============================================================================
// СТРУКТУРА ПРОЦЕССОРА
// ============================================================================
struct CPU {
    static constexpr size_t NUM_REGISTERS = 32;
    static constexpr size_t MEMORY_SIZE   = 64 * 1024 * 1024; // 64 МБ

    uint32_t regs[NUM_REGISTERS];
    uint32_t fregs[NUM_REGISTERS];
    uint32_t pc;
    std::vector<uint8_t> mem;
    
    bool is_halted;
    int exit_code;
    uint64_t cycles;

    CPU() : pc(0), is_halted(false), exit_code(0), cycles(0) {
        for (size_t i = 0; i < NUM_REGISTERS; ++i) {
            regs[i]  = 0;
            fregs[i] = 0;
        }
        mem.resize(MEMORY_SIZE, 0);
    }

    void reset() {
        pc = 0;
        is_halted = false;
        exit_code = 0;
        cycles = 0;
        for (size_t i = 0; i < NUM_REGISTERS; ++i) {
            regs[i]  = 0;
            fregs[i] = 0;
        }
        std::fill(mem.begin(), mem.end(), 0);
    }
};

// ============================================================================
// ФУНКЦИИ
// ============================================================================
bool load_elf(CPU& cpu, const std::string& filepath, int argc, char* argv[]);
void run_code(CPU& cpu);
void cpu_dump(const CPU& cpu);

#endif // MY_PROCESSOR_H_