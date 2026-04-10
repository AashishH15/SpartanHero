/**
 * @file ScoreboardGetterVisitor.h
 * @author Elijah Gleckler
 *
 * Finds the scoreboard in a mix of Items
 */

#include "ItemVisitor.h"

#ifndef PROJECT1_GAMELIB_SCOREBOARDGETTERVISITOR_H
#define PROJECT1_GAMELIB_SCOREBOARDGETTERVISITOR_H

/**
* @class ScoreboardGetterVisitor
* This class is a visitor that retrieves the scoreboard from a collection of items.
*
* It inherits from the ItemVisitor class and overrides the VisitScoreboard method to store the visited scoreboard.
* It also provides a method to get the retrieved scoreboard.
*/
class ScoreboardGetterVisitor : public ItemVisitor
{
private:

    /// Scoreboard we've collected
    Scoreboard* mScoreboard;

public:


    void VisitScoreboard(Scoreboard* sb) override;

    /**
     * Getter for the scoreboard we've collected
     * @return pointer to Scoreboard object we've collected
     */
    Scoreboard* GetScoreboard() const { return mScoreboard; }

};

#endif //PROJECT1_GAMELIB_SCOREBOARDGETTERVISITOR_H
