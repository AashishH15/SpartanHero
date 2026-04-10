/**
 * @file NoteGetterVisitor.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * This visitor's sole job is to get a
 * list of all the Notes from Game
 */

#ifndef PROJECT1_GAMELIB_NOTEGETTERVISITOR_H
#define PROJECT1_GAMELIB_NOTEGETTERVISITOR_H

#include <vector>

#include "ItemVisitor.h"


/**
 * This visitor's sole job is to get a
 * list of all the Notes from Game
 */
class NoteGetterVisitor : public ItemVisitor
{
private:

    /// All the Notes we've collected
    std::vector<Note*> mNotes;


public:


    void VisitNote(Note* note) override;

    /**
     * Getter for notes
     * @return mNotes
     */
    std::vector<Note*>& GetNotes() { return mNotes; }

};

#endif //PROJECT1_GAMELIB_NOTEGETTERVISITOR_H
