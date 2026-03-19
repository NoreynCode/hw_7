#pragma once

#include "observer.h"
#include <string>

class FileObserver : public IBlockObserver {
public:
    void on_block_complete(const CommandBlock& commands, TimeStamp timestamp) override;

private:
    static std::string generate_filename(TimeStamp timestamp);
};