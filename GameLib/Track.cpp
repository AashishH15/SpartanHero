/**
 * @file Track.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include <wx/graphics.h>
#include "Track.h"
#include "Soundboard.h"
#include "Game.h"

// include Game.h after Item.h because Item.h has a forward
// reference to Game.h, and we don't want a redefinition error


using namespace std;


/// Width of the track line. The line is
/// drawn a wxBLACK.
const int TrackLineWidth = 5;

/// Width of the long duration lines. These
/// lines are drawn as wxRED
const int LongDurationLineWidth = 12;

/// Default pen for an empty track
/// @return wxPen object with wxColour(0,0,0) and TrackLineWidth
const wxPen TrackPen(wxColour(0,0,0), TrackLineWidth);

/// The maximum number of tracks
const int MaxTracks = 10;

/// What is the border of the left and right
/// of the tracks? This is the percentage of
/// the space to the left of the first track line
/// and to the right of the last track line
const double Border = 0.075;

/// Top clearance so we don't draw past the cover
/// as a fraction of the soundboard height. This
/// is where the pucks come in
const double TopClearance = 0.1;

/// Percentage down on the soundboard to the keys
/// This is where the pucks go under the key and
/// disappear.
const double KeyRow = 0.85;


/**
 * @brief Constructs a new Track object.
 *
 * @param keyImgFilename filepath to key image
 * @param keyImgFilename
 * @param bmapWidth maximum width of bitmap we'll draw
 * @param bmapHeight maximum height of bitmap we'll draw
 * @param trackNum Track number
 * @param keyName Name of the key this track should be assigned to (e.g. A,S,D,R, etc.)
 */
Track::Track(Soundboard* sb,
            const wstring& keyImgFilname,
            double bmapWidth, double bmapHeight, int trackNum,
            char keyName)
{
    // Set up the image and bitmap
    mKeyImage = make_unique<wxImage>(keyImgFilname, wxBITMAP_TYPE_ANY);
    mKeyBitmap = make_unique<wxBitmap>(*mKeyImage);

    // Initialize the others
    mKeyBitmapWidth = bmapWidth;
    mKeyBitmapHeight = bmapHeight;
    mTrackNum = trackNum;

    // Set the key press thing using the keyName param:
    mKey = keyName;


    // Set.. yeah
    mSoundboard = sb;

}



/**
 * Draw this track.
 * What is the track number?
 * That will matter in the drawing.
 *
 * @param gc wxGraphics context to draw on
 */
void Track::Draw(shared_ptr<wxGraphicsContext> gc)
{
    // Useful local variables
    double topWidth = mSoundboard->GetTopWidth();
    double bottomWidth = mSoundboard->GetWidth();
    double height = mSoundboard->GetHeight();

    // KeyRowDistance is the distance from the center of the soundboard to the key row
    const double KeyRowDistance = (KeyRow - 0.5);

    // Calculate the foreshortening factor - they mentioned this in the tracks, so I assumed we needed it
    // I think it's the ratio of the top width to the bottom width
    double foreshorteningFactor = topWidth / (KeyRow * bottomWidth);

    // Calculate the y position of the track
    // This is the distance from the center of the soundboard to the key row times the height of the soundboard
    double PositionY = KeyRowDistance * height;

    // TrackDistance is the position of the track relative to the center of the soundboard.
    // It's the track number minus half the maximum number of tracks, minus 0.5 (to center it)
    double TrackDistance = (mTrackNum - MaxTracks/2) - 0.5;

    // trackWidthBottom is the x position of the track, slightly more complicated than PositionY
    // It's the center position times the bottom width times the border percentage
    double trackWidthBottom = TrackDistance * bottomWidth * (1 - 2 * Border) / MaxTracks;

    // Calculate the starting point of the track 
    // This is just the x position of the track plus the x position of the soundboard
    double topX = mSoundboard->GetX() + trackWidthBottom;

    // Same thing but for the y position
    double topY = mSoundboard->GetY() + PositionY;

    // Calculate the end point of the track
    // This is the same as the start point, it's taking the x position of the soundboard
    // and adding the x position of the track
    // the fore shortening factor is topWidth / (KeyRow * bottomWidth) which is the same as topWidth / bottomWidth
    // which is similar to what we were doing before with before (this wasn't working properly):
    // double trackWidthTop = (topWidth * (1.0 - 2 * Border)) / MaxTracks;
    // double trackWidthBottom = (bottomWidth * (1.0 - 2 * Border)) / MaxTracks;
    double bottomX = mSoundboard->GetX() + trackWidthBottom * (foreshorteningFactor + Border/2);
    double bottomY = topY - height * KeyRow + mKeyBitmapHeight;

    // Now draw the line with the TrackPen
    gc->SetPen(TrackPen);
    gc->StrokeLine(topX, topY, bottomX, bottomY);

    // Iterate over notes and draw them (Noah)
    auto it = mNotes.begin();
    while (it != mNotes.end())
    {
        auto& puck = *it;

        double musicBeat = puck->GetGame()->GetAbsoluteBeat();
        double noteBeat = puck->GetAbsoluteBeat();

        // Calculate the position of the note
        int soundBoardSizeBeats = mSoundboard->GetSizeBeats();
        double lengthDownTrackPercentage = (musicBeat - noteBeat + soundBoardSizeBeats) / soundBoardSizeBeats;
        double notePositionX = bottomX + (topX - bottomX) * lengthDownTrackPercentage;
        double notePositionY = bottomY + (topY - bottomY) * lengthDownTrackPercentage;

        // Set the note's location for animation
        puck->SetLocation(notePositionX, notePositionY);

        // Set the note's size... foreshortening or whatnot
        double maxWidth = puck->GetMaxBmapWidth();
        double maxheight = puck->GetMaxBmapHeight();

        double adjustedWidth = maxWidth * (lengthDownTrackPercentage + 1) * foreshorteningFactor;
        double adjustedHeight = maxheight * (lengthDownTrackPercentage + 1) * foreshorteningFactor;

        puck->SetSize(adjustedWidth, adjustedHeight);

        // Check if the note is long
        if (puck->GetSound() && puck->GetSound()->IsLong())
        {
            // Calculate the endpoint of the red line based on the note's duration (tolerance)
            double redLineStartX = notePositionX - (topX - bottomX) * (puck->GetDuration() / soundBoardSizeBeats);
            double redLineStartY = notePositionY - (topY - bottomY) * (puck->GetDuration() / soundBoardSizeBeats);
            double redLineEndX = notePositionX;
            double redLineEndY = notePositionY;

            // Make sure the red line shrinks into the bottom key
            if (puck->GetY() > topY)
            {
                redLineEndY = topY;
                redLineEndX = topX;
            }

            // Make sure the red line grows out of the cover!
            if (redLineStartY < bottomY)
            {
                redLineStartY = bottomY;
                redLineStartX = bottomX;
            }


            // Draw the red line
            gc->SetPen(wxPen(wxColour(255, 0, 0), LongDurationLineWidth)); // Red pen with specified width

            if (puck->GetY() > bottomY)
            {
                gc->StrokeLine(redLineStartX, redLineStartY, redLineEndX, redLineEndY);
            }
        }



        // Don't draw the notes if their time has passed!!
        if (musicBeat < noteBeat + puck->GetDuration())
        {


            // Don't draw the puck after it reaches the end of the track1
            if (puck->GetY() < topY)
            {
                puck->Draw(gc);
            }


            ++it; // Move iterator to the next note
        }
        else
        {
            // Remove note from its track
            it = mNotes.erase(it);
        }
    }

    // Finally, draw the key image on top at the bottom coordinates
    gc->DrawBitmap(*mKeyBitmap, int(topX - mKeyBitmapWidth / 2), int(topY - mKeyBitmapHeight / 2), mKeyBitmapWidth, mKeyBitmapHeight);


}