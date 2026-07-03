cmake_minimum_required(VERSION 3.5)

project(test_book_card LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Test)

qt_add_executable(test_book_card
    tst_testbookcard.cpp
)

target_include_directories(test_book_card PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../book_card
)

target_sources(test_book_card PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../book_card/book.h
)

target_link_libraries(test_book_card PRIVATE
    Qt6::Test
)