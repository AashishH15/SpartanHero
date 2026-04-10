/**
 * @file Sound.cpp
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "Sound.h"

using namespace std;

/**
 * Constructor
 * @param audioEngine miniaudio engine to play the sound
 * @param audioFile audio file to load
 * @param volume volume of the sound
 * @param isLong is the sound a long sound?
 */
Sound::Sound(ma_engine* audioEngine, const wxString& audioFile, float volume = 1.0f, bool isLong = false) : mFilePath(audioFile), mIsLong(isLong)
{
    if (audioEngine != nullptr)
    {
        auto result = ma_sound_init_from_file(audioEngine, audioFile, 0, NULL, NULL, &mSound);
        if (result != MA_SUCCESS)
        {
            wxString msg;
            msg.Printf(L"Unable to load audio file %s - %d", audioFile, result);
            wxMessageBox(msg, wxT("miniaudio failure"), wxICON_ERROR);
        }
        else
        {
            mLoaded = true;
            ma_sound_set_volume(&mSound, volume);
        }
    }
}




/**
 * Destructor
 */
Sound::~Sound()
{
    if(mLoaded)
    {
        if(ma_sound_is_playing(&mSound))
        {
            ma_sound_stop(&mSound);
        }

        ma_sound_uninit(&mSound);
    }
}



/**
 * Play the sound
 */
void Sound::PlaySound()
{
    if(mLoaded)
    {
        if(!ma_sound_is_playing(&mSound))
        {
            // Always rewind to the beginning before playing
            ma_sound_seek_to_pcm_frame(&mSound, 0);

            // And play the sound!
            ma_sound_start(&mSound);
        }
    }
}



/**
 * Stop playing the sound
 */
void Sound::PlayEnd()
{
    if(mLoaded)
    {
        // If the sound is already playing, stop it first
        if(ma_sound_is_playing(&mSound))
        {
            ma_sound_stop(&mSound);
        }
    }
}


const std::wstring& Sound::GetFilePath() const
{
    return mFilePath;
}