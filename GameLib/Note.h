/**
 * @file Note.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 *
 */

#ifndef PROJECT1_GAMELIB_NOTE_H
#define PROJECT1_GAMELIB_NOTE_H

#include "Item.h"
#include "Sound.h"


/*
 * Forward declaration:
 *
 * Notes should know they belong to some Track, just so they
 * can draw themselves on the correct location and know if they
 * are clicked at the right time.
 *
 *
 */
class Track;

/**
 * @class Note
 * This class represents a note in the game.
 *
 * A note is an object that can be interacted with within the game.
 * It has properties such as sound, duration, and tolerance.
 * It also has behaviors such as playing sound, stopping playing, and accepting visitors.
 */
class Note : public Item
{
private:

    /// The Sound of this Note when played
    std::unique_ptr<Sound> mSound;

    /// The absolute beat/exact beat into this song that the note plays at
    double mAbsoluteBeat;

    /// The duration (in beats) this note plays for
    double mDuration;

    /// The allowed error in beats this note must be played in
    double mTolerance;

    /// We don't want to replay sounds!
    bool mCurrentlyPlaying;

    double mMaxBmapWidth; ///< puck will be shrinking/growing depending on track pos!
    double mMaxBmapHeight; ///< puck will be shrinking/growing depending on track pos!

    /// How long has this note been held for. Used for long notes' scores.
    double mHoldTime = 0;

    /// When did the note start playing
    double mStartTime;


    /// Is the key for this note pressed?
    bool mKeyPressed = false;

    /// Should I add bonus
    bool mAddBonus = false;

    /// Should I add score
    bool mAddScore = false;

    /// Current Time
    double mTime = 0;

    /// Has this note's time passed, and has it been marked as passed?
    bool mTimeHasPassed = false;


public:

    // No default construction allowed!
    Note() = delete;

    // Not sure why doxygen is having us do this?
    // Why doesn't it recognize the constructor in the cpp file?
    // They are identical in signature as far as syntax goes!!
    /**
     * ?
     * @param game  ?
     * @param imgFilename  ?
     * @param bmapWidth hh
     * @param bmapHeight h
     * @param measure f
     * @param beat f
     * @param duration f
     * @param tolerance f
     * @param sound f
     */
    Note(Game* game, std::wstring imgFilename, double bmapWidth, double bmapHeight, int measure , double beat, double duration, double tolerance, std::unique_ptr<Sound> sound);


    void XmlLoadItem(wxXmlNode *node) override;

    /**
     * @brief Draws the Note object.
     * @param gc Shared pointer to the graphics context.
     */
    void Draw(std::shared_ptr<wxGraphicsContext> gc) override;

    void PlaySound();
    void StopPlaying();

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    void AcceptVisitor(ItemVisitor* visitor) override { visitor->VisitNote(this); }


    /**
     * Getter for absolute beat, so we can know when this
     * Note should play
     * @return mAbsoluteBeat
     */
     double GetAbsoluteBeat() const { return mAbsoluteBeat; }


    /**
    * Getter for hold time
    * @return mHoldTime
    */
    double GetHoldTime() const { return mHoldTime; }


     /**
      * Game needs to know when to play Notes
      * @return mTolerance
      */
      double GetTolerance() const { return mTolerance; }


      /**
       * Game needs to know when to stop playing the notes
       * so it sounds clear
       * @return mDuration in beats
       */
       double GetDuration() const { return mDuration; }

        /**
        * Getter for mAddBonus
        * @return mAddBonus
        */
        bool GetAddBonus() { return mAddBonus; }

       /**
       * Getter for mAddScore
       * @return mAddScore
       */
        bool GetAddScore() { return mAddScore; }

        /**
        * Setter for mAddBonus to false
        */
        void SetAddBonusFalse() { mAddBonus = false; }

        /**
        * @brief Sets the mAddScore member to false.
        */
        void SetAddScoreFalse() { mAddScore = false; }


       /**
        * So we can do the foreshortening
        * @return mMaxBmapWidth in virtual pixels
        */
       double GetMaxBmapWidth() const { return mMaxBmapWidth; }


       /**
        * So we can do foreshortening
        * @return mMaxBmapWidth in virtual pixels
        */
       double GetMaxBmapHeight() const { return mMaxBmapHeight; }

       /**
        * For flagging the note's key to be pressed
        * @param val bool to set mKetPressed as
        */
        void SetKeyPressed(bool val) { mKeyPressed = val;}

        /**
        * @brief Retrieves the sound of the Note object.
        * @return Pointer to the Sound object.
        */
       Sound* GetSound() const { return mSound.get(); }

       void Update(double elapsed) override;
};

#endif //PROJECT1_GAMELIB_NOTE_H
