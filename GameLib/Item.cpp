/**
 * @file Item.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include <wx/graphics.h>
#include "Item.h"
#include "Game.h"

// include Game.h after Item.h because Item.h has a forward
// reference to Game.h, and we don't want a redefinition error

using namespace std;

/**
 * Constructor for the Item class
 * @param game Pointer to the Game object
 * @param filename The filename of the item
 * @param bmapWidth The width of the bitmap
 * @param bmapHeight The height of the bitmap
 */
Item::Item(Game* game, const std::wstring& filename, double bmapWidth, double bmapHeight) : mGame(game), mItemBitmapWidth(bmapWidth), mItemBitmapHeight(bmapHeight)
{
    // Set up the image
    mItemImage = make_unique<wxImage>(filename, wxBITMAP_TYPE_ANY);
    mItemBitmap = make_unique<wxBitmap>(*mItemImage);
}




/**
 * Destructor
 */
Item::~Item()
{

}




/**
 * Set the item location
 * @param x X location in pixels
 * @param y Y location in pixels
 */
void Item::SetLocation(double x, double y) { mX = x; mY = y; }




/**
 * Draw this item
 * @param gc Shared pointer to the wxGraphicsContext to draw on
 */
void Item::Draw(shared_ptr<wxGraphicsContext> gc)
{

    // We specify the heights manually
    double wid = mItemBitmapWidth;
    double hit = mItemBitmapHeight;

    gc->DrawBitmap(*mItemBitmap,
                   int(GetX() - wid / 2),
                   int(GetY() - hit / 2),
                   mItemBitmapWidth,
                   mItemBitmapHeight);



}




/**
 * Load the attributes for an item from its 'item' node.
 * This function only loads the x and y position of the Item.
 * Subclasses must override to load the rest of the data.
 *
 *
 * @param node The Xml node we are loading the item from
 *
 * IMPORTANT: This function assumes its argument is a node from 'items'!
 *
 */
void Item::XmlLoadItem(wxXmlNode *node)
{

    wstring positionString;
    positionString = node->GetAttribute(L"p", L"0,0").ToStdWstring();

    // Split it up
    int indexOfComma = positionString.find(L",");
    double xPos = stoi(positionString.substr(0, indexOfComma));
    double yPos = stoi(positionString.substr(1 + indexOfComma));

    // Set the position
    mX = xPos;
    mY = yPos;

}




void Item::SetId(wstring id)
{
    mId = id;
}




wstring Item::GetId() const
{
    return mId;
}


