#pragma once

#include "block.h"

class BlockBuilder {
public:
    virtual ~BlockBuilder() = default;
    virtual void add_command(const std::string& cmd) = 0;
    virtual bool is_block_ready() const = 0;
    virtual CommandBlock extract_block() = 0;
    virtual void reset() = 0;
    virtual TimeStamp get_start_time() const = 0;
    virtual bool is_empty() const = 0;
};