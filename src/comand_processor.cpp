#include "command_processor.h"
#include <iostream>

CommandProcessor::CommandProcessor(int block_size)
    : m_static_builder(std::make_unique<StaticBlockBuilder>(block_size))
    , m_dynamic_builder(std::make_unique<DynamicBlockBuilder>()) {
}

void CommandProcessor::add_observer(std::unique_ptr<IBlockObserver> observer) {
    m_observers.push_back(std::move(observer));
}

void CommandProcessor::process_line(const std::string& line) {
    // Игнор пустых строк и "EOF"
    if (line.empty() || line == "EOF") return;

    if (line == "{") {
        if (!m_dynamic_builder->is_in_block()) {
            // Новый динамический блок, текущий завершаем
            flush_static_block();
        }
        m_dynamic_builder->begin_block();
    }
    else if (line == "}") {
        if (m_dynamic_builder->is_in_block()) {
            m_dynamic_builder->end_block();
            if (!m_dynamic_builder->is_in_block()) {
                // Завершение корневого динамического
                flush_dynamic_block();
            }
        }
        else {
            // Не знаю на сколько надо логирование, но по идее было-бы хорошо
            std::cerr << "Warning: unexpected '}'" << std::endl;
        }
    }
    else {
        if (m_dynamic_builder->is_in_block()) {
            m_dynamic_builder->add_command(line);
        }
        else {
            m_static_builder->add_command(line);
            if (m_static_builder->is_block_ready()) {
                flush_static_block();
            }
        }
    }
}

void CommandProcessor::flush_static_block() {
    if (!m_static_builder->is_empty()) {
        auto block = m_static_builder->extract_block();
        notify_observers(block, m_static_builder->get_start_time());
        m_static_builder->reset();
    }
}

void CommandProcessor::flush_dynamic_block() {
    if (!m_dynamic_builder->is_empty()) {
        auto block = m_dynamic_builder->extract_block();
        notify_observers(block, m_dynamic_builder->get_start_time());
        m_dynamic_builder->reset();
    }
}

void CommandProcessor::flush_on_eof() {
    if (!m_dynamic_builder->is_in_block()) {
        flush_static_block();
    }
    else {
        // Игнор незавершённого динамического блока
        m_dynamic_builder->reset();
    }
}

void CommandProcessor::notify_observers(const CommandBlock& block, TimeStamp timestamp) {
    for (const auto& observer : m_observers) {
        observer->on_block_complete(block, timestamp);
    }
}