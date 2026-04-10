/**
 * @file Soundboard.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * The main "stage" of the game where the notes
 * fall down the tracks and under the keys
 *
 * Knows how to draw itself
 */

#ifndef PROJECT1_GAMELIB_SOUNDBOARD_H
#define PROJECT1_GAMELIB_SOUNDBOARD_H


#include <vector>
#include "Item.h"
#include "Track.h"


/**
 * The "playing area" that holds all the tracks.
 * Has very little functionality itself, except for
 * returning the tracks and drawing itself (and all its tracks)
 * correctly.
 */
class Soundboard : public Item
{
private:

    /// Additional cover image for the Soundboard. Item stores the "background" image.
    std::unique_ptr<wxImage> mCoverImage;

    /// The bitmap we can use to draw this cover
    std::unique_ptr<wxBitmap> mCoverBitmap;

    /// All the Tracks for this Soundboard
    std::vector<std::shared_ptr<Track>> mTracks;

    double mCoverBitmapWidth; ///< Width of the bitmap to draw in pixels
    double mCoverBitmapHeight; ///< Height of the bitmap to draw in pixels

    /// Width (in VIRTUAL pixels) of the top/narrower part of the Soundboard
    double mTopWidth = 300;

    /// Size of the soundboard in beats
    int mSizeBeats;




public:

    // No default construction!!
    Soundboard() = delete;

    //Constructor:
    Soundboard(Game* game, const std::wstring&,
               const std::wstring&,
               double, double, int, int);


    /**
     * Get the tracks associated with this Soundboard
     * @return pointer to mTracks
     */
    std::vector<std::shared_ptr<Track>> GetTracks() const { return mTracks; }

    // needs to be drawn specially...
    void Draw(std::shared_ptr<wxGraphicsContext> gc) override;

    // the <soundboard> <item> node has a unique structure, so we need to override.
    void XmlLoadItem(wxXmlNode *node) override;



    /**
     * The tracks need to know the width of the top
     * @return mTopWidth
     */
     double GetTopWidth() const { return mTopWidth; }



    /**
    * Accept a visitor
    * @param visitor The visitor we accept
    */
    void AcceptVisitor(ItemVisitor* visitor) override { visitor->VisitSoundboard(this); }


    /**
     * Game needs to know the correct time to send notes, so...
     * @return mSizeBeats
     */
     int GetSizeBeats() { return mSizeBeats; }






};

#endif //PROJECT1_GAMELIB_SOUNDBOARD_H
