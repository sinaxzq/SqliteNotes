# SqliteNotes

A small C++ command-line notes application using SQLite for persistent storage.

## Features

* Initialize a local SQLite database
* Add notes
* List notes
* Update notes by id
* Delete notes by id
* Run SQLite CRUD tests using an in-memory database

## Tech stack

* C++17
* SQLite C API
* CMake
* CTest
* assert-based tests

## Architecture

The project separates low-level database ownership from note-specific operations.

* `Database` owns the `sqlite3*` handle and manages opening and closing the database connection.
* `Database::execute()` runs simple SQL commands that do not need bound parameters.
* `NoteRepository` contains note-specific operations such as add, list, update, delete, and schema initialization.
* `main.cpp` handles CLI argument parsing and user-facing commands.

## Commands

Initialize the database:

```powershell
.\build\Debug\SqliteNotesApp.exe init
```

Add a note:

```powershell
.\build\Debug\SqliteNotesApp.exe add "Buy milk"
```

List notes:

```powershell
.\build\Debug\SqliteNotesApp.exe list
```

Update a note:

```powershell
.\build\Debug\SqliteNotesApp.exe update 1 "Updated note text"
```

Delete a note:

```powershell
.\build\Debug\SqliteNotesApp.exe delete 1
```

## Build

Configure and build the project:

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

## Run tests

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

## Notes

The application creates a local `notes.db` file when run normally.

Tests use SQLite's `:memory:` database, so they do not create or depend on a persistent database file.
