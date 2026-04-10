/**
 * @file NoteGetterVisitor.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */


#include "pch.h"
#include "NoteGetterVisitor.h"
#include "Note.h"

using namespace std;


/**
 * Override of Visit Note, just adds
 * a pointer to the mNotes vector.
 * @param note Pointer to the Note we're visiting
 */
void NoteGetterVisitor::VisitNote(Note *note)
{
    mNotes.push_back(note);
}
