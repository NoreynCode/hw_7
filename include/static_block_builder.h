#pragma once

#include "block_builder.h"

class StaticBlockBuilder : public BlockBuilder {
public:
    explicit StaticBlockBuilder(size_t block_size);

    void add_command(const std::string& cmd) override;
    bool is_block_ready() const override;
    CommandBlock extract_block() override;
    void reset() override;
    TimeStamp get_start_time() const override;
    bool is_empty() const override;

private:
    size_t m_block_size;
    CommandBlock m_current_block;
    TimeStamp m_start_time;
};