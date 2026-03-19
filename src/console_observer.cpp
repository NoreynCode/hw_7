#include "console_observer.h"
#include <iostream>

void ConsoleObserver::on_block_complete(const CommandBlock& commands, TimeStamp /*timestamp*/) {
    if (commands.empty()) return;

    std::cout << "bulk: ";
    for (size_t i = 0; i < commands.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << commands[i];
    }
    std::cout << std::endl;
}