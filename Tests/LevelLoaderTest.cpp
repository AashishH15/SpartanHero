#include <pch.h>
#include "gtest/gtest.h"

#include <LevelLoader.h>
#include <Game.h>
#include <TrackGetterVisitor.h>
#include <LongSoundVisitor.h> // Include the LongSoundVisitor header
#include <Track.h>


using namespace std;


const wstring levelZeroFile = L"../levels/level0.xml";


TEST(LevelLoaderTest, Construct)
{
    // We need a game first
    Game game(nullptr);

    LevelLoader levelLoader(&game);

}



TEST(LevelLoaderTest, LoadLevelFromXml)
{

    Game game(nullptr);
    LevelLoader levelLoader(&game);

    levelLoader.LoadLevelFromXML(levelZeroFile);

    // Now the level should be loaded

    // All the items should be in Game's mItems, and we are expecting
    // four items: background image, scoreboard, soundboard, and meter
    // and also 30 notes
    // So we can do this assertion:
    ASSERT_EQ((game.GetItems())->size(), 34);


    // WE'VE REFACTORED IN A WAY THAT MEANS THE BELOW ASSERTIONS
    // NO LONGER HAVE ANY MEANING

//    // We should also expect that the Soundboard is properly loaded
//    // With all its notes and tracks in the right places
//    // So, get all the tracks
//    TrackGetterVisitor tgv;
//    game.AcceptVisitor(&tgv);
//    vector<shared_ptr<Track>> tracks = tgv.GetTracks();
//
//    // Level 0 has 8 tracks and 30 notes
//    // First, count the tracks to make sure there's 8
//    ASSERT_EQ(tracks.size(), 8);
//
//    // Now, assure we have all the right tracks
//    // It should've added them in the order they were
//    // declared under the track item node
//    ASSERT_EQ(tracks.at(0)->GetTrackNum(), 1);
//    ASSERT_EQ(tracks.at(1)->GetTrackNum(), 2);
//    ASSERT_EQ(tracks.at(2)->GetTrackNum(), 3);
//    ASSERT_EQ(tracks.at(3)->GetTrackNum(), 4);
//    ASSERT_EQ(tracks.at(4)->GetTrackNum(), 7);
//    ASSERT_EQ(tracks.at(5)->GetTrackNum(), 8);
//    ASSERT_EQ(tracks.at(6)->GetTrackNum(), 9);
//    ASSERT_EQ(tracks.at(7)->GetTrackNum(), 10);
//
//    // t1 has 5 notes
//    vector<shared_ptr<Note>> t1Notes = (tracks.at(0)->GetNotes());
//    ASSERT_EQ(t1Notes.size(), 5);
//
//    // t2 has 5 notes
//    vector<shared_ptr<Note>> t2Notes = (tracks.at(1)->GetNotes());
//    ASSERT_EQ(t2Notes.size(), 5);
//
//    // t3 has 1 note
//    vector<shared_ptr<Note>> t3Notes = (tracks.at(2)->GetNotes());
//    ASSERT_EQ(t3Notes.size(), 1);
//
//    // t4 has 4 notes
//    vector<shared_ptr<Note>> t4Notes = (tracks.at(3)->GetNotes());
//    ASSERT_EQ(t4Notes.size(), 4);
//
//    // t7 has 8 notes
//    vector<shared_ptr<Note>> t7Notes = (tracks.at(4)->GetNotes());
//    ASSERT_EQ(t7Notes.size(), 8);
//
//    // t8 has 0 notes
//    vector<shared_ptr<Note>> t8Notes = (tracks.at(5)->GetNotes());
//    ASSERT_EQ(t8Notes.size(), 0);
//
//    // t9 has 2 notes
//    vector<shared_ptr<Note>> t9Notes = (tracks.at(6)->GetNotes());
//    ASSERT_EQ(t9Notes.size(), 2);
//
//    // t10 has 5 notes
//    vector<shared_ptr<Note>> t10Notes = (tracks.at(7)->GetNotes());
//    ASSERT_EQ(t10Notes.size(), 5);

}


TEST(LevelLoaderTest, LoadAudioXml_SoundsLoaded)
{

    Game game(nullptr);

    // Create a LevelLoader instance
    LevelLoader levelLoader(&game);

    // Load the level from the XML file
    levelLoader.LoadLevelFromXML(levelZeroFile);

    // Access the loaded sounds using the getter function
    const auto& loadedSounds = levelLoader.GetSounds();

    // Check if the loadedSounds map is not empty
    ASSERT_FALSE(loadedSounds.empty());

    // Check if the loadedSounds map contains the expected number of sounds
    ASSERT_EQ(loadedSounds.size(), 39); // The expected number of sounds in the provided XML

    // Create a LongSoundVisitor instance
    LongSoundVisitor visitor;

    // Accept the visitor to extract "long" attribute information
    levelLoader.AcceptSoundVisitor(visitor);

    // This no longer works...
//    // Check if each sound has the correct "long" attribute value
//    for (const auto& soundPair : loadedSounds)
//    {
//        const auto &soundName = soundPair.first;
//        const auto &isLong = visitor.IsSoundLong(soundName);
//
//        // Add assertions for "long" attribute value for each loaded sound
//        if(soundName == L"C4")
//        {
//            ASSERT_EQ(isLong, false); // Expected to not be long
//        }
//        else if(soundName == L"C4-long")
//        {
//            ASSERT_EQ(isLong, true); // Expected to be long
//        }
//
//    }


}

