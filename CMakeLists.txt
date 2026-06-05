cmake_minimum_required(VERSION 3.16)

project(SqliteNotes LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(sqlite3
    external/sqlite/sqlite3.c
)

target_include_directories(sqlite3
    PUBLIC
        external/sqlite
)

add_library(SqliteNotesCore
    Database.cpp
)

target_include_directories(SqliteNotesCore
    PUBLIC
        include
)

target_link_libraries(SqliteNotesCore
    PUBLIC
        sqlite3
)

add_executable(SqliteNotesApp
    main.cpp
)

target_link_libraries(SqliteNotesApp
    PRIVATE
        SqliteNotesCore
)