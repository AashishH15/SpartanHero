/**
 * @file TrackGetterVisitor.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * A visitor whose only job is to return a list
 * of all the Tracks from the game
 */

#ifndef PROJECT1_GAMELIB_TRACKGETTERVISITOR_H
#define PROJECT1_GAMELIB_TRACKGETTERVISITOR_H

#include <vector>
#include "ItemVisitor.h"

/*
 * Forward declaration:
 * This visitor needs to know it's going to visit some
 * Track objects, but literally nothing about them except
 * that they exist.
 */
class Track;

/**
 * A visitor to get a list of pointer to all the Tracks of the game
 */
class TrackGetterVisitor : public ItemVisitor
{
private:

    /// A list of all the Tracks in the game (after visiting all Items...)
    std::vector<std::shared_ptr<Track>> mTracks;


public:

    void VisitSoundboard(Soundboard* sb) override;

    /**
     * Get all the Track pointers this visitor has collected
     * @return a list of Track smart, shared pointers
     */
    std::vector<std::shared_ptr<Track>> GetTracks() const { return mTracks; }

};

#endif //PROJECT1_GAMELIB_TRACKGETTERVISITOR_H
