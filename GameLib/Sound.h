/**
 * @file Sound.h
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 *
 *
 */

#ifndef PROJECT1_GAMELIB_SOUND_H
#define PROJECT1_GAMELIB_SOUND_H

#include "miniaudio.h"
#include <wx/wx.h>
#include <string>

/**
 * @class Sound
 * @brief class represents a sound in the game.
 *
 * A sound is an object that can be played within the game.
 * It has properties such as volume, duration, and file path.
 * It also has behaviors such as playing and stopping the sound.
 */
class Sound
{
private:

    /**
     * @brief The sound object from miniaudio library.
     *
     * This object is used to handle the sound operations like playing and stopping the sound.
     */
    ma_sound mSound;    // miniaudio sound object

    /**
     * @brief Indicates if the sound is loaded successfully.
     *
     * This variable is set to true if the sound file is loaded without any errors.
     * If there's an error while loading the sound file, it's set to false.
     */
    bool mLoaded = false; // Indicates if the sound is loaded successfully

    /**
     * @brief The file path of the sound.
     *
     * This variable stores the location of the sound file in the system.
     */
    std::wstring mFilePath;

    /**
     * @brief Indicates if the sound is long.
     *
     * This variable is set to true if the sound duration is long.
     * It's used to categorize the sounds based on their duration.
     */
    bool mIsLong; // Member variable to store the "long" attribute


public:

    // It would be bad to create a sound without initializing the
    // audio engine/audio file, and then calling Play...
    //Sound() = delete;

    // Constructor
    Sound(ma_engine *audioEngine, const wxString &audioFile, float volume, bool isLong);

    // Destructor
    ~Sound();

    // Play the sound
    void PlaySound();

    // Stop playing the sound
    void PlayEnd();

    /**
     * @brief Checks if the sound is long.
     *
     * This function returns the value of the private member variable mIsLong.
     * If the sound is long, it returns true. Otherwise, it returns false.
     *
     * @return true if the sound is long, false otherwise.
     */
    bool IsLong() const { return mIsLong; }// Declaration of IsLong() getter function

    /**
     * @brief Gets the file path of the sound.
     *
     * This function returns the value of the private member variable mFilePath.
     * The file path is the location of the sound file in the system.
     *
     * @return The file path of the sound.
     */
    const std::wstring& GetFilePath() const; // Declaration of getFilePath() function


};

#endif //PROJECT1_GAMELIB_SOUND_H
