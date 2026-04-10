/**
 * @file Music.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * This class represents the "score" of the level music, sort of.
 *
 * It has all the information for the background music
 */

#ifndef PROJECT1_GAMELIB_MUSIC_H
#define PROJECT1_GAMELIB_MUSIC_H

#include "Sound.h"

/**
 * Class to represent the background music of the Level
 */
class Music
{
private:

    /// the tempo of the Music
    double mBeatsPerMinute;

    /// the number of beats in one measure
    int mBeatsPerMeasure;

    /// the total number of measures
    int mMeasures;

    /// the total passed time
    double mTime = -4;

    /// the Sound for the backing track music
    std::unique_ptr<Sound> mBackingTrack;

    /// Is the backing track playing? Don't want to play it twice
    bool mBackingTrackPlaying = false;

public:

    // We can't be initializing a Music class
    // with a default pointer to Sound...
    Music() = delete;

    /**
     * Constructor
     * @param beatsPerMinute Tempo of this music
     * @param beatsPerMeasure Number of beats in each measure of music
     * @param measures Total number of measures of this music
     * @param backingTrack Backing track sound to be played
     */
    Music(double beatsPerMinute, double beatsPerMeasure, int measures, std::unique_ptr<Sound> backingTrack)
    : mBeatsPerMinute(beatsPerMinute), mBeatsPerMeasure(beatsPerMeasure), mMeasures(measures), mBackingTrack(std::move(backingTrack)) {}

    void PlayBackingTrack();
    void StopBackingTrack();


    /**
     * Getter so objects with a Music pointer can do some
     * helpful calculations
     * @return mBeatsPerMeasure of the backing track
     */
    int GetBeatsPerMeasure() { return mBeatsPerMeasure; }

    double GetAbsoluteBeat(double elapsed);



    /**
     * Getter for measures
     * @return mMeasures
     */
     int GetMeasures() const { return mMeasures; }

    /**
     * Reset time when a new level begins
     */
    void ResetTime() { mTime = 0; }


};

#endif //PROJECT1_GAMELIB_MUSIC_H
