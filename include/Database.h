#pragma once

#include "sqlite3.h"

#include <string>

class Database
{
public:
    explicit Database(const std::string& filename);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool execute(const std::string& sql);
    bool isOpen() const;
    bool addNote(const std::string& text);

private:
    sqlite3* database{};
    bool opened{};
};