/**
 * @file SoundboardGetterVisitor.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 *  Finds the Sundboard objcet in a mixed list of items
 */

#include "ItemVisitor.h"

#ifndef PROJECT1_GAMELIB_SOUNDBOARDGETTERVISITOR_H
#define PROJECT1_GAMELIB_SOUNDBOARDGETTERVISITOR_H

/**
 * A simple visitor that will find and return a pointer to
 * the last Soundboard object it has visited in a list of many Items
 */
class SoundboardGetterVisitor : public ItemVisitor
{
private:

    /// The soundboard object we've found.
    Soundboard* mSoundboard;

public:

    void VisitSoundboard(Soundboard* sb) override;

    /**
     * @brief Retrieves the visited Soundboard object.
     * @return Soundboard* The visited Soundboard object.
     */
     Soundboard* GetSoundboard() const { return mSoundboard; }

};

#endif //PROJECT1_GAMELIB_SOUNDBOARDGETTERVISITOR_H
