/**
 * @file Game.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"

#include <wx/graphics.h>

#include "Game.h"
#include "LevelLoader.h"
#include "Scoreboard.h"
#include "Meter.h"
#include "GameState.h"
#include "NoteGetterVisitor.h"
#include "SoundboardGetterVisitor.h"
#include "Soundboard.h"
#include "TrackGetterVisitor.h"
#include "Track.h"
#include "ScoreboardGetterVisitor.h"
#include "Scoreboard.h"

using namespace std;


/// Interval of precision that we want to check autoplay for (in beats)
const double AutoplayInterval = 0.1;


/// The number of measures the game will wait after the music is over to display level completed
const int MeasureToWaitBeforeLevelCompleted = 2;


/**
 * Constructor
 * @param audioEngine Audio engine that will be playing the sounds
 */
Game::Game(ma_engine* audioEngine)
{
    mAudioEngine = audioEngine;
    mLevelWidth = 1304;
    mLevelHeight = 900;
    mKeyboard = make_shared<Keyboard>();
    mMusic = nullptr; // this will be changed later.
    // Music has protections against playing a nullptr sound!
    // This just enforces the fact that the game cannot start
    // until a music object has been initialized and given to game

    // Default is fine! The score will be zero by default.
    mScore = Score();

}




/**
 * Draw the game
 * @param graphics Graphics device to draw on
 * @param width Width of the window
 * @param height Height of the window
 */
void Game::OnDraw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height)
{
    // Determine the size of the playing area in pixels
    // This is up to you...
    int pixelWidth = mLevelWidth;
    int pixelHeight = mLevelHeight;


    //
    // Automatic Scaling
    //
    auto scaleX = double(width) / double(pixelWidth);
    auto scaleY = double(height) / double(pixelHeight);
    mScale = std::min(scaleX, scaleY);

    mXOffset = (width - pixelWidth * mScale) / 2.0;
    mYOffset = 0;
    if (height > pixelHeight * mScale)
    {
        mYOffset = (double)((height - pixelHeight * mScale) / 2.0);
    }

    graphics->PushState();

    graphics->Translate(mXOffset, mYOffset);
    graphics->Scale(mScale, mScale);

    //
    // Draw in virtual pixels on the graphics context
    //
    // INSERT YOUR DRAWING CODE HERE
    // Temp: Drawing a rectangle that is the playing area size
    for (auto item : mItems )
    {
        // We shouldn't draw any of the Notes.
        // The notes will only be drawn if they are
        // on a Track.
        if (item->GetId()[0] != 't')
        {
            item->Draw(graphics);
        }


    }


    wxBrush background(*wxRED);
    graphics->SetBrush(background);

    // No need for this anymore... it was covering up everything...
    //graphics->DrawRectangle(0, 0, pixelWidth, pixelHeight);

    graphics->PopState();

}








/**
 * Add an item to the game's vector
 * @param item Shared pointer to the item to add
 */
void Game::AddItem(std::shared_ptr<Item> item)
{
    mItems.push_back(std::move(item));
}





/**
 * Function to take an item and move it to the
 * end (top) of the items list so it displays
 * above other items.
 *
 * @param item point to item to move to front
 *
 * Borrowed from my (Elijah Gleckler) own code from the step assignments
 */
void Game::MoveToFront(shared_ptr<Item> item)
{
    auto location = find(mItems.begin(), mItems.end(), item);

    // This handles the case where the item is not found
    if(location != end(mItems))
    {
        mItems.erase(location);
        // Put the pointer on the back of the list
        mItems.push_back(item);
    }

}





/**
 * Load the game level from a ".xml" XML file.
 *
 * Opens the XML file and reads the nodes, creating items as appropriate.
 *
 * @param filename The filename of the file to load the aquarium from.
 *
 * Borrowed from my (Elijah Gleckler) own code from the step assignments
 */
void Game::LoadLevel(const wstring& filename)
{
    LevelLoader levelLoader(this);
    levelLoader.LoadLevelFromXML(filename);

    // I'm so sorry
    mNotesPassed = 0;
    mNotesHit = 0;

}



/**
 * Clear the items list from the game
 *
 * Deletes all known items in the game.
 *
 * Borrowed from my (Elijah Gleckler) own code from the step assignments
 */
void Game::Clear()
{
    mItems.clear();
}



/**
 * Handle updates for animation, updates all the items
 *
 * @param elapsed The time since the last update
 *
 * Borrowed from my (Elijah Gleckler) own code from the step assignments
 *
 */
void Game::Update(double elapsed)
{


    if (mLevelStarted)
    {

        // First, get some value from music
        mAbsoluteBeat = mMusic->GetAbsoluteBeat(elapsed);

        int beatsPerMeasure = mMusic->GetBeatsPerMeasure();
        //int measure = mMusic->GetMeasure();
        //int measureBeat = mMusic->GetBeats();

        // Now, we should start the music after a measure of counting!
        if (mAbsoluteBeat > beatsPerMeasure)
        {
            // This will only happen once, since Music sets a flag
            mMusic->PlayBackingTrack();
        }

        // We should stop the music if it's time to stop
        if ((mAbsoluteBeat / beatsPerMeasure) > mMusic->GetMeasures() + MeasureToWaitBeforeLevelCompleted)
        {
            mMusic->StopBackingTrack();
            StopLevel();
        }


        // We'll collect and update all the items using their
        // respective visitors

        // Setting the scoreboard
        // First, get it
        ScoreboardGetterVisitor scbgv;
        this->AcceptVisitor(&scbgv);
        auto scoreboard = scbgv.GetScoreboard();


        // Do the countdown
        if (mAbsoluteBeat < beatsPerMeasure)
        {
            int countdown = (int)(beatsPerMeasure - mAbsoluteBeat + 1);
            scoreboard->SetCountdown(countdown);
        }
        // Otherwise, we need to update it with the measure and beat
        else
        {
            // Update with measure and beat
            scoreboard->SetCountdown(0);
            scoreboard->UpdateBeat(mAbsoluteBeat);
        }



        // Use NoteGetterVisitor to gather all the notes
        NoteGetterVisitor ngv;
        this->AcceptVisitor(&ngv);
        vector<Note*> allNotes = ngv.GetNotes();

        // Use TrackGetterVisitor to get all the Tracks
        TrackGetterVisitor tgv;
        this->AcceptVisitor(&tgv);
        auto tracks = tgv.GetTracks();

        // Well... we need the size of the Soundboard in beats
        SoundboardGetterVisitor sbgv;
        this->AcceptVisitor(&sbgv);
        auto soundboard = sbgv.GetSoundboard();
        int sbSizeBeats = soundboard->GetSizeBeats();


        // MAKING SURE THE NOTES ARE DRAWN
        // Iterate over them and find out which notes need to
        // be played soon, creating a list of those "on deck" notes
        vector<Note*> onDeckNotes;


        for(auto note : allNotes)
        {
            // If the absolute beat of the Note is within the
            // Soundboard's length in beats of being played
            double noteBeat = note->GetAbsoluteBeat();
            if (noteBeat - sbSizeBeats <= mAbsoluteBeat && noteBeat > mAbsoluteBeat)
            {
                // Add this note to the on deck list
                onDeckNotes.push_back(note);
            }

        }

        // Build up the onDeckNotes vector
        // add all the "on deck" notes to the correct tracks
        for (Note* note : onDeckNotes)
        {
            // Find the track it belongs on
            for (auto track : tracks)
            {
                // Find the match between track num and second char of id...
                // this is kinda scuffed, but... whatever.
                if (note->GetId() == 't' + to_wstring(track->GetTrackNum()))
                {
                    // Add this note to the correct track!
                    // The track will draw it.
                    auto trackNotes = track->GetNotes();
                    trackNotes->push_back(note);
                    break;
                }

            }

        }



        // MAKING SURE THE NOTES ARE PLAYED AT THE RIGHT TIME
        // Ok, well each track has its Notes, and the track also knows
        // which key it is associated with.
        // So, given a set of keys being pressed at any given time, we need
        // to ask:
        // Which track has this key?
        // What are the Notes of this track?
        // Are any of them due to be played?
        // If so, we will play them.
        // If autoplay is on, we'll play them regardless of whether
        // the correct key is pressed


        // The list of tracks whose keys are being pressed
        vector<shared_ptr<Track>> pressedKeyTracks;

        // Check which keys are pressed
        auto keysPressed = GetKeyboard()->GetPressedKeys();


        // Loop over this set (of chars) and...
        for (char key : keysPressed)
        {
            // Find the track with this key code
            for(auto track : tracks)
            {
                // If the track key code matches, add it to
                // the list of Tracks whose keys are being pressed

                if(track->GetKeyCode() == key)
                {
                    pressedKeyTracks.push_back(track);
                }
            }
        }

        //mKeyboard->PrintKeys();

        // Now we have a list of all the tracks whose keys are being pressed
        // We also have a list of all the Notes.
        // So, we can check this list of notes to see which ones need to be played
        for (auto note : allNotes)
        {

            // For each note...
            // Check the absolute beat
            double noteBeat = note->GetAbsoluteBeat();


            // If autoplay is not on,
            if (!mAutoplayOn)
            {

                // Also, set all the mKeyPressed to false.
                // In a second, we'll set all the relevant Notes's booleans
                // to true. However, this can just get set to false here because
                // the boolean isn't used until Item::Update is called for all the
                // Notes at the end of Update. After this line, all the correct
                // ones will be set to true.
                note->SetKeyPressed(false);


                // Then, we should check whether the Track corresponding to
                // this note has its key pressed
                for (auto track : pressedKeyTracks)
                {
                    // Find the track corresponding to this
                    // Must convert char to int.
                    if(note->GetId() == 't' + to_wstring(track->GetTrackNum()))
                    {
                        // Now we know that, for this note, that is in the tolerance range,
                        // the track for this note has its key pressed. so.
                        note->SetKeyPressed(true);

                        // Update for realtime accuracy
                        note->Update(elapsed);
                    }

                }

            }

            // If autoplay is on, then we can just straight up play the note
            // if it's the right time
            else
            {
                // For autoplay accuracy
                note->Update(elapsed);

                // Autoplay should play notes at basically the right time
                if (noteBeat > mAbsoluteBeat - AutoplayInterval && noteBeat < mAbsoluteBeat + AutoplayInterval)
                {
                    note->SetKeyPressed(true);
                    // Update for realtime accuracy
                    note->Update(elapsed);
                }

            }

            if(note->GetAddScore() && !(note->GetSound()->IsLong()))
            {
                scoreboard->UpdateScore();
                note->SetAddScoreFalse();
            }

            if(note->GetAddBonus() && note->GetSound()->IsLong())
            {
                scoreboard->AddScoreBonus(note, mAbsoluteBeat, mAutoplayOn);
            }

        }


        // I feel like the time complexity on this is garbage... but maybe it's fine.

    }


    // Update all items for animation
    // Updates all the notes for playing
    for (auto item : mItems)
    {
        item->Update(elapsed);
    }




}


/**
 * Function to increment notes correctly played
 */
void Game::IncrementNotesHit()
{
    // Increment the notes correctly played
    mNotesHit++;
}


/**
 * Increment the number of notes whose time has passed
 */
void Game::IncrementNotesPassed()
{
    mNotesPassed++;
}


/**
 * Accept a visitor for the collection
 *
 * @param visitor The visitor for the collection
 */
void Game::AcceptVisitor(ItemVisitor* visitor)
{
    for (auto item : mItems)
    {
        item->AcceptVisitor(visitor);
    }
}



/**
 * Finds an item by its ID.
 * @param id The ID of the item to find.
 * @return A shared pointer to the item if found, otherwise nullptr.
 */
shared_ptr<Item> Game::FindByID(const std::string& id) {
    for (auto& item : mItems) {
        if (item->GetId() == id) {
            return item;
        }
    }
    return nullptr;
}






/**
 * Code to start the level
 */
void Game::StartLevel()
{

    // Start the level!
    mLevelStarted = true;

    // Find the scoredboard and stop the "Get ready" thing
    ScoreboardGetterVisitor scbgv;
    this->AcceptVisitor(&scbgv);
    auto scoreboard = scbgv.GetScoreboard();
    scoreboard->SetLevelAboutToBegin(false);

    mAbsoluteBeat = 0;

    // Reset these for correct meter display
    mNotesHit = 0;
    mNotesPassed = 0;

}



/**
 * Stop level
 */
void Game::StopLevel()
{
    // Stop the level!
    mLevelStarted = false;

    // Reset these for correct meter display
    mNotesHit = 0;
    mNotesPassed = 0;
}









