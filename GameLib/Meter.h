/**
 * @file Meter.h
 * @author Eli Asmar, Noah Austad, Elijah Gleckler, Aashish Harishchandre, Shahaab Ali
 *
 * Meter that keeps track of player performance!
 */

#ifndef METER_H
#define METER_H

#include "Item.h"

/**
 * @class Meter
 * This class represents a meter that shows the performance of the player.
 *
 * The performance is a value between 0 and 1. The meter has a needle that moves to show the performance.
 */
class Meter : public Item
{
public:


    Meter(Game* game, const std::wstring& filename, double bmapWidth, double bmapHeight,
          std::wstring& id, const std::wstring& needleFilename, const std::wstring& coverFilename);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;
    void UpdatePerformance(int notesHit, int notesPassed);  // performance is a value between 0 and 1


    /**
     * Accept a visitor, but do nothing
     * @param visitor Visitor to accept
     */
    void AcceptVisitor(ItemVisitor* visitor) override {}

    void Update(double elapsed) override;

private:


    /// Performance of the player in percentage of notes hit out of notes that shoudl've been hit
    double mPerformance = 0;


    std::unique_ptr<wxImage> mBackgroundFilename; ///< Filepath for background image
    std::unique_ptr<wxBitmap> mBackgroundImage; ///< Image for background

    std::unique_ptr<wxImage> mNeedleFilename; ///< Filepath for background image
    std::unique_ptr<wxBitmap> mNeedleImage; ///< Image for needle

    std::unique_ptr<wxImage> mCoverFilename; ///< Filepath for cover image
    std::unique_ptr<wxBitmap> mCoverImage; ///< Image for needle


    wxBitmap mGoodImageBitmap; ///< Bitmap of image displayed while performance is good
    wxBitmap mBadImageBitmap; ///< Bitmap of image displayed while performance is bad

    wxPoint mPosition; ///< Position of the meter as an x,y point in screen pixels

    double CalculateNeedleRotation() const;

    void DrawImageMessage(std::shared_ptr<wxGraphicsContext> gc);



};

#endif //METER_H

