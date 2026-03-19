#include "static_block_builder.h"
#include <ctime>

StaticBlockBuilder::StaticBlockBuilder(size_t block_size)
    : m_block_size(block_size), m_start_time(std::time(nullptr)) {
}

void StaticBlockBuilder::add_command(const std::string& cmd) {
    if (m_current_block.empty()) {
        m_start_time = std::time(nullptr);
    }
    m_current_block.push_back(cmd);
}

bool StaticBlockBuilder::is_block_ready() const {
    return m_current_block.size() >= m_block_size;
}

CommandBlock StaticBlockBuilder::extract_block() {
    CommandBlock result;
    result.swap(m_current_block);
    return result;
}

void StaticBlockBuilder::reset() {
    m_current_block.clear();
    m_start_time = std::time(nullptr);
}

TimeStamp StaticBlockBuilder::get_start_time() const {
    return m_start_time;
}

bool StaticBlockBuilder::is_empty() const {
    return m_current_block.empty();
}