/**
 * @file Track.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * The little track that the Notes will fall down
 * during gameplay.
 */

#ifndef PROJECT1_GAMELIB_TRACK_H
#define PROJECT1_GAMELIB_TRACK_H

#include <vector>
#include "Note.h"

/*
 * Forward declaration:
 * Track needs to know it interacts with a soundboard,
 * but nothing about the soundboard for the time being.
 */
class Soundboard;

/**
 * The track that the Notes will fall down.
 * Keeps "track' (haha) of all the Notes that will
 * be played on it during the game.
 */
class Track
{
private:

    /// Track should know the Soundboard it is part of
    Soundboard* mSoundboard;

    /// All the notes that will play on this Track during the level
    std::vector<Note*> mNotes;

    /// The number of the track, drawn left-to-right
    int mTrackNum;

    /// The image file for the key
    std::unique_ptr<wxImage> mKeyImage;

    /// The bitmap we can use to draw this cover
    std::unique_ptr<wxBitmap> mKeyBitmap;

    // For drawing:
    double mKeyBitmapWidth; ///< Maximum width of the Key bitmap in pixels
    double mKeyBitmapHeight; ///< Maximum height of the Key bitmap in pixels

    /// The key associated with this track, a char
    char mKey;



public:

    // No default construction!!!
    Track() = delete;

    /**
     * @brief Constructs a new Track object.
     * @param sb The Soundboard object associated with the Track.
     * @param keyImgFilename The filename of the image associated with the key.
     * @param bmapWidth The width of the bitmap.
     * @param bmapHeight The height of the bitmap.
     * @param trackNum The number of the track.
     * @param keyName The name of the key.
     */
    Track(Soundboard* sb,
          const std::wstring& keyImgFilename,
          double bmapWidth, double bmapHeight, int trackNum,
          char keyName);


    /**
     * Return the list of Notes for this track
     * @return pointer to vector of all the Notes
     */
    std::vector<Note*>* GetNotes() { return &mNotes; }

    void Draw(std::shared_ptr<wxGraphicsContext> gc);


    /**
     * In case anyone needs to know the track number...
     * (a LevelLoader searching for a Note's home)
     * @return mTrackNum
     */
     int GetTrackNum() const { return mTrackNum; }


     /**
      * If someone needs to know what key is associated with this track...
      * @return the key code char of this track
      */
     char GetKeyCode() { return mKey; }

};

#endif //PROJECT1_GAMELIB_TRACK_H
