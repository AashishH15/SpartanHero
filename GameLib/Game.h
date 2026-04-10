/**
 * @file Game.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * Stores the data to describe this game,
 * including visual features
 *
 * Has methods that describe how to paint
 * the game on a wxDC device context
 */

#ifndef PROJECT1_GAMELIB_GAME_H
#define PROJECT1_GAMELIB_GAME_H

#include <memory> // for smart pointers
#include <vector> // for the list of items in this game

#include "Item.h"
#include "Keyboard.h"
#include "Scoreboard.h"
#include "Meter.h"
#include "miniaudio.h"
#include "Music.h"
#include "Score.h"


/**
 * Stores the data associated with the Spartan Hero game,
 * including instructions on how to draw it on a wxDC device context
 */
class Game
{
private:
    /// Game Scale
    double mScale;

    /// Game Y Offset
    double mYOffset;

    /// Game X Offset
    double mXOffset;

    int mLevelWidth; ///< width of the level currently loaded in pixels
    int mLevelHeight; ///< height of the level currently loaded in pixels

    /// Is autoplay mode on?
    bool mAutoplayOn = false;


    /// Score of the game
    Score mScore;

    /// Number of notes that have passed
    int mNotesPassed = 0;

    /// Number of notes that have been hit
    int mNotesHit = 0;

    /// Pointer to the audio engine, so all the sounds can be loaded properly
    ma_engine* mAudioEngine;

    /// All of the items that will be displayed in our game
    std::vector<std::shared_ptr<Item>> mItems;

    /// Keeps track of the keys being pressed
    std::shared_ptr<Keyboard> mKeyboard;

    /// Keeps track of the tempo, beats per measure, etc. to help with game sequencing
    std::shared_ptr<Music> mMusic;


    /// Is the level started? Should the game be going yet?
    bool mLevelStarted = false;


    /// Absolute beat of the game right now
    double mAbsoluteBeat = 0;




public:

    Game() = delete; // delete default constructor

    Game(ma_engine* audioEngine);

    void AddItem(std::shared_ptr<Item> item);

    void MoveToFront(std::shared_ptr<Item> item);

    void LoadLevel(const std::wstring& filename);

    void Clear();

    void Update(double elapsed);

    void OnDraw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height);

    void AcceptVisitor(ItemVisitor *visitor);

    /**
     * Plays a successful note.
     */
    void PlaySuccessfulNote();

    /**
     * Finds an item by its ID.
     * @param id The ID of the item to find.
     * @return A shared pointer to the item if found, otherwise nullptr.
     */
    std::shared_ptr<Item> FindByID(const std::string &id);

    /**
     * Getter for notesPassed
     * @return The number of notes that have passed
     */
    int GetNotesPassed() { return mNotesPassed; }

    /**
     * Getter for notesHit
     * @return The number of notes that have been hit
     */
    int GetNotesHit() { return mNotesHit; }

    /**
     * Getter for items
     * @return A pointer to the vector of shared pointers to the items in the game
     */
    std::vector<std::shared_ptr<Item>>* GetItems() { return &mItems; }


    /**
     * Getter for keyboard
     * @return A shared pointer to the keyboard
     */
     std::shared_ptr<Keyboard> GetKeyboard() { return mKeyboard; }


    /**
    * Setter for the levelWidth, levelHeight params
    * @param width The width of the level
    * @param height The height of the level
    */
    void SetLevelSize(int width, int height) { mLevelWidth = width; mLevelHeight = height; }


      /**
       * Getter for audio engine, so we can tell LevelLoader how to load sounds
       * @return mAudioEngine
       */
       ma_engine* GetAudioEngine() { return mAudioEngine; }


       /**
        * Setter for mMusic
        * @param music Pointer to the music object
        */
       void SetMusic(std::shared_ptr<Music> music) { mMusic = music; }


    /**
     * Getter for mMusic
     * @return A shared pointer to the music object
     */
    std::shared_ptr<Music> GetMusic() { return mMusic; }




    void IncrementNotesHit();
    void IncrementNotesPassed();



    /**
     * Starts the level.
     */
    void StartLevel();

    /**
     * Stops the level.
     */
    void StopLevel();


    /**
     * Getter for absolute beat
     * @return mAbsoluteBeat
     */
    double GetAbsoluteBeat() const { return mAbsoluteBeat; }

    /**
     * Setter for autoplay
     */
    void SetAutoplay() { mAutoplayOn = !mAutoplayOn; }


    /**
     * Tells you if the level is running on not
     * @return true if level is running, false if not.
     */
    bool GetLevelStatus() { return mLevelStarted; }



};

#endif //PROJECT1_GAMELIB_GAME_H
