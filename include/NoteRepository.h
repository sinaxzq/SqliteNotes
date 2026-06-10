#pragma once

#include <string>
#include <vector>

class Database;

struct Note
{
    int id{};
    std::string text;
};

class NoteRepository
{
public:
    explicit NoteRepository(Database& database);

    bool add(const std::string& text);
    std::vector<Note> list() const;
    bool update(int id , const std::string& text);
    bool remove(int id);

    bool initializeSchema();
private:
    Database& database;
};