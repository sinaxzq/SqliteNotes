#pragma once

#include "sqlite3.h"
#include <vector>
#include <string>

struct Note
{
    int id;
    std::string text;  
};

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
    
    std::vector<Note> listNotes() const;
    bool deleteNote(int id);
    bool updateNote(int id , const std::string& text);
private:
    sqlite3* database{};
    bool opened{};
};

