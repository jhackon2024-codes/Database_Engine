cmake_minimum_required(VERSION 3.20)
project(DatabaseEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(dbengine
    src/storage.cpp
    src/btree.cpp
    src/transaction.cpp
    src/query.cpp
    src/engine.cpp
    src/c_api.cpp
)

target_include_directories(dbengine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_compile_features(dbengine PUBLIC cxx_std_23)

target_compile_options(dbengine PRIVATE
    $<$<CXX_COMPILER_ID:GNU>:-Wall;-Wextra;-Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

add_executable(db_shell src/main.cpp)
target_link_libraries(db_shell PRIVATE dbengine)

enable_testing()
add_test(NAME database-engine-shell COMMAND db_shell)
