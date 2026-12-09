#ifndef ELF_LOADER_H__
#define ELF_LOADER_H__
#include <cstdint>
#include <string>
#include <vector>
#include "my_processor.h"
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

struct Elf32_Shdr {
    uint32_t sh_name;
    uint32_t sh_type;
    uint32_t sh_flags;
    uint32_t sh_addr;
    uint32_t sh_offset;
    uint32_t sh_size;
    uint32_t sh_link;
    uint32_t sh_info;
    uint32_t sh_addralign;
    uint32_t sh_entsize;
};

struct Elf32_Sym {
    uint32_t st_name;
    uint32_t st_value;
    uint32_t st_size;
    uint8_t  st_info;
    uint8_t  st_other;
    uint16_t st_shndx;
};

constexpr uint32_t SHT_SYMTAB = 2;
constexpr uint32_t SHT_DYNSYM = 11;
constexpr uint16_t SHN_UNDEF  = 0;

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