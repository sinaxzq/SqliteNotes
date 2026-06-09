#include "Database.h"
#include <string>
#include "sqlite3.h"

Database::Database(const std::string& filename)
{
    opened = sqlite3_open(filename.c_str() , &database) == SQLITE_OK;
}

Database::~Database()
{
    if (database != nullptr)
    {
        sqlite3_close(database);
    }
}

bool Database::execute(const std::string& sql)
{
    if (!opened)
    {
        return false;
    }

    char* errorMessage = nullptr;

    const int result = sqlite3_exec(database , sql.c_str() , nullptr , nullptr , &errorMessage);

    if (result != SQLITE_OK)
    {
        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

bool Database::isOpen() const
{
    return opened;
}

bool Database::addNote(const std::string& text)
{
    if (!opened)
    {
        return false;
    }

    const char* sql = "INSERT INTO notes(text) VALUES (?);";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database , sql , -1 , &statement , nullptr);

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

std::vector<Note> Database::listNotes() const
{
    std::vector<Note> notes;

    if (!opened)
    {
        return notes;
    }

    const char* sql = "SELECT id, text FROM notes ORDER BY id;";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database , sql , -1 , &statement , nullptr);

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

bool Database::deleteNote(int id)
{
    if (!opened)
    {
        return false;
    }
    
    const char* sql = "DELETE FROM notes WHERE id = ?;";
    
    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database , sql , -1 , &statement , nullptr);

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

    const int changedRows = sqlite3_changes(database);

    sqlite3_finalize(statement);

    return changedRows > 0;
}

bool Database::updateNote(int id , const std::string& text)
{
    if (!opened)
    {
        return false;
    }
    
    const char* sql = "UPDATE notes SET text = ? WHERE id = ?;";

    sqlite3_stmt* statement = nullptr;

    const int prepareResult = sqlite3_prepare_v2(database , sql , -1 , &statement , nullptr);
    
    if (prepareResult!=SQLITE_OK)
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

    const int changedRows = sqlite3_changes(database);

    sqlite3_finalize(statement);

    return changedRows > 0;
}
