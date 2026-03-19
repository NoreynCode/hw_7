#pragma once

#include "observer.h"

class ConsoleObserver : public IBlockObserver {
public:
    void on_block_complete(const CommandBlock& commands, TimeStamp timestamp) override;
};