/**
 * @file ScoreboardGetterVisitor.cpp
 * @author Elijah Gleckler
 *
 */

#include "pch.h"
#include "ScoreboardGetterVisitor.h"

using namespace std;

/**
 * Visits a Scoreboard object and stores it.
 * @param scoreBoard Scoreboard to visit
 */
void ScoreboardGetterVisitor::VisitScoreboard(Scoreboard* scoreBoard)
{
    // Easy as that...
    mScoreboard = scoreBoard;
}