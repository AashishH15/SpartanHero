#include <pch.h>
#include "gtest/gtest.h"

#include <Meter.h>
#include <Game.h>

using namespace std;

// Constants based on level 0 xml config file

//size="200,136"
const double meterHeight = 200;
const double meterWidth = 136;

//id="921"
wstring meterId = L"i921";

// image="meter-back.png"
const wstring backgroundFilename = L"images/meter-back.png";
// image="meter-needle.png"
const wstring needleFilename = L"images/meter-needle.png";
// image="meter-cover.png"
const wstring coverFilename = L"images/meter-cover.png";

// Test that it constructs ok
TEST(Meter, Construct)
{
    // The game our test soundboard will be a part of
    Game game(nullptr);

    // Try constructing it
    Meter meter(&game, backgroundFilename, meterWidth, meterHeight, meterId, needleFilename, coverFilename);
}
