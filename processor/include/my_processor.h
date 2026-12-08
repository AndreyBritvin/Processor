#ifndef MY_PROCESSOR_H_
#define MY_PROCESSOR_H_
#include <stdlib.h>
#include <my_stack.h>
#include <stdint.h>
#include <assert.h>
#include "commands_enum.h"
#include "utils.h"

static const char       SIGNATURE[] = "LychokBest";
static const uint64_t      CODE_VER = 12;

static const size_t   REGISTERS_COUNT = 16;
static const uint64_t        CMD_MASK = 0b00011111;
static const size_t   MAX_COMMAND_LEN = 128;
static const size_t      MAX_RAM_SIZE = 21 * 21;

static const size_t DEFAULT_RET_STACK_SIZE = 32;
static const size_t DEFAULT_STACK_SIZE     = 32;

typedef double proc_val_t;

enum proc_errors
{
    // SUCCESS         = 0,
    ERROR_SIGNATURE = 1,
};

enum proc_coommands_argument
{
    IMMEDIATE_VALUE = 0b001 << 5,
    REGISTER_VALUE  = 0b010 << 5,
    RAM_VALUE       = 0b100 << 5,
};

struct proc_code_t
{
    size_t         size;
    proc_val_t     *arr;
};

// Упрощенная структура CPU для контекста
struct CPU {
    static constexpr size_t NUM_REGISTERS = 32;
    static constexpr size_t MEMORY_SIZE = 64 * 1024 * 1024; // 64 МБ
    
    uint32_t regs[NUM_REGISTERS];
    uint32_t pc;
    std::vector<uint8_t> mem;
    bool is_halted;
    int exit_code;

    CPU() : pc(0), is_halted(false), exit_code(0) {
        for (size_t i = 0; i < NUM_REGISTERS; ++i) regs[i] = 0;
        mem.resize(MEMORY_SIZE, 0);
    }
};

err_code_t run_code(proc_code_t code);
bool check_signature(char *signature, uint64_t version);

err_code_t read_code(const char *input_filename, proc_code_t *code);
err_code_t proc_ctor(proc_t *proc, proc_code_t code);
err_code_t proc_dtor(proc_t *proc);
err_code_t processor_dump(proc_t proc);

err_code_t print_RAM(proc_t proc);
err_code_t print_ret_val_stack(my_stack_t ret_val_stack);

proc_val_t* get_arg(proc_t *proc);

#endif // MY_PROCESSOR_H_
