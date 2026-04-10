/**
 * @file Meter.cpp
 * @author Eli Asmar, Noah Austad, Elijah Gleckler, Aashish Harishchandre, Shahaab Ali
 */
#include "pch.h"
#include <wx/xml/xml.h>
#include <wx/graphics.h>
#include "Meter.h"
#include "Item.h"
#include "Game.h"



using namespace std;


const wxString GoodImageFilepath = L"images/IMG_7798.jpeg"; ///< Filepath to image displayed while performance is bad
const wxString BadImageFilepath = L"images/IMG_7794.jpeg"; ///< Filepath to mage displayed while performance is good

// Our "combo" image will be displayed as a square
const int ComboImageWidth = 150; ///< width of combo image in virtual pixels
const int ComboImageHeight = 150; ///< height of image in virtual pixels



/**
 * Maximum rotation of the needle in the meter
 */
const double MaxNeedleRotation = 0.9;
/**
 * Offset for the Y position of the needle pivot in the meter
 */
const double NeedlePivotYOffset = 0.80;


/// Performance threshold for good combo image, above this will display good image
const double GoodPerformanceThreshold = 0.95;

/// Performance threshold for bad combo image, below this will display bad image
const double BadPerformanceThreshold = 0.05;


/**
 * Constructor for Meter
 * @param game Game this meter belongs to
 * @param filename Filepath for background image
 * @param bmapWidth height of background bitmap in virtual pixels
 * @param bmapHeight height of bitmap in virtual pixels
 * @param id Item id for levelloader
 * @param needleFilename Filepath for needle image
 * @param coverFilename Filepath for cover image
 */
Meter::Meter(Game* game, const wstring& filename, double bmapWidth, double bmapHeight, wstring& id,
             const wstring& needleFilename, const wstring& coverFilename) : Item(game, filename, bmapWidth, bmapHeight)
{
    this->SetId(id);

    // Set up background image
    mBackgroundFilename = make_unique<wxImage>(filename, wxBITMAP_TYPE_ANY);
    mBackgroundImage = make_unique<wxBitmap>(*mBackgroundFilename);

    // Set up needle image
    mNeedleFilename = make_unique<wxImage>(needleFilename, wxBITMAP_TYPE_ANY);
    mNeedleImage = make_unique<wxBitmap>(*mNeedleFilename);

    // Set up needle image
    mCoverFilename = make_unique<wxImage>(coverFilename, wxBITMAP_TYPE_ANY);
    mCoverImage = make_unique<wxBitmap>(*mCoverFilename);

    // Make sure this gets reset!
    mPerformance = 0;

    // Set up the combo images
    wxImage goodImage = wxImage(GoodImageFilepath, wxBITMAP_TYPE_ANY);
    wxImage badImage = wxImage(BadImageFilepath, wxBITMAP_TYPE_ANY);

    mGoodImageBitmap = wxBitmap(goodImage);
    mBadImageBitmap = wxBitmap(badImage);

}


/**
 * Draw the meter!
 * @param graphics graphics context to draw on
 */
void Meter::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    // Calculate the center position
    double centerX = GetX();
    double centerY = GetY();

    // Draw the background image centered at the meter's location
    graphics->DrawBitmap(*mBackgroundImage, centerX - GetWidth() / 2, centerY - GetHeight() / 2, GetWidth(), GetHeight());

    // Calculate needle rotation based on performance
    double needleRotation = CalculateNeedleRotation();

    int wid = GetWidth();
    int hit = GetHeight();
    int needlePivotY = (int)(hit * NeedlePivotYOffset);

    graphics->PushState();
    graphics->Translate(centerX, centerY + needlePivotY - hit/2);
    graphics->Rotate(needleRotation);
    graphics->DrawBitmap(*mNeedleImage,
                         -wid/2,
                         -needlePivotY,
                         wid, hit);


    // Restore the state of the graphics context
    graphics->PopState();

    // Draw the cover image centered at the meter's location
    graphics->DrawBitmap(*mCoverImage, centerX - GetWidth() / 2, centerY - GetHeight() / 2, GetWidth(), GetHeight());



    if (GetGame()->GetLevelStatus())
    {
        DrawImageMessage(graphics);
    }



}



/**
 * Update the meter performance measure
 * @param notesPassed notes passed in the game so far
 * @param notesHit notes the player has hit so far
 */
void Meter::UpdatePerformance(int notesPassed, int notesHit)
{

    cout << "notesPassed: " << notesPassed << " notesHit: " << notesHit << " performance: " << mPerformance << endl;
    // No divide by 0 undefined behavior!
    if (notesPassed == 0)
    {
        mPerformance = 1.0;
    }
    else
    {
        double doubleNotesHit = notesHit;
        double doubleNotesPassed = notesPassed;

        mPerformance = doubleNotesHit / doubleNotesPassed;
    }


}


/**
 * Override of item update, updates meter for animation
 * @param elapsed
 */
void Meter::Update(double elapsed)
{
    int notesPassed = GetGame()->GetNotesPassed();
    int notesHit = GetGame()->GetNotesHit();
    UpdatePerformance(notesPassed, notesHit);

}



/**
 * Calculate the needle rotation
 * @return Updated needle rotation
 */
double Meter::CalculateNeedleRotation() const
{
    return -1 * MaxNeedleRotation + (2 * MaxNeedleRotation * mPerformance);
}



/**
 * Draw the "combo" image when the player's performance falls in a certain range
 * @param gc Graphics context to draw the combo on
 */
void Meter::DrawImageMessage(std::shared_ptr<wxGraphicsContext> gc)
{

    // Predefined size and position by constants, adjusted to move up
    double xPos = this->GetX() - (ComboImageWidth / 2.0); // Center the image horizontally
    double yPos = this->GetY() - ComboImageHeight - 80; // Move up by image height + 80 units

    if (mPerformance >= GoodPerformanceThreshold)
    {
        gc->DrawBitmap(mGoodImageBitmap, xPos, yPos, ComboImageWidth, ComboImageHeight);
    }
    else if (mPerformance < BadPerformanceThreshold )
    {
        gc->DrawBitmap(mBadImageBitmap, xPos, yPos, ComboImageWidth, ComboImageHeight);
    }


}
