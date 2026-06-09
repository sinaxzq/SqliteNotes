#include "sqlite3.h"
#include <Database.h>
#include <iostream>

namespace
{
    void printUsage()
    {
        std::cout << "Usage:\n";
        std::cout << "  SqliteNotesApp init\n";
        std::cout << "  SqliteNotesApp add <text>\n";
        std::cout << "  SqliteNotesApp list\n";
        std::cout << "  SqliteNotesApp delete <id>\n";
        std::cout << "  SqliteNotesApp update <id> <text>\n";
    }

    bool ensureSchema(Database& database)
    {
        return database.execute(
            "CREATE TABLE IF NOT EXISTS notes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "text TEXT NOT NULL"
        ");");
    }

    void printNotes(const std::vector<Note>& notes)
    {
        for (const Note& note : notes)
        {
            std::cout << note.id << " | " << note.text << "\n";
        }
    }
}

int main(int argc , char* argv[])
{
    if (argc < 2)
    {
        printUsage();
        return 1;
    }

    const std::string command = argv[1];

    Database database("notes.db");

    if (!database.isOpen())
    {
        std::cout << "Could not open database\n";
        return 1;
    }

    if (!ensureSchema(database))
    {
        std::cout << "Could not initialize database schema\n";
        return 1;
    }

    if (command == "init")
    {
        std::cout << "Database initialized\n";
        return 0;
    }

    if (command == "add")
    {
        if (argc < 3)
        {
            std::cout << "Missing note text\n";
            return 1;
        }

        const std::string text = argv[2];

        if (!database.addNote(text))
        {
            std::cout << "Could not add note\n";
            return 1;
        }

        std::cout << "Note added\n";
        return 0;
    }

    if (command == "list")
    {
        const std::vector<Note> notes = database.listNotes();
        printNotes(notes);
        return 0;
    }

    if (command == "delete")
    {
        if (argc < 3)
        {
            std::cout << "Missing note id\n";
            return 1;
        }

        int id = 0;

        try
        {
            id = std::stoi(argv[2]);
        }
        catch (...)
        {
            std::cout << "Invalid note id\n";
            return 1;
        }

        if (!database.deleteNote(id))
        {
            std::cout << "Could not delete note\n";
            return 1;
        }

        std::cout << "Note deleted\n";
        return 0;
    }

    if (command == "update")
    {
        if (argc < 4)
        {
            std::cout << "Usage: SqliteNotesApp update <id> <text>\n";
            return 1;
        }

        int id{};
        
        try
        {
             id = std::stoi(argv[2]);
        }
        catch (...)
        {
            std::cout << "Invalid note id\n";
            return 1;
        }

        const std::string text = argv[3];

        if (!database.updateNote(id , text))
        {
            std::cout << "Could not update note\n";
            return 1;
        }
        
        std::cout << "Note updated\n";
        return 0;
    }

    std::cout << "Unknown command\n";
    printUsage();
	return 1;
}