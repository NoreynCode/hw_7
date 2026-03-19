#pragma once

#include "block_builder.h"

class DynamicBlockBuilder : public BlockBuilder {
public:
    DynamicBlockBuilder();

    void add_command(const std::string& cmd) override;
    bool is_block_ready() const override;
    CommandBlock extract_block() override;
    void reset() override;
    TimeStamp get_start_time() const override;
    bool is_empty() const override;

    void begin_block();
    void end_block();
    bool is_in_block() const;
    size_t get_nesting_level() const { return m_nesting_level; }

private:
    size_t m_nesting_level;
    CommandBlock m_current_block;
    TimeStamp m_start_time;
};