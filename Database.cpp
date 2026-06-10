#include "Database.h"
#include <string>
#include <vector>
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

sqlite3* Database::handle() const
{
    return database;
}