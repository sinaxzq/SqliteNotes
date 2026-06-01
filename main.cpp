#include "sqlite3.h"

#include <iostream>

int main()
{
	sqlite3* database = nullptr;

	const int openResult = sqlite3_open("notes.db" , &database);

	if (openResult != SQLITE_OK)
	{
		const char* message = database != nullptr ? sqlite3_errmsg(database) : "unknown error";
		std::cout << "Could not open database: " << message << "\n";

		sqlite3_close(database);
		return 1;
	}

	const char* createTableSql =
		"CREATE TABLE IF NOT EXISTS notes ("
		"id INTEGER PRIMARY KEY AUTOINCREMENT,"
		"text TEXT NOT NULL"
		");";

	char* errorMessage = nullptr;

	const int execResult = 
		sqlite3_exec(database , createTableSql , nullptr , nullptr , &errorMessage);
	
	if (execResult != SQLITE_OK)
	{
		std::cout << "SQL error: " << errorMessage << "\n";
		
		sqlite3_free(errorMessage);
		sqlite3_close(database);
		return 1;
	}

	sqlite3_close(database);

	std::cout << "Database initialized\n";
	return 0;
}