
#define DONTCARE 0xFF
#define RV_INSTR_DEF(NAME, OPCODE, FUNCT3, FUNCT7, ACTION) \
    if (!executed && opcode == (OPCODE) && \
        ((FUNCT3) == DONTCARE || funct3 == (FUNCT3)) && \
        ((FUNCT7) == DONTCARE || funct7 == (FUNCT7))) { \
        ACTION; \
        executed = true; \
    }

// --- R-Type (Register) ---
RV_INSTR_DEF(ADD,  0x33, 0x0, 0x00, cpu.regs[rd] = cpu.regs[rs1] + cpu.regs[rs2])
RV_INSTR_DEF(SUB,  0x33, 0x0, 0x20, cpu.regs[rd] = cpu.regs[rs1] - cpu.regs[rs2])
RV_INSTR_DEF(XOR,  0x33, 0x4, 0x00, cpu.regs[rd] = cpu.regs[rs1] ^ cpu.regs[rs2])
RV_INSTR_DEF(OR,   0x33, 0x6, 0x00, cpu.regs[rd] = cpu.regs[rs1] | cpu.regs[rs2])
RV_INSTR_DEF(AND,  0x33, 0x7, 0x00, cpu.regs[rd] = cpu.regs[rs1] & cpu.regs[rs2])
RV_INSTR_DEF(SLT,  0x33, 0x2, 0x00, cpu.regs[rd] = (int32_t)cpu.regs[rs1] < (int32_t)cpu.regs[rs2] ? 1 : 0)
RV_INSTR_DEF(SLTU, 0x33, 0x3, 0x00, cpu.regs[rd] = cpu.regs[rs1] < cpu.regs[rs2] ? 1 : 0)
RV_INSTR_DEF(SLL,  0x33, 0x1, 0x00, cpu.regs[rd] = cpu.regs[rs1] << (cpu.regs[rs2] & 0x1F))
RV_INSTR_DEF(SRL,  0x33, 0x5, 0x00, cpu.regs[rd] = cpu.regs[rs1] >> (cpu.regs[rs2] & 0x1F))
RV_INSTR_DEF(SRA,  0x33, 0x5, 0x20, cpu.regs[rd] = (int32_t)cpu.regs[rs1] >> (cpu.regs[rs2] & 0x1F))

// --- I-Type (Immediate) ---
RV_INSTR_DEF(ADDI,  0x13, 0x0, DONTCARE, cpu.regs[rd] = cpu.regs[rs1] + RV_IMM_I(instr))
RV_INSTR_DEF(XORI,  0x13, 0x4, DONTCARE, cpu.regs[rd] = cpu.regs[rs1] ^ RV_IMM_I(instr))
RV_INSTR_DEF(ORI,   0x13, 0x6, DONTCARE, cpu.regs[rd] = cpu.regs[rs1] | RV_IMM_I(instr))
RV_INSTR_DEF(ANDI,  0x13, 0x7, DONTCARE, cpu.regs[rd] = cpu.regs[rs1] & RV_IMM_I(instr))
RV_INSTR_DEF(SLTI,  0x13, 0x2, DONTCARE, cpu.regs[rd] = (int32_t)cpu.regs[rs1] < RV_IMM_I(instr) ? 1 : 0)
RV_INSTR_DEF(SLTIU, 0x13, 0x3, DONTCARE, cpu.regs[rd] = cpu.regs[rs1] < (uint32_t)RV_IMM_I(instr) ? 1 : 0)
RV_INSTR_DEF(SLLI,  0x13, 0x1, 0x00, cpu.regs[rd] = cpu.regs[rs1] << (instr >> 20 & 0x1F))
RV_INSTR_DEF(SRLI,  0x13, 0x5, 0x00, cpu.regs[rd] = cpu.regs[rs1] >> (instr >> 20 & 0x1F))
RV_INSTR_DEF(SRAI,  0x13, 0x5, 0x20, cpu.regs[rd] = (int32_t)cpu.regs[rs1] >> (instr >> 20 & 0x1F))

// --- Load / Store ---
RV_INSTR_DEF(LB,  0x03, 0x0, DONTCARE, cpu.regs[rd] = (int8_t)cpu.mem[cpu.regs[rs1] + RV_IMM_I(instr)])
RV_INSTR_DEF(LH,  0x03, 0x1, DONTCARE, cpu.regs[rd] = (int16_t)*(int16_t*)&cpu.mem[cpu.regs[rs1] + RV_IMM_I(instr)])
RV_INSTR_DEF(LW,  0x03, 0x2, DONTCARE, cpu.regs[rd] = *(uint32_t*)&cpu.mem[cpu.regs[rs1] + RV_IMM_I(instr)])
RV_INSTR_DEF(LBU, 0x03, 0x4, DONTCARE, cpu.regs[rd] = cpu.mem[cpu.regs[rs1] + RV_IMM_I(instr)])
RV_INSTR_DEF(LHU, 0x03, 0x5, DONTCARE, cpu.regs[rd] = *(uint16_t*)&cpu.mem[cpu.regs[rs1] + RV_IMM_I(instr)])

RV_INSTR_DEF(SB, 0x23, 0x0, DONTCARE, cpu.mem[cpu.regs[rs1] + RV_IMM_S(instr)] = (uint8_t)cpu.regs[rs2])
RV_INSTR_DEF(SH, 0x23, 0x1, DONTCARE, *(uint16_t*)&cpu.mem[cpu.regs[rs1] + RV_IMM_S(instr)] = (uint16_t)cpu.regs[rs2])
RV_INSTR_DEF(SW, 0x23, 0x2, DONTCARE, *(uint32_t*)&cpu.mem[cpu.regs[rs1] + RV_IMM_S(instr)] = cpu.regs[rs2])

// --- Branch ---
#define BRANCH_COND(COND) \
    if ((int32_t)cpu.regs[rs1] COND (int32_t)cpu.regs[rs2]) { \
        cpu.pc += RV_IMM_B(instr) - 4; \
    }

RV_INSTR_DEF(BEQ,  0x63, 0x0, DONTCARE, BRANCH_COND(==))
RV_INSTR_DEF(BNE,  0x63, 0x1, DONTCARE, BRANCH_COND(!=))
RV_INSTR_DEF(BLT,  0x63, 0x4, DONTCARE, BRANCH_COND(<))
RV_INSTR_DEF(BGE,  0x63, 0x5, DONTCARE, BRANCH_COND(>=))
RV_INSTR_DEF(BLTU, 0x63, 0x6, DONTCARE, if (cpu.regs[rs1] < cpu.regs[rs2]) { cpu.pc += RV_IMM_B(instr) - 4; })
RV_INSTR_DEF(BGEU, 0x63, 0x7, DONTCARE, if (cpu.regs[rs1] >= cpu.regs[rs2]) { cpu.pc += RV_IMM_B(instr) - 4; })

// --- Upper Immediate & Jumps ---
RV_INSTR_DEF(LUI,   0x37, DONTCARE, DONTCARE, cpu.regs[rd] = RV_IMM_U(instr))
RV_INSTR_DEF(AUIPC, 0x17, DONTCARE, DONTCARE, cpu.regs[rd] = cpu.pc + RV_IMM_U(instr))
RV_INSTR_DEF(JAL,   0x6F, DONTCARE, DONTCARE, cpu.regs[rd] = cpu.pc + 4; cpu.pc += RV_IMM_J(instr) - 4)
RV_INSTR_DEF(JALR,  0x67, 0x0,  DONTCARE, uint32_t next_pc = cpu.pc + 4; cpu.regs[rd] = next_pc; cpu.pc = (cpu.regs[rs1] + RV_IMM_I(instr)) & ~1; cpu.pc -= 4)

// ============================================================================
// RV32M - Integer Multiplication/Division
// ============================================================================
RV_INSTR_DEF(MUL,    0x33, 0x0, 0x01, cpu.regs[rd] = (int32_t)cpu.regs[rs1] * (int32_t)cpu.regs[rs2])
RV_INSTR_DEF(MULH,   0x33, 0x1, 0x01, { int64_t res = (int64_t)(int32_t)cpu.regs[rs1] * (int64_t)(int32_t)cpu.regs[rs2]; cpu.regs[rd] = res >> 32; })
RV_INSTR_DEF(MULHSU, 0x33, 0x2, 0x01, { int64_t res = (int64_t)(int32_t)cpu.regs[rs1] * (int64_t)cpu.regs[rs2]; cpu.regs[rd] = res >> 32; })
RV_INSTR_DEF(MULHU,  0x33, 0x3, 0x01, { uint64_t res = (uint64_t)cpu.regs[rs1] * (uint64_t)cpu.regs[rs2]; cpu.regs[rd] = res >> 32; })
RV_INSTR_DEF(DIV,    0x33, 0x4, 0x01, cpu.regs[rd] = (int32_t)cpu.regs[rs2] == 0 ? 0xFFFFFFFF : (int32_t)cpu.regs[rs1] / (int32_t)cpu.regs[rs2])
RV_INSTR_DEF(DIVU,   0x33, 0x5, 0x01, cpu.regs[rd] = cpu.regs[rs2] == 0 ? 0xFFFFFFFF : cpu.regs[rs1] / cpu.regs[rs2])
RV_INSTR_DEF(REM,    0x33, 0x6, 0x01, cpu.regs[rd] = (int32_t)cpu.regs[rs2] == 0 ? (int32_t)cpu.regs[rs1] : (int32_t)cpu.regs[rs1] % (int32_t)cpu.regs[rs2])
RV_INSTR_DEF(REMU,   0x33, 0x7, 0x01, cpu.regs[rd] = cpu.regs[rs2] == 0 ? cpu.regs[rs1] : cpu.regs[rs1] % cpu.regs[rs2])

// ============================================================================
// RV32F - Single-Precision Floating-Point
// ============================================================================
RV_INSTR_DEF(FLW, 0x07, 0x2, DONTCARE, { uint32_t addr = cpu.regs[rs1] + RV_IMM_I(instr); cpu.fregs[rd] = *(uint32_t*)&cpu.mem[addr]; })
RV_INSTR_DEF(FSW, 0x27, 0x2, DONTCARE, { uint32_t addr = cpu.regs[rs1] + RV_IMM_S(instr); *(uint32_t*)&cpu.mem[addr] = cpu.fregs[rs2]; })
RV_INSTR_DEF(FADD_S,  0x53, 0x0, 0x00, { float a = *(float*)&cpu.fregs[rs1]; float b = *(float*)&cpu.fregs[rs2]; float res = a + b; cpu.fregs[rd] = *(uint32_t*)&res; })
RV_INSTR_DEF(FSUB_S,  0x53, 0x0, 0x04, { float a = *(float*)&cpu.fregs[rs1]; float b = *(float*)&cpu.fregs[rs2]; float res = a - b; cpu.fregs[rd] = *(uint32_t*)&res; })
RV_INSTR_DEF(FMUL_S,  0x53, 0x0, 0x08, { float a = *(float*)&cpu.fregs[rs1]; float b = *(float*)&cpu.fregs[rs2]; float res = a * b; cpu.fregs[rd] = *(uint32_t*)&res; })
RV_INSTR_DEF(FDIV_S,  0x53, 0x0, 0x0C, { float a = *(float*)&cpu.fregs[rs1]; float b = *(float*)&cpu.fregs[rs2]; float res = a / b; cpu.fregs[rd] = *(uint32_t*)&res; })
RV_INSTR_DEF(FCVT_W_S, 0x53, 0x0, 0x60, cpu.regs[rd] = (int32_t)*(float*)&cpu.fregs[rs1])
RV_INSTR_DEF(FCVT_S_W, 0x53, 0x0, 0x68, { float res = (float)(int32_t)cpu.regs[rs1]; cpu.fregs[rd] = *(uint32_t*)&res; })

// ============================================================================
// Zbb - Basic Bit-Manipulation
// ============================================================================
RV_INSTR_DEF(ANDN, 0x33, 0x7, 0x20, cpu.regs[rd] = cpu.regs[rs1] & ~cpu.regs[rs2])
RV_INSTR_DEF(ORN,  0x33, 0x6, 0x20, cpu.regs[rd] = cpu.regs[rs1] | ~cpu.regs[rs2])
RV_INSTR_DEF(XNOR, 0x33, 0x4, 0x20, cpu.regs[rd] = ~(cpu.regs[rs1] ^ cpu.regs[rs2]))
RV_INSTR_DEF(CLZ,  0x13, 0x1, 0x30, cpu.regs[rd] = cpu.regs[rs1] == 0 ? 32 : __builtin_clz(cpu.regs[rs1]))
RV_INSTR_DEF(CTZ,  0x13, 0x1, 0x31, cpu.regs[rd] = cpu.regs[rs1] == 0 ? 32 : __builtin_ctz(cpu.regs[rs1]))
RV_INSTR_DEF(CPOP, 0x13, 0x1, 0x32, cpu.regs[rd] = __builtin_popcount(cpu.regs[rs1]))
RV_INSTR_DEF(ROL,  0x33, 0x1, 0x30, { uint32_t sh = cpu.regs[rs2] & 0x1F; cpu.regs[rd] = sh ? (cpu.regs[rs1] << sh) | (cpu.regs[rs1] >> (32 - sh)) : cpu.regs[rs1]; })
RV_INSTR_DEF(ROR,  0x33, 0x5, 0x30, { uint32_t sh = cpu.regs[rs2] & 0x1F; cpu.regs[rd] = sh ? (cpu.regs[rs1] >> sh) | (cpu.regs[rs1] << (32 - sh)) : cpu.regs[rs1]; })
RV_INSTR_DEF(MIN,  0x33, 0x4, 0x01, cpu.regs[rd] = (int32_t)cpu.regs[rs1] < (int32_t)cpu.regs[rs2] ? cpu.regs[rs1] : cpu.regs[rs2])
RV_INSTR_DEF(MINU, 0x33, 0x5, 0x01, cpu.regs[rd] = cpu.regs[rs1] < cpu.regs[rs2] ? cpu.regs[rs1] : cpu.regs[rs2])
RV_INSTR_DEF(MAX,  0x33, 0x6, 0x01, cpu.regs[rd] = (int32_t)cpu.regs[rs1] > (int32_t)cpu.regs[rs2] ? cpu.regs[rs1] : cpu.regs[rs2])
RV_INSTR_DEF(MAXU, 0x33, 0x7, 0x01, cpu.regs[rd] = cpu.regs[rs1] > cpu.regs[rs2] ? cpu.regs[rs1] : cpu.regs[rs2])

// --- System ---
RV_INSTR_DEF(ECALL, 0x73, 0x0, 0x00,
    if (cpu.regs[17] == 93) { // SYS_exit
        cpu.exit_code = cpu.regs[10];
        cpu.is_halted = true;
    } else if (cpu.regs[17] == 64) { // SYS_write
        uint32_t fd = cpu.regs[10];
        uint32_t buf = cpu.regs[11];
        uint32_t count = cpu.regs[12];
        if (fd == 1 || fd == 2) {
            fwrite(&cpu.mem[buf], 1, count, fd == 1 ? stdout : stderr);
        }
        cpu.regs[10] = count;
    } else if (cpu.regs[17] == 63) { // SYS_read (нужен для test_echo)
        uint32_t fd = cpu.regs[10];
        uint32_t buf = cpu.regs[11];
        uint32_t count = cpu.regs[12];
        cpu.regs[10] = (fd == 0) ? fread(&cpu.mem[buf], 1, count, stdin) : 0;
    } else {
        printf("\n[WARNING] Unknown syscall a7=%u at PC 0x%08X. Halting.\n", cpu.regs[17], cpu.pc);
        cpu.is_halted = true;
    }
)

RV_INSTR_DEF(EBREAK, 0x73, 0x0, 0x01,
    printf("\n[EBREAK] Hit at PC: 0x%08X. Halting.\n", cpu.pc);
    cpu.is_halted = true;
)

#undef DONTCARE
#undef RV_INSTR_DEF
#undef BRANCH_COND