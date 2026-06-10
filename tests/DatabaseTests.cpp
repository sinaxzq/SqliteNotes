#include "Database.h"
#include "NoteRepository.h"

#include <cassert>
#include <vector>

namespace
{
    void testAddAndList()
    {
        Database database(":memory:");

        assert(database.isOpen());

        NoteRepository notes(database);

        assert(notes.initializeSchema());

        assert(notes.add("first"));
        assert(notes.add("second"));

        const std::vector<Note> savedNotes = notes.list();

        assert(savedNotes.size() == 2);
        assert(savedNotes[0].text == "first");
        assert(savedNotes[1].text == "second");
    }

    void testUpdateExistingNote()
    {
        Database database(":memory:");

        assert(database.isOpen());

        NoteRepository notes(database);

        assert(notes.initializeSchema());;

        assert(notes.add("old"));

        const std::vector<Note> notesBeforeUpdate = notes.list();
        assert(notesBeforeUpdate.size() == 1);

        const int idToUpdate = notesBeforeUpdate[0].id;

        assert(notes.update(idToUpdate , "new"));

        const std::vector<Note> notesAfterUpdate = notes.list();

        assert(notesAfterUpdate.size() == 1);
        assert(notesAfterUpdate[0].id == idToUpdate);
        assert(notesAfterUpdate[0].text == "new");
    }

    void testDeleteExistingNote()
    {
        Database database(":memory:");

        assert(database.isOpen());

        NoteRepository notes(database);

        assert(notes.initializeSchema());

        assert(notes.add("Test note 1"));
        assert(notes.add("Test note 2"));

        const std::vector<Note> notesBeforeDelete = notes.list();
        assert(notesBeforeDelete.size() == 2);

        const int idToDelete = notesBeforeDelete[0].id;

        assert(notes.remove(idToDelete));

        const std::vector<Note> notesAfterDelete = notes.list();

        assert(notesAfterDelete.size() == 1);
        assert(notesAfterDelete[0].text == "Test note 2");
    }

    void testUpdateMissingNoteFails()
    {
        Database database(":memory:");

        assert(database.isOpen());

        NoteRepository notes(database);

        assert(notes.initializeSchema());

        assert(!notes.update(999 , "ghost"));
    }

    void testDeleteMissingNoteFails()
    {
        Database database(":memory:");

        assert(database.isOpen());

        NoteRepository notes(database);

        assert(notes.initializeSchema());

        assert(!notes.remove(999));
    }
} // namespace

int main()
{
    testAddAndList();
    testUpdateExistingNote();
    testDeleteExistingNote();
    testUpdateMissingNoteFails();
    testDeleteMissingNoteFails();

    return 0;
}