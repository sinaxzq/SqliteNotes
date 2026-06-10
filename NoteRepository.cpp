#include "NoteRepository.h"

#include "Database.h"

#include "sqlite3.h"

NoteRepository::NoteRepository(Database& database)
    : database(database)
{
}

bool NoteRepository::add(const std::string& text)
{
    if (!database.isOpen())
    {
        return false;
    }

    const char* sql = "INSERT INTO notes(text) VALUES (?);";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database.handle() , sql , -1 , &statement , nullptr);

    if (prepareResult != SQLITE_OK)
    {
        return false;
    }

    const int bindResult = sqlite3_bind_text(statement , 1 , text.c_str() , -1 , SQLITE_TRANSIENT);

    if (bindResult != SQLITE_OK)
    {
        sqlite3_finalize(statement);
        return false;
    }

    const int stepResult = sqlite3_step(statement);

    sqlite3_finalize(statement);

    return stepResult == SQLITE_DONE;
}

std::vector<Note> NoteRepository::list() const
{
    std::vector<Note> notes;

    if (!database.isOpen())
    {
        return notes;
    }

    const char* sql = "SELECT id, text FROM notes ORDER BY id;";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database.handle() , sql , -1 , &statement , nullptr);

    if (prepareResult != SQLITE_OK)
    {
        return notes;
    }

    while (sqlite3_step(statement) == SQLITE_ROW)
    {
        Note note;
        note.id = sqlite3_column_int(statement , 0);

        const unsigned char* text = sqlite3_column_text(statement , 1);

        if (text != nullptr)
        {
            note.text = reinterpret_cast<const char*>(text);
        }

        notes.push_back(note);
    }

    sqlite3_finalize(statement);

    return notes;
}

bool NoteRepository::update(int id , const std::string& text)
{
    if (!database.isOpen())
    {
        return false;
    }

    const char* sql = "UPDATE notes SET text = ? WHERE id = ?;";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database.handle() , sql , -1 , &statement , nullptr);

    if (prepareResult != SQLITE_OK)
    {
        return false;
    }

    const int bindTextResult = sqlite3_bind_text(statement , 1 , text.c_str() , -1 , SQLITE_TRANSIENT);

    if (bindTextResult != SQLITE_OK)
    {
        return false;
    }

    const int bindIdResult = sqlite3_bind_int(statement , 2 , id);

    if (bindIdResult != SQLITE_OK)
    {
        return false;
    }

    const int stepResult = sqlite3_step(statement);

    if (stepResult != SQLITE_DONE)
    {
        sqlite3_finalize(statement);
        return false;
    }

    const int changedRows = sqlite3_changes(database.handle());

    sqlite3_finalize(statement);

    return changedRows > 0;
}

bool NoteRepository::remove(int id)
{
    
    if (!database.isOpen())
    {
        return false;
    }

    const char* sql = "DELETE FROM notes WHERE id = ?;";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database.handle() , sql , -1 , &statement , nullptr);

    if (prepareResult != SQLITE_OK)
    {
        return false;
    }

    const int bindResult = sqlite3_bind_int(statement , 1 , id);

    if (bindResult != SQLITE_OK)
    {
        sqlite3_finalize(statement);
        return false;
    }

    const int stepResult = sqlite3_step(statement);

    if (stepResult != SQLITE_DONE)
    {
        sqlite3_finalize(statement);
        return false;
    }

    const int changedRows = sqlite3_changes(database.handle());

    sqlite3_finalize(statement);

    return changedRows > 0;
}

bool NoteRepository::initializeSchema()
{
    return database.execute(
            "CREATE TABLE IF NOT EXISTS notes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "text TEXT NOT NULL"
            ");");
}