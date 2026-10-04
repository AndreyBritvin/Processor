#include <stdio.h>
#include <string.h>
#include "elf_loader.h"
#include "my_stack.h"
#include "my_processor.h"
#include <iostream>

int main(const int argc, const char **argv)
{
    // proc_val_t proga_arr[20] = {PUSH, 30, PUSH, 70, DUMP, ADD, OUT, HLT};
    // proc_code_t proga = {};
 
    // if (argc == 1)
    // {
    //     printf("You should use filename after programm call: %s exapmple_asm.txt", argv[0]);
    // }

    // if (read_code(argv[1], &proga) == OK)
    // {
    //     run_code(proga);
    // }
    // else
    // {
    //     printf("\nSomething got wrong in reading code... Errno = %s\n", strerror(errno));
    // }

    std::cout << "Begining my RISC-V interpretator" << std::endl;

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <program.elf> [args...]\n";
        return 1;
    }

    CPU cpu;
    const char* elf_path = argv[1];
    
    // Передаем аргументы, начиная с argv[1], так как argv[0] - это имя нашего интерпретатора.
    // Но для гостевой программы её argv[0] должен быть именем ELF-файла.
    // Поэтому мы сдвигаем массив: новый argc = argc - 1, новый argv = argv + 1
    int guest_argc = argc - 1;
    const char** guest_argv = argv + 1;

    // Заменяем guest_argv[0] на имя ELF-файла для корректной работы гостевой программы
    guest_argv[0] = const_cast<char*>(elf_path);

    std::cout << "Loading ELF: " << elf_path << "...\n";
    
    if (!load_elf(cpu, elf_path, guest_argc, (char**) guest_argv)) {
        std::cerr << "Failed to load ELF file.\n";
        return 1;
    }

    std::cout << "ELF loaded successfully. Entry point: 0x" << std::hex << cpu.pc << std::dec << "\n";
    std::cout << "Starting execution...\n";

    // Здесь будет вызов вашего цикла интерпретации:
    // cpu.run();

    std::cout << "Execution finished. Exit code: " << cpu.exit_code << "\n";
    return cpu.exit_code;
}
