#pragma once

#include "observer.h"
#include "static_block_builder.h"
#include "dynamic_block_builder.h"
#include <memory>
#include <vector>

class CommandProcessor {
public:
    explicit CommandProcessor(int block_size);
    ~CommandProcessor() = default;

    void add_observer(std::unique_ptr<IBlockObserver> observer);
    void process_line(const std::string& line);
    void flush_on_eof();

    // Запрещаем копирование
    CommandProcessor(const CommandProcessor&) = delete;
    CommandProcessor& operator=(const CommandProcessor&) = delete;

private:
    void flush_static_block();
    void flush_dynamic_block();
    void notify_observers(const CommandBlock& block, TimeStamp timestamp);

    std::unique_ptr<StaticBlockBuilder> m_static_builder;
    std::unique_ptr<DynamicBlockBuilder> m_dynamic_builder;
    std::vector<std::unique_ptr<IBlockObserver>> m_observers;
};