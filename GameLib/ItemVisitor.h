/**
 * @file ItemVisitor.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * Abstract Item visitor class
 *
 * Has functionality for each type of item it visits
 */

#ifndef PROJECT1_GAMELIB_ITEMVISITOR_H
#define PROJECT1_GAMELIB_ITEMVISITOR_H

/*
 * Forward declarations:
 * This class should know that it visits many Item types,
 * but doesn't need to know anything about them yet
 * (it will talk to them later...)
 */
//class Image
class Meter;
class Note;
class Scoreboard;
class Soundboard;


/**
 * Abstract Item visitor base class.
 *
 * Has functionality for each type of item it visits
 */
class ItemVisitor
{
protected:
    /**
     * Constructor, ensure this is abstract class
     */
     ItemVisitor() {}

private:
    //

public:
    virtual ~ItemVisitor() {}

    /**
     * Visit a Meter object
     * @param meter Pointer to Meter object to visit
     */
     virtual void VisitMeter(Meter* meter) {}


    /**
    * Visit a Note object
    * @param note Pointer to Note object to visit
    */
    virtual void VisitNote(Note* note) {}


    /**
     * Visit a Scoreboard object
     * @param scoreboard Pointer to Soundboard object to visit
     */
    virtual void VisitScoreboard(Scoreboard* scoreboard) {}


    /**
     * Visit a Soundboard object
     * @param soundboard Pointer to Soundboard object to visit
     */
    virtual void VisitSoundboard(Soundboard* soundboard) {}

};

#endif //PROJECT1_GAMELIB_ITEMVISITOR_H
