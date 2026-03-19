#define BOOST_TEST_MODULE bulk_test_module
#include <boost/test/unit_test.hpp>
#include <boost/test/tools/output_test_stream.hpp>
#include <sstream>
#include <fstream>
#include <vector>
#include <ctime>

#include "command_processor.h"
#include "console_observer.h"
#include "file_observer.h"

namespace utf = boost::unit_test;

// Захват вывода
struct OutputCapture {
    boost::test_tools::output_test_stream output;
    std::streambuf* old_cout;
    std::streambuf* old_cerr;

    OutputCapture() {
        old_cout = std::cout.rdbuf(output.rdbuf());
        old_cerr = std::cerr.rdbuf(output.rdbuf());
    }

    ~OutputCapture() {
        std::cout.rdbuf(old_cout);
        std::cerr.rdbuf(old_cerr);
    }

    std::string str() { return output.str(); }
};

// Подсчет блоков
class TestObserver : public IBlockObserver {
public:
    std::vector<size_t> block_sizes;
    std::vector<TimeStamp> timestamps;

    void on_block_complete(const CommandBlock& commands, TimeStamp timestamp) override {
        block_sizes.push_back(commands.size());
        timestamps.push_back(timestamp);
    }

    size_t blocks_count() const { return block_sizes.size(); }
    size_t last_block_size() const { return block_sizes.empty() ? 0 : block_sizes.back(); }
};

// Статические блоки
BOOST_AUTO_TEST_SUITE(static_blocks)

BOOST_AUTO_TEST_CASE(basic_static_block) {
    CommandProcessor processor(3);
    auto observer = std::make_unique<TestObserver>();
    auto* obs = observer.get();
    processor.add_observer(std::move(observer));

    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.process_line("cmd3");

    BOOST_CHECK_EQUAL(obs->blocks_count(), 1);
    BOOST_CHECK_EQUAL(obs->last_block_size(), 3);
}

BOOST_AUTO_TEST_CASE(static_block_flush_on_eof) {
    CommandProcessor processor(3);
    auto observer = std::make_unique<TestObserver>();
    auto* obs = observer.get();
    processor.add_observer(std::move(observer));

    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.flush_on_eof();

    BOOST_CHECK_EQUAL(obs->blocks_count(), 1);
    BOOST_CHECK_EQUAL(obs->last_block_size(), 2);
}

BOOST_AUTO_TEST_SUITE_END()

// Динамические блоки
BOOST_AUTO_TEST_SUITE(dynamic_blocks)

BOOST_AUTO_TEST_CASE(basic_dynamic_block) {
    CommandProcessor processor(3);
    auto observer = std::make_unique<TestObserver>();
    auto* obs = observer.get();
    processor.add_observer(std::move(observer));

    processor.process_line("{");
    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.process_line("}");

    BOOST_CHECK_EQUAL(obs->blocks_count(), 1);
    BOOST_CHECK_EQUAL(obs->last_block_size(), 2);
}

BOOST_AUTO_TEST_CASE(nested_dynamic_blocks) {
    CommandProcessor processor(3);
    auto observer = std::make_unique<TestObserver>();
    auto* obs = observer.get();
    processor.add_observer(std::move(observer));

    processor.process_line("{");
    processor.process_line("cmd1");
    processor.process_line("{");
    processor.process_line("cmd2");
    processor.process_line("cmd3");
    processor.process_line("}");
    processor.process_line("cmd4");
    processor.process_line("}");

    BOOST_CHECK_EQUAL(obs->blocks_count(), 1);
    BOOST_CHECK_EQUAL(obs->last_block_size(), 4);
}

BOOST_AUTO_TEST_CASE(unfinished_dynamic_block_on_eof) {
    CommandProcessor processor(3);
    auto observer = std::make_unique<TestObserver>();
    auto* obs = observer.get();
    processor.add_observer(std::move(observer));

    processor.process_line("{");
    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.flush_on_eof();

    BOOST_CHECK_EQUAL(obs->blocks_count(), 0);
}

BOOST_AUTO_TEST_CASE(unexpected_closing_brace) {
    OutputCapture cap;
    CommandProcessor processor(3);

    processor.process_line("}");

    BOOST_CHECK(!cap.str().empty());
    BOOST_CHECK(cap.str().find("Warning: unexpected '}'") != std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()

// Смешанное
BOOST_AUTO_TEST_SUITE(mixed_behavior)

BOOST_AUTO_TEST_CASE(static_interrupted_by_dynamic) {
    CommandProcessor processor(3);
    auto observer = std::make_unique<TestObserver>();
    auto* obs = observer.get();
    processor.add_observer(std::move(observer));

    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.process_line("{");

    BOOST_CHECK_EQUAL(obs->blocks_count(), 1);
    BOOST_CHECK_EQUAL(obs->last_block_size(), 2);

    processor.process_line("cmd3");
    processor.process_line("cmd4");
    processor.process_line("}");

    BOOST_CHECK_EQUAL(obs->blocks_count(), 2);
    BOOST_CHECK_EQUAL(obs->last_block_size(), 2);
}

BOOST_AUTO_TEST_SUITE_END()

// Наблюдатели
BOOST_AUTO_TEST_SUITE(observers)

BOOST_AUTO_TEST_CASE(console_observer_output) {
    OutputCapture cap;
    CommandProcessor processor(2);
    processor.add_observer(std::make_unique<ConsoleObserver>());

    processor.process_line("test1");
    processor.process_line("test2");

    std::string expected = "bulk: test1, test2\n";
    BOOST_CHECK_EQUAL(cap.str(), expected);
}

// Тестил на Win, поэтому тут макросы
BOOST_AUTO_TEST_CASE(file_observer_creates_file) {
    CommandProcessor processor(2);
    processor.add_observer(std::make_unique<FileObserver>());

    // Очистка старые файлов
    system("rm -f bulk*.log 2>/dev/null");
    // system("del bulk*.log 2>nul");  // Это тоже для win

    processor.process_line("cmd1");
    processor.process_line("cmd2");

    // Создан хотябы один .log
    bool file_found = false;
    std::string filename;

#ifdef _WIN32
    file_found = (system("dir bulk*.log >nul 2>nul") == 0);
#else
    file_found = (system("ls bulk*.log > /dev/null 2>&1") == 0);
#endif

    BOOST_CHECK(file_found);

    system("rm -f bulk*.log 2>/dev/null");
}

BOOST_AUTO_TEST_CASE(multiple_observers) {
    OutputCapture cap;
    CommandProcessor processor(2);
    processor.add_observer(std::make_unique<ConsoleObserver>());
    processor.add_observer(std::make_unique<FileObserver>());

    processor.process_line("multi1");
    processor.process_line("multi2");

    // Консольный вывод
    BOOST_CHECK_EQUAL(cap.str(), "bulk: multi1, multi2\n");

    // Файловый вывод
#ifdef _WIN32
    BOOST_CHECK(system("dir bulk*.log >nul 2>nul") == 0);
#else
    BOOST_CHECK(system("ls bulk*.log > /dev/null 2>&1") == 0);
#endif

    system("rm -f bulk*.log 2>/dev/null");
}

BOOST_AUTO_TEST_SUITE_END()

// Из задания
BOOST_AUTO_TEST_SUITE(task_examples)

BOOST_AUTO_TEST_CASE(example_from_1png) {
    OutputCapture cap;
    CommandProcessor processor(3);
    processor.add_observer(std::make_unique<ConsoleObserver>());

    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.process_line("cmd3"); // bulk: cmd1, cmd2, cmd3
    processor.process_line("cmd4");
    processor.process_line("cmd5");
    processor.flush_on_eof(); // bulk: cmd4, cmd5

    std::string expected =
        "bulk: cmd1, cmd2, cmd3\n"
        "bulk: cmd4, cmd5\n";

    BOOST_CHECK_EQUAL(cap.str(), expected);
}

BOOST_AUTO_TEST_CASE(example_from_2png) {
    OutputCapture cap;
    CommandProcessor processor(3);
    processor.add_observer(std::make_unique<ConsoleObserver>());

    processor.process_line("cmd1");
    processor.process_line("cmd2");
    processor.process_line("{"); // bulk: cmd1, cmd2
    processor.process_line("cmd3");
    processor.process_line("cmd4");
    processor.process_line("}"); // bulk: cmd3, cmd4
    processor.process_line("{");
    processor.process_line("cmd5");
    processor.process_line("cmd6");
    processor.process_line("{");  
    processor.process_line("cmd7");
    processor.process_line("cmd8");
    processor.process_line("}"); 
    processor.process_line("cmd9");
    processor.process_line("}"); // bulk: cmd5, cmd6, cmd7, cmd8, cmd9
    processor.process_line("{");  
    processor.process_line("cmd10");
    processor.process_line("cmd11");
    processor.flush_on_eof();

    std::string expected =
        "bulk: cmd1, cmd2\n"
        "bulk: cmd3, cmd4\n"
        "bulk: cmd5, cmd6, cmd7, cmd8, cmd9\n";

    BOOST_CHECK_EQUAL(cap.str(), expected);
}

BOOST_AUTO_TEST_SUITE_END()