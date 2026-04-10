#include <pch.h>
#include "gtest/gtest.h"

#include <Scoreboard.h>
#include <Game.h>

using namespace std;

// Constants based on level 0 xml config file

//size="200,136"
const double scoreboardHeight = 200;
const double scoreboardWidth = 136;

//id="i871"
wstring scoreboardId = L"i871";

// image="score-board.png"
const wstring scoreboardFilename = L"images/score-board.png";

// Test that it constructs ok
TEST(Scoreboard, Construct)
{
    // The game our test soundboard will be a part of
    Game game(nullptr);

    // Try constructing it
    Scoreboard scoreboard(&game, scoreboardFilename, scoreboardWidth, scoreboardHeight, scoreboardId);
}
