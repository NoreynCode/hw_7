#include "command_processor.h"
#include "console_observer.h"
#include "file_observer.h"
#include <iostream>
#include <string>
#include <stdexcept>

int main(int argc, char* argv[]) {
    try {
        if (argc != 2) {
            std::cerr << "Usage: " << argv[0] << " <block_size>" << std::endl;
            return 1;
        }

        int blockSize = std::stoi(argv[1]);
        if (blockSize <= 0) {
            std::cerr << "Error: Block size must be positive" << std::endl;
            return 1;
        }

        CommandProcessor processor(blockSize);
        processor.add_observer(std::make_unique<ConsoleObserver>());
        processor.add_observer(std::make_unique<FileObserver>());

        std::string line;
        while (std::getline(std::cin, line)) {
            // Завершаем ввод
            if (line == "EOF") {
                break;
            }
            processor.process_line(line);
        }

        processor.flush_on_eof();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}