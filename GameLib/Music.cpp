/**
 * @file Music.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "Music.h"



/**
* Play the sound of this Note
*/
void Music::PlayBackingTrack()
{
    if (!mBackingTrackPlaying)
    {
        // Gotta be sure...
        if (mBackingTrack != nullptr)
        {
            mBackingTrack->PlaySound();
            mBackingTrackPlaying = true;
        }
    }

}


/**
 * Stop the backing track!
 * At the end of the level?
 */
void Music::StopBackingTrack()
{
    if (mBackingTrackPlaying)
    {
        // Gotta be sure...
        if(mBackingTrack != nullptr)
        {
            mBackingTrack->PlayEnd();
            mBackingTrackPlaying = false;
        }
    }

}

/**
 * Calculate absolute beat location
 * @param elapsed the time that has elapsed
 * @return absoluteBeat The current beat location within the Music
 */
double Music::GetAbsoluteBeat(double elapsed)
{
    mTime += elapsed;
    return (mTime/60.0)*mBeatsPerMinute;
}
