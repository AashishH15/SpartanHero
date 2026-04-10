#include <pch.h>
#include "gtest/gtest.h"

#include <Game.h>
#include <LevelLoader.h>

#include <NoteGetterVisitor.h>

using namespace std;


/// We'll test with this level file
const wstring levelZeroFile = L"../levels/level0.xml";


TEST(NoteGetterVisitorTest, VisitNote)
{

    // Make a game and load level 0
    Game game(nullptr);
    LevelLoader levelLoader(&game);
    levelLoader.LoadLevelFromXML(levelZeroFile);

    // Now, we should have a list of 34 items in Game::mItems
    ASSERT_EQ(game.GetItems()->size(), 34);

    // 30 of these should be notes.
    // Let's try out our visitor!
    NoteGetterVisitor ngv;
    game.AcceptVisitor(&ngv);

    // Now, there should be a list of the 30 notes inside ngv
    ASSERT_EQ(ngv.GetNotes().size(), 30);

    // Hooray!

}

