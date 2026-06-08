#include "sqlite3.h"
#include <Database.h>
#include <iostream>

int main()
{
	Database database("notes.db");
	
	if (!database.isOpen())
	{
		std::cout << "Could not open database\n";
		return 1;
	}

	const bool created = database.execute(
		"CREATE TABLE IF NOT EXISTS notes ("
		"id INTEGER PRIMARY KEY AUTOINCREMENT,"
		"text TEXT NOT NULL"
		");");

	if (!created)
	{
		std::cout << "Could not create notes table\n";
		return 1;
	}

	if (!database.addNote("First note from prepared statement"))
	{
		std::cout << "Could not add note\n";
		return 1;
	}

	const std::vector<Note> notes = database.listNotes();

	for (const Note& note : notes)
	{
		std::cout << note.id << " | " << note.text << "\n";
	}

	return 0;
}