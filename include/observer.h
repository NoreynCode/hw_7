#pragma once

#include "block.h"

class IBlockObserver {
public:
    virtual ~IBlockObserver() = default;
    virtual void on_block_complete(const CommandBlock& commands, TimeStamp timestamp) = 0;
};