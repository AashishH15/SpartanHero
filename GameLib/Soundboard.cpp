/**
 * @file Soundboard.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include <memory>
#include <wx/graphics.h>
#include "Soundboard.h"
#include "Item.h"



using namespace std;

/**
 * @param game Pointer to the Game that this Soundboard is a part of
 * @param bgImgFilename The filename of the background image
 * @param coverImgFilename The filename of the cover image
 * @param itemBmapWidth The width of the bitmap
 * @param itemBmapHeight The height of the bitmap
 * @param topWidth The width of the top
 * @param sizeBeats The size of the beats
 */
Soundboard::Soundboard(Game *game, const std::wstring& bgImgFilename,
                       const std::wstring& coverImgFilename,
                       double itemBmapWidth, double itemBmapHeight,
                       int topWidth, int sizeBeats) : Item(game, bgImgFilename, itemBmapWidth, itemBmapHeight)
{

    // Set up the cover image and bitmap
    mCoverImage = make_unique<wxImage>(coverImgFilename, wxBITMAP_TYPE_ANY);
    mCoverBitmap = make_unique<wxBitmap>(*mCoverImage);

    // Initialize all this stuff
    mCoverBitmapWidth = mCoverBitmap->GetWidth();
    mCoverBitmapHeight = mCoverBitmap->GetHeight();
    mTopWidth = topWidth;
    mSizeBeats = sizeBeats;

}



/**
 * Tell the Soundboard to Draw itself
 * @param gc Device context to draw on
 */
void Soundboard::Draw(std::shared_ptr<wxGraphicsContext> gc)
{

    // First just draw the soundboard background
    Item::Draw(gc);


    // Draw all the Tracks correctly!!!
    for (auto& track : mTracks)
    {
        track->Draw(gc);
    }


    // Draw the cover... what is the x,y pos??
    // It looks like the png is formatted to draw cleanly
    // on top of the background with the same X, Y!

    int coverX = this->GetX() - GetWidth() / 2;
    int coverY = this->GetY() - GetHeight() / 2;

    gc->DrawBitmap(*mCoverBitmap, coverX, coverY, this->GetWidth(), this->GetHeight());



}








/**
 * Loads the information from the 'soundboard' 'item' node
 * into this instance of Soundboard. Also constructs all the
 * Tracks that belong to this Soundboard.
 *
 * @param node 'soundboard' 'item' node from the config file
 */
void Soundboard::XmlLoadItem(wxXmlNode *node)
{
    // First get the location
    Item::XmlLoadItem(node);

    // We only want to do this if we have the correct node...
    if (node->GetName() == L"sound-board")
    {

        // Now the rest of the information is the node's children
        // They are all track nodes, so we should construct the tracks
        // and add them to the Soundboard.

        auto child = node->GetChildren();

        // This loop syntax is truly strange... using Dr. Owen's code...
        for(; child; child = child->GetNext())
        {

            // Get this first child node
            auto name = child->GetName();


            // Make sure it's a track
            if(name == L"track")
            {

                // Attributes we need from this <track> node
                int trackNum;
                wstring keyImageFilename = L"images/";
                wstring keySizeString; // we'll separate it after we extract it
                wstring keyName; // like A, S, D, R, etc.

                // Yoink the attributes from the node
                child->GetAttribute(L"track", L"0").ToInt(&trackNum);
                keyImageFilename += child->GetAttribute(L"key-image", L"NO IMAGE FOUND").ToStdWstring();
                keySizeString = child->GetAttribute(L"key-size", L"0,0").ToStdWstring();
                keyName = child->GetAttribute(L"key", L"0,0").ToStdWstring();

                // Split up the keySizeString into a width and height
                int indexOfComma = keySizeString.find(L",");
                int keyWidth = stoi(keySizeString.substr(0, indexOfComma));
                int keyHeight = stoi(keySizeString.substr(1 + indexOfComma));

                // Also, this!


                // Now construct the track ...
                auto track = make_shared<Track>(this, keyImageFilename, keyWidth,
                                                     keyHeight, trackNum, keyName[0]);

                // ... and add it to the list of tracks
                mTracks.push_back(std::move(track));

                // All using smart pointers so nothing falls out of scope
                // and gets destroyed...

            }

        }

    }

}

