## Детальная диаграмма классов
```mermaid
classDiagram
    namespace Core {
        class CommandProcessor {
            -unique_ptr&lt;StaticBlockBuilder&gt; m_static_builder
            -unique_ptr&lt;DynamicBlockBuilder&gt; m_dynamic_builder
            -vector&lt;unique_ptr&lt;IBlockObserver&gt;&gt; m_observers
            +process_line(line)
            +flush_on_eof()
            +add_observer(observer)
        }
        
        class BlockBuilder {
            &lt;&lt;abstract&gt;&gt;
            +add_command(cmd)*
            +is_block_ready()* bool
            +extract_block()* CommandBlock
            +reset()*
            +get_start_time()* TimeStamp
            +is_empty()* bool
        }
        
        class StaticBlockBuilder {
            -size_t m_block_size
            -CommandBlock m_current_block
            -TimeStamp m_start_time
            +add_command(cmd)
            +is_block_ready() bool
            +extract_block() CommandBlock
            +reset()
            +get_start_time() TimeStamp
            +is_empty() bool
        }
        
        class DynamicBlockBuilder {
            -size_t m_nesting_level
            -CommandBlock m_current_block
            -TimeStamp m_start_time
            +add_command(cmd)
            +is_block_ready() bool
            +extract_block() CommandBlock
            +reset()
            +get_start_time() TimeStamp
            +is_empty() bool
            +begin_block()
            +end_block()
            +is_in_block() bool
            +get_nesting_level() size_t
        }
    }
    
    namespace Observers {
        class IBlockObserver {
            &lt;&lt;interface&gt;&gt;
            +on_block_complete(commands, timestamp)*
        }
        
        class ConsoleObserver {
            +on_block_complete(commands, timestamp)
        }
        
        class FileObserver {
            +on_block_complete(commands, timestamp)
            -generate_filename(timestamp)$ string
        }
    }
    
    namespace Types {
        class CommandBlock {
            +vector&lt;string&gt; commands
        }
        
        class TimeStamp {
            +time_t value
        }
    }
    
    CommandProcessor --> StaticBlockBuilder : создает и владеет
    CommandProcessor --> DynamicBlockBuilder : создает и владеет
    CommandProcessor --> IBlockObserver : хранит коллекцию
    
    StaticBlockBuilder --|> BlockBuilder
    DynamicBlockBuilder --|> BlockBuilder
    
    ConsoleObserver ..|> IBlockObserver
    FileObserver ..|> IBlockObserver
    
    BlockBuilder ..> CommandBlock : возвращает
    BlockBuilder ..> TimeStamp : возвращает
    
    IBlockObserver --> CommandBlock : параметр
    IBlockObserver --> TimeStamp : параметр
    
    CommandBlock --* StaticBlockBuilder : содержит
    CommandBlock --* DynamicBlockBuilder : содержит
```

## Взаимодействие компонентов
```mermaid
flowchart TB
    subgraph Input [Ввод данных]
        main["main.cpp<br>чтение stdin"]
        cmd_line["Командная строка<br>bulk &lt;block_size&gt;"]
    end

    subgraph Processor [Обработчик команд]
        CommandProcessor["CommandProcessor"]
        
        subgraph Processor_State [Состояние]
            static_builder["m_static_builder"]
            dynamic_builder["m_dynamic_builder"]
            observers["m_observers"]
        end
    end

    subgraph Builders [Построители блоков]
        direction TB
        BlockBuilder["BlockBuilder (interface)"]
        
        subgraph Static [Статический режим]
            StaticBuilder["StaticBlockBuilder"]
            static_block["Текущий статический блок"]
            static_rules["Правила:<br>• Блок из N команд<br>• Время первой команды<br>• Автовывод при заполнении"]
        end

        subgraph Dynamic [Динамический режим]
            DynamicBuilder["DynamicBlockBuilder"]
            dynamic_block["Текущий динамический блок"]
            nesting["Уровень вложенности"]
            dynamic_rules["Правила:<br>• Управляется { и }<br>• Вложенность учитывается<br>• Вывод при закрытии"]
        end
    end

    subgraph Observers [Наблюдатели]
        IObserver["IBlockObserver (interface)"]
        
        subgraph Console [Консольный вывод]
            ConsoleObserver["ConsoleObserver"]
            console_out["std::cout<br>bulk: cmd1, cmd2, ..."]
        end

        subgraph File [Файловый вывод]
            FileObserver["FileObserver"]
            file_gen["generate_filename()<br>bulk1517223860.log"]
            file_out["Файлы *.log"]
        end
    end

    subgraph Events [События-триггеры]
        event_static["Статический блок заполнен"]
        event_dynamic["Конец динамического блока"]
        event_interrupt["Начало динамического блока"]
        event_eof["Конец ввода (EOF)"]
    end

    subgraph Data [Данные]
        CommandBlock["CommandBlock<br>vector&lt;string&gt;"]
        TimeStamp["TimeStamp<br>time_t"]
        commands["Команды<br>cmd1, cmd2, ..."]
    end

    %% Связи между компонентами
    main -->|чтение строк| CommandProcessor
    cmd_line -->|параметр N| CommandProcessor
    CommandProcessor -->|анализ строки| Builders
    
    CommandProcessor ===>|владеет| static_builder
    CommandProcessor ===>|владеет| dynamic_builder
    CommandProcessor ===>|владеет| observers
    
    static_builder -->|реализует| BlockBuilder
    dynamic_builder -->|реализует| BlockBuilder
    
    StaticBuilder -->|заполняет| static_block
    DynamicBuilder -->|заполняет| dynamic_block
    DynamicBuilder -->|управляет| nesting
    
    CommandProcessor -->|уведомляет| Observers
    observers -->|хранит указатели| IObserver
    
    IObserver <-->|реализуют| ConsoleObserver
    IObserver <-->|реализуют| FileObserver
    
    ConsoleObserver -->|вывод в| console_out
    FileObserver -->|генерирует имя| file_gen
    FileObserver -->|запись в| file_out
    
    %% События
    StaticBuilder -->|вызывает| event_static
    DynamicBuilder -->|вызывает| event_dynamic
    CommandProcessor -->|обрабатывает| event_interrupt
    CommandProcessor -->|обрабатывает| event_eof
    
    event_static -->|вызов| CommandProcessor
    event_dynamic -->|вызов| CommandProcessor
    event_interrupt -->|флаш статического| CommandProcessor
    event_eof -->|флаш или игнор| CommandProcessor
    
    %% Поток данных
    commands -->|наполняют| static_block
    commands -->|наполняют| dynamic_block
    
    CommandProcessor -->|извлекает| CommandBlock
    CommandProcessor -->|передает| TimeStamp
    CommandBlock -->|передается| Observers
    TimeStamp -->|передается| Observers

    %% Стили
    classDef input fill:#e1f5fe,stroke:#01579b
    classDef processor fill:#fff3e0,stroke:#e65100
    classDef builder fill:#e8f5e8,stroke:#1b5e20
    classDef observer fill:#f3e5f5,stroke:#4a148c
    classDef data fill:#ffebee,stroke:#b71c1c
    classDef event fill:#fff9c4,stroke:#f57f17
    classDef interface fill:#ffebee,stroke:#b71c1c,stroke-dasharray: 5 5
    
    class main,cmd_line input
    class CommandProcessor,Processor_State processor
    class BlockBuilder,StaticBuilder,DynamicBuilder,static_block,dynamic_block,nesting,static_rules,dynamic_rules builder
    class IObserver,ConsoleObserver,FileObserver,console_out,file_gen,file_out observer
    class CommandBlock,TimeStamp,commands data
    class event_static,event_dynamic,event_interrupt,event_eof event
    class BlockBuilder,IObserver interface
```