#include <pch.h>
#include "gtest/gtest.h"
#include <wx/image.h>
#include <wx/graphics.h>

#include <Soundboard.h>
#include <Game.h>
#include <GameView.h>
using namespace std;



// Constants based on level 0 xml config file
//size="726,545"
const int bmapHeight = 726;
const int bmapWidth = 545;
// size-beats="4"
// top-width="300"
const int topWidth = 300;
// image="sound-board.png"
const wstring bgFilename = L"./images/sound-board.png";
// cover="sound-board-cover.png"
const wstring coverFilename = L"./images/sound-board-cover.png";
/// size in beats of the soundboard
const int sizeBeats = 4;


// Test fixture
class SoundboardTest : public ::testing::Test {
protected:
    unique_ptr<Soundboard> sb;
    unique_ptr<Game> game;

    void SetUp() override {
    game = make_unique<Game>(nullptr);
    sb = make_unique<Soundboard>(game.get(), bgFilename, coverFilename, bmapWidth, bmapHeight, topWidth, sizeBeats);
    }


};



// Test that it constructs ok
TEST_F(SoundboardTest, Construct)
{
    // The game our test soundboard will be a part of
    Game game(nullptr);

    // Try constructing it
    Soundboard sb(&game, bgFilename, coverFilename,
    bmapWidth, bmapHeight, topWidth, sizeBeats);


}







