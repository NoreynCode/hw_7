#include "dynamic_block_builder.h"
#include <ctime>

DynamicBlockBuilder::DynamicBlockBuilder()
    : m_nesting_level(0), m_start_time(0) {
}

void DynamicBlockBuilder::add_command(const std::string& cmd) {
    if (m_current_block.empty()) {
        m_start_time = std::time(nullptr);
    }
    m_current_block.push_back(cmd);
}

bool DynamicBlockBuilder::is_block_ready() const {
    return false;
}

CommandBlock DynamicBlockBuilder::extract_block() {
    CommandBlock result;
    result.swap(m_current_block);
    return result;
}

void DynamicBlockBuilder::reset() {
    m_current_block.clear();
    m_start_time = 0;
    m_nesting_level = 0;
}

TimeStamp DynamicBlockBuilder::get_start_time() const {
    return m_start_time;
}

bool DynamicBlockBuilder::is_empty() const {
    return m_current_block.empty();
}

void DynamicBlockBuilder::begin_block() {
    if (m_nesting_level == 0) {
        // Начало корневого блока
        m_start_time = std::time(nullptr);
    }
    ++m_nesting_level;
}

void DynamicBlockBuilder::end_block() {
    if (m_nesting_level > 0) {
        --m_nesting_level;
    }
}

bool DynamicBlockBuilder::is_in_block() const {
    return m_nesting_level > 0;
}