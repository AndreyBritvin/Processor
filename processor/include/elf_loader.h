#ifndef ELF_LOADER_H__
#define ELF_LOADER_H__
#include <cstdint>
#include <string>
#include <vector>

// Явное определение структур ELF32, чтобы избежать проблем с выравниванием на хост-системе
struct Elf32_Ehdr {
    uint8_t  e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint32_t e_entry;      // Точка входа (начальный PC)
    uint32_t e_phoff;      // Смещение таблицы Program Headers
    uint32_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;  // Размер одной записи Program Header
    uint16_t e_phnum;      // Количество записей Program Header
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
};

struct Elf32_Phdr {
    uint32_t p_type;       // Тип сегмента (1 = PT_LOAD)
    uint32_t p_offset;     // Смещение в файле
    uint32_t p_vaddr;      // Виртуальный адрес в памяти
    uint32_t p_paddr;
    uint32_t p_filesz;     // Размер данных в файле
    uint32_t p_memsz;      // Размер в памяти (включая BSS)
    uint32_t p_flags;
    uint32_t p_align;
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

/**
 * @brief Загружает ELF-файл в память CPU и инициализирует состояние.
 * @param cpu Ссылка на структуру процессора
 * @param filepath Путь к ELF-файлу
 * @param argc Количество аргументов командной строки
 * @param argv Массив аргументов командной строки
 * @return true при успешной загрузке, false при ошибке
 */
bool load_elf(CPU& cpu, const std::string& filepath, int argc, char* argv[]);


#endif