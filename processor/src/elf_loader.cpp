#include "elf_loader.h"
#include <fstream>
#include <cstring>
#include <iostream>
#include <stdexcept>

// Константы ELF
constexpr uint8_t ELF_MAGIC_0 = 0x7F;
constexpr uint8_t ELF_MAGIC_1 = 'E';
constexpr uint8_t ELF_MAGIC_2 = 'L';
constexpr uint8_t ELF_MAGIC_3 = 'F';
constexpr uint8_t ELFCLASS32 = 1;
constexpr uint8_t ELFDATA2LSB = 1; // Little-Endian
constexpr uint16_t EM_RISCV = 0xF3;
constexpr uint32_t PT_LOAD = 1;

bool load_elf(CPU& cpu, const std::string& filepath, int argc, char* argv[]) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file '" << filepath << "'\n";
        return false;
    }

    // 1. Читаем и проверяем ELF Header
    Elf32_Ehdr ehdr;
    file.read(reinterpret_cast<char*>(&ehdr), sizeof(ehdr));
    if (!file) {
        std::cerr << "Error: Failed to read ELF header\n";
        return false;
    }

    // Проверка магического числа
    if (ehdr.e_ident[0] != ELF_MAGIC_0 || ehdr.e_ident[1] != ELF_MAGIC_1 ||
        ehdr.e_ident[2] != ELF_MAGIC_2 || ehdr.e_ident[3] != ELF_MAGIC_3) {
        std::cerr << "Error: Not a valid ELF file (bad magic)\n";
        return false;
    }

    // Проверка разрядности и порядка байт
    if (ehdr.e_ident[4] != ELFCLASS32) {
        std::cerr << "Error: Not a 32-bit ELF file\n";
        return false;
    }
    if (ehdr.e_ident[5] != ELFDATA2LSB) {
        std::cerr << "Error: Not a Little-Endian ELF file\n";
        return false;
    }

    // Проверка архитектуры
    if (ehdr.e_machine != EM_RISCV) {
        std::cerr << "Error: Not a RISC-V ELF file (machine: 0x" << std::hex << ehdr.e_machine << ")\n";
        return false;
    }

    // 2. Сбрасываем состояние CPU
    std::fill(std::begin(cpu.regs), std::end(cpu.regs), 0);
    cpu.regs[0] = 0; // x0 жестко зашит в 0
    cpu.pc = 0;
    cpu.is_halted = false;
    cpu.exit_code = 0;
    std::fill(cpu.mem.begin(), cpu.mem.end(), 0); // Очищаем память

    // 3. Загружаем сегменты (Program Headers)
    for (uint16_t i = 0; i < ehdr.e_phnum; ++i) {
        Elf32_Phdr phdr;
        file.seekg(ehdr.e_phoff + i * ehdr.e_phentsize);
        file.read(reinterpret_cast<char*>(&phdr), sizeof(phdr));

        if (phdr.p_type == PT_LOAD) {
            // Проверка на выход за границы выделенной памяти
            if (phdr.p_vaddr + phdr.p_memsz > cpu.mem.size()) {
                std::cerr << "Error: Segment exceeds memory bounds (vaddr: 0x" << std::hex 
                          << phdr.p_vaddr << ", memsz: 0x" << phdr.p_memsz << ")\n";
                return false;
            }

            // Читаем инициализированные данные из файла
            file.seekg(phdr.p_offset);
            file.read(reinterpret_cast<char*>(&cpu.mem[phdr.p_vaddr]), phdr.p_filesz);

            // Заполняем BSS (неинициализированные данные) нулями
            if (phdr.p_memsz > phdr.p_filesz) {
                std::memset(&cpu.mem[phdr.p_vaddr + phdr.p_filesz], 0, 
                           phdr.p_memsz - phdr.p_filesz);
            }
        }
    }

        // ========================================================================
    // 3.5. Установка gp (x3) = __global_pointer$
    // Минимальный crt0 (_start) в тестовых ELF не выставляет gp, но код
    // скомпилирован с -mcmodel=medlow и обращается к мелким глобалам как
    // offset(gp). Без этого z_avl падает на `sw zero, -1244(gp)` при gp=0.
    // psABI: gp = __global_pointer$ (линкер уже сделал его = .sdata + 0x800).
    // ========================================================================
    uint32_t gp_val = 0;

    if (ehdr.e_shoff != 0 && ehdr.e_shnum > 0 &&
        ehdr.e_shentsize >= sizeof(Elf32_Shdr)) {

        std::vector<Elf32_Shdr> shdrs(ehdr.e_shnum);
        file.seekg(ehdr.e_shoff);
        file.read(reinterpret_cast<char*>(shdrs.data()),
                  (std::streamsize)ehdr.e_shnum * sizeof(Elf32_Shdr));

        // Строковая таблица имён секций (нужна для fallback по .sdata)
        std::vector<char> shstrtab;
        if (ehdr.e_shstrndx < ehdr.e_shnum) {
            const Elf32_Shdr& ss = shdrs[ehdr.e_shstrndx];
            shstrtab.resize(ss.sh_size);
            file.seekg(ss.sh_offset);
            file.read(shstrtab.data(), (std::streamsize)ss.sh_size);
        }

        // Ищем __global_pointer$ в .symtab / .dynsym
        for (const Elf32_Shdr& sh : shdrs) {
            if (sh.sh_type != SHT_SYMTAB && sh.sh_type != SHT_DYNSYM) continue;
            if (sh.sh_entsize == 0 || sh.sh_link == 0 ||
                sh.sh_link >= ehdr.e_shnum) continue;

            const Elf32_Shdr& strsh = shdrs[sh.sh_link];
            std::vector<char> strtab(strsh.sh_size);
            file.seekg(strsh.sh_offset);
            file.read(strtab.data(), (std::streamsize)strsh.sh_size);

            size_t nsyms = sh.sh_size / sizeof(Elf32_Sym);
            std::vector<Elf32_Sym> syms(nsyms);
            file.seekg(sh.sh_offset);
            file.read(reinterpret_cast<char*>(syms.data()),
                      (std::streamsize)(nsyms * sizeof(Elf32_Sym)));

            for (const Elf32_Sym& sym : syms) {
                if (sym.st_name == 0) continue;
                if (sym.st_shndx == SHN_UNDEF) continue;
                if (sym.st_name >= strtab.size()) continue;
                if (std::strcmp(strtab.data() + sym.st_name,
                                "__global_pointer$") == 0) {
                    gp_val = sym.st_value;
                    break;
                }
            }
            if (gp_val != 0) break;
        }

        // Fallback для stripped-ELF: __global_pointer$ ≈ .sdata + 0x800
        if (gp_val == 0 && !shstrtab.empty()) {
            for (const Elf32_Shdr& sh : shdrs) {
                if (sh.sh_name >= shstrtab.size()) continue;
                const char* nm = shstrtab.data() + sh.sh_name;
                if (std::strcmp(nm, ".sdata") == 0 ||
                    std::strcmp(nm, ".sbss")  == 0) {
                    gp_val = sh.sh_addr + 0x800;
                    break;
                }
            }
        }
    }

    if (gp_val != 0) {
        cpu.regs[3] = gp_val;
        // std::cout << "gp (x3): 0x" << std::hex << gp_val << std::dec
        //           << " (__global_pointer$)\n";
    } else {
        // std::cerr << "[WARN] __global_pointer$ not found; gp (x3) left = 0\n";
    }
    // ========================================================================

    // 4. Инициализация стека и аргументов (RISC-V ABI)
    // Начинаем с самого верха памяти и движемся вниз
    uint32_t stack_top = cpu.mem.size();
    
    // Выравниваем стек по 16 байт (требование RISC-V ABI)
    uint32_t sp = stack_top & ~0xF; 

    // Резервируем место в верхней части памяти для строк аргументов (например, 4 КБ)
    uint32_t string_area = sp - 4096;
    uint32_t current_str_ptr = string_area;

    // Вектор для хранения указателей на строки аргументов
    std::vector<uint32_t> argv_ptrs;
    
    // Копируем строки аргументов в память и сохраняем их адреса
    for (int i = 0; i < argc; ++i) {
        size_t len = std::strlen(argv[i]) + 1; // +1 для нуль-терминатора
        current_str_ptr -= len;
        std::memcpy(&cpu.mem[current_str_ptr], argv[i], len);
        argv_ptrs.push_back(current_str_ptr);
    }
    
    // Добавляем NULL-указатель в конец массива argv (требование C/C++)
    argv_ptrs.push_back(0);
 
    // Теперь формируем сам фрейм стека (снизу вверх по адресам, но мы движемся sp вниз)
    // Сначала выравниваем sp перед записью указателей
    sp = (current_str_ptr) & ~0xF;
 
    // a) Push NULL для envp (мы не поддерживаем переменные окружения, просто NULL)
    sp -= 4;
    *reinterpret_cast<uint32_t*>(&cpu.mem[sp]) = 0;

    // b) Push указатели argv в обратном порядке, чтобы argv[0] оказался по меньшему адресу
    for (int i = argc; i >= 0; --i) {
        sp -= 4;
        *reinterpret_cast<uint32_t*>(&cpu.mem[sp]) = argv_ptrs[i];
    }

    // c) Push argc
    sp -= 4;
    *reinterpret_cast<uint32_t*>(&cpu.mem[sp]) = argc;

    // 5. Финальная настройка регистров
    cpu.regs[2] = sp;          // x2 (sp) = указатель на стек
    cpu.regs[10] = argc;       // x10 (a0) = argc
    cpu.regs[11] = sp + 4;     // x11 (a1) = указатель на массив argv (сразу после argc)
    
    // x0 уже равен 0 благодаря std::fill выше, но для явности:
    cpu.regs[0] = 0;

    // 6. Устанавливаем Program Counter
    cpu.pc = ehdr.e_entry;

    return true;
}