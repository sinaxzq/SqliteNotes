#include "Database.h"

#include <cassert>
#include <string>
#include <vector>

namespace
{
    bool ensureSchema(Database& database)
    {
        return database.execute(
            "CREATE TABLE IF NOT EXISTS notes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "text TEXT NOT NULL"
        ");");
    }
}

void testAddAndList()
{
    Database database(":memory:");

    assert(database.isOpen());
    assert(ensureSchema(database));

    assert(database.addNote("first"));
    assert(database.addNote("second"));

    const std::vector<Note> notes = database.listNotes();

    assert(notes.size() == 2);
    assert(notes[0].text == "first");
    assert(notes[1].text == "second");
}

void testUpdateExistingNote()
{
    Database database(":memory:");

    assert(database.isOpen());
    assert(ensureSchema(database));

    assert(database.addNote("Test note"));

    assert(database.updateNote(1 , "New note"));

    assert(database.listNotes()[0].text == "New note");   
}

void testDeleteExistingNote()
{
    Database database(":memory:");

    assert(database.isOpen());
    assert(ensureSchema(database));

    assert(database.addNote("Test note 1"));
    assert(database.addNote("Test note 2"));

    const std::vector<Note> notesBeforeDelete = database.listNotes();
    assert(notesBeforeDelete.size() == 2);

    const int idToDelete = notesBeforeDelete[0].id;

    assert(database.deleteNote(idToDelete));

    const std::vector<Note> notesAfterDelete = database.listNotes();

    assert(notesAfterDelete.size() == 1);
    assert(notesAfterDelete[0].text == "Test note 2");
}

void testUpdateMissingNoteFails()
{
    Database database(":memory:");

    assert(database.isOpen());
    assert(ensureSchema(database));

    assert(!database.updateNote(999 , "ghost"));
}

void testDeleteMissingNoteFails()
{
    Database database(":memory:");

    assert(database.isOpen());
    assert(ensureSchema(database));

    assert(!database.deleteNote(999));
}

int main()
{
    testAddAndList();
    testUpdateExistingNote();
    testDeleteExistingNote();
    testUpdateMissingNoteFails();
    testDeleteMissingNoteFails();

    return 0;
}