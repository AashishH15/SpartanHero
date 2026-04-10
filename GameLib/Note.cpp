/**
 * @file Note.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "Note.h"
#include "Game.h"


using namespace std;


/// The time before the Note's absolute beat that it plays for purpose of the meter.
const double CountAsPlayedAdjuster = 0.1;


/**
 * @brief Constructs a new Note object.
 *
 * @param game Pointer to the Game object.
 * @param imgFilename The image file name.
 * @param bmapWidth The bitmap width.
 * @param bmapHeight The bitmap height.
 * @param measure The measure.
 * @param beat The beat.
 * @param duration The duration.
 * @param tolerance The tolerance.
 * @param sound The sound.
 */
Note::Note(Game* game, std::wstring imgFilename, double bmapWidth, double bmapHeight, int measure , double beat, double duration, double tolerance, unique_ptr<Sound> sound) : Item(game, imgFilename, bmapWidth, bmapHeight)
{

    // We have to make a copy of each sound
    // so they can play separately and stuff
    mSound = std::move(sound);

    // I guess I could've done an initializer list...
    mDuration = duration;
    mTolerance = tolerance;

    mMaxBmapWidth = bmapWidth;
    mMaxBmapHeight = bmapHeight;

    // Calculating absolute beat:
    // First, we need to know this.
    int beatsPerMeasure = game->GetMusic()->GetBeatsPerMeasure();
    mAbsoluteBeat = (measure * beatsPerMeasure) + (beat - 1);


    // All sound.... yeah
    mCurrentlyPlaying = false;

    // Shhhhh......
    SetLocation(-100,-100);


}




void Note::Draw(std::shared_ptr<wxGraphicsContext> gc)
{

    // yeah...
    Item::Draw(gc);
    //cout << "note drawn" << endl;
}



/**
 * Load the info for this note from it's 'note' node in 'music'
 * @param node 'note' node from 'music'
 */
void Note::XmlLoadItem(wxXmlNode *node)
{
    // TO DO
    // need to set a starting location somehow?
    // It will have to be under the Soundboard cover on the correct track.
    // Shouldn't be too hard to do, but kinda interesting

}




/**
 * Override of Item::Update
 * we should stop playing the Note's sound
 * after it's duration in beats has passed
 * @param elapsed time in seconds that has elapsed since
 * last update
 */
void Note::Update(double elapsed)
{
    mTime += elapsed;

    // THis will be useful
    double musicBeat = GetGame()->GetAbsoluteBeat();


    // if the note's time has passed, we must tell game.
    // so the meter can update
    // set the flag so the next block only happens once

    if(GetGame()->GetLevelStatus())
    {
        if (musicBeat >= mAbsoluteBeat - CountAsPlayedAdjuster && !mTimeHasPassed)
        {
            //cout << "time has passed. " << mAbsoluteBeat << endl;
            mTimeHasPassed = true;
            GetGame()->IncrementNotesPassed();

        }
    }






    // CODE FOR PLAYING SUCCESSFUL NOTE:
    // First, play the note if it's key
    // is being pressed!
    if (mKeyPressed)
    {
        // Check whether the difference between Music's absolute beat and
        // the beat this note must be played at is within the tolerance interval
        if (mAbsoluteBeat >= musicBeat - mTolerance && mAbsoluteBeat <= musicBeat + mTolerance)
        {
            // If it is, we're good to play the sound!
            PlaySound();
            mStartTime = mTime;
            // Increment score?

        }

    }

    // Keeping track of hold time for score's sake
    if (mKeyPressed && mCurrentlyPlaying)
    {
        mHoldTime += elapsed;
    }

    // Beat the note should be stopped at
    double noteEndBeat = mAbsoluteBeat + mDuration;

    // If this note's time has passed,
    // only cut off the long beats
    if(mSound->IsLong() && (musicBeat > noteEndBeat))
    {
        StopPlaying();
    }

    // also, we need to make sure long notes only play
    // as long as you hold them
    if (mSound->IsLong() && !mKeyPressed)
    {
        StopPlaying();
    }





}


/**
* Play the sound of this Note
*/
void Note::PlaySound()
{

    // We don't want to replay sounds!
    if(!mCurrentlyPlaying)
    {
        // Gotta be sure...
        if (mSound != nullptr)
        {
            mSound->PlaySound();
            // wait for the duration amount of time?? How to implement..??
            // This is horrible, but we know "playsound" will only happen
            // once per Note, and will only trigger if it's played successfully
            GetGame()->IncrementNotesHit();
            mCurrentlyPlaying = true;
            mAddScore = true;
        }
    }

}




/**
 * Stop playing this Note's sound
 */
void Note::StopPlaying()
{
    // Gotta be sure...
    if (mSound != nullptr && mCurrentlyPlaying)
    {
        mSound->PlayEnd();
        mCurrentlyPlaying = false;
        mAddBonus = true;
        mHoldTime = mTime - mStartTime;
    }
}


