#include "file_observer.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::string FileObserver::generate_filename(TimeStamp timestamp) {
    std::ostringstream filename;
    filename << "bulk" << timestamp << ".log";
    return filename.str();
}

void FileObserver::on_block_complete(const CommandBlock& commands, TimeStamp timestamp) {
    if (commands.empty()) return;

    std::string filename = generate_filename(timestamp);
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Cannot create file " << filename << std::endl;
        return;
    }

    file << "bulk: ";
    for (size_t i = 0; i < commands.size(); ++i) {
        if (i > 0) file << ", ";
        file << commands[i];
    }
    file << std::endl;
}