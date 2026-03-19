cmake_minimum_required(VERSION 3.12)

set(PATCH_VERSION "1" CACHE STRING "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(Parser VERSION ${PROJECT_VERSION})

option(WITH_BOOST_TEST "Whether to build Boost test" ON)

# Библиотека parser_lib
add_library(parser_lib INTERFACE)

target_include_directories(parser_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Основной исполняемый файл
add_executable(bulk src/main.cpp
                    src/comand_processor.cpp
                    src/static_block_builder.cpp
                    src/dinamic_block_builder.cpp
                    src/console_observer.cpp
                    src/file_observer.cpp)

set_target_properties(bulk PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

target_include_directories(bulk
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(bulk PRIVATE
    parser_lib
)

if(WITH_BOOST_TEST)
    find_package(Boost COMPONENTS unit_test_framework REQUIRED)
    
    add_executable(bulk_tests tests/tests.cpp
                              src/comand_processor.cpp
                              src/static_block_builder.cpp
                              src/dinamic_block_builder.cpp
                              src/console_observer.cpp
                              src/file_observer.cpp)
    
    set_target_properties(bulk_tests PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
    )
    
    target_include_directories(bulk_tests
        PRIVATE 
            ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    
    set_target_properties(bulk_tests PROPERTIES
        COMPILE_DEFINITIONS BOOST_TEST_DYN_LINK
    )
    
    target_link_libraries(bulk_tests
        ${Boost_LIBRARIES}
        parser_lib
    )
endif()

if (MSVC)
    target_compile_options(bulk PRIVATE /W4)
    if(WITH_BOOST_TEST)
        target_compile_options(bulk_tests PRIVATE /W4)
    endif()
else ()
    target_compile_options(bulk PRIVATE -Wall -Wextra -pedantic -Werror)
    if(WITH_BOOST_TEST)
        target_compile_options(bulk_tests PRIVATE -Wall -Wextra -pedantic -Werror)
    endif()
endif()

install(TARGETS bulk RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT example@example.com)
set(CPACK_PACKAGE_NAME "bulk")  # Имя пакета
set(CPACK_DEBIAN_PACKAGE_NAME "bulk")  # Имя deb-пакета
include(CPack)

if(WITH_BOOST_TEST)
    enable_testing()
    add_test(bulk_tests bulk_tests)
endif()