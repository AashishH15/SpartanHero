/**
 * @file Item.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * Abstract base class for any item that will be visible in our game
 */

#ifndef PROJECT1_GAMELIB_ITEM_H
#define PROJECT1_GAMELIB_ITEM_H

#include <wx/xml/xml.h>
#include <set>
#include "ItemVisitor.h"


/*
 * Forward declaration: indicate that Item is part of a Game,
 * but none of the Game's details are necessary. Item just needs
 * to know that there is a Game that it interacts with.
 */
class Game;

/**
 * @class Item
 * This class represents an item in the game.
 *
 * An item is any object that can be interacted with or observed within the game.
 * It has properties such as location, size, and image representation.
 * It also has behaviors such as drawing itself and accepting visitors.
 */
class Item
{
private:
    /// The Game this Item belongs to
    Game* mGame;

    /// The id of the item
    std::wstring mId;

    // Location in the game. All locations will default to 0,0!
    double mX = 0; ///< x-coordinate for center of item
    double mY = 0; ///< y-coordinate for center of item

    /// The underlying item image for reading and manipulation
    std::unique_ptr<wxImage> mItemImage;

    /// The bitmap we can use to draw this item
    std::unique_ptr<wxBitmap> mItemBitmap;

    double mItemBitmapWidth; ///< Width of the bitmap to draw in pixels
    double mItemBitmapHeight; ///< Height of the bitmap to draw in pixels


    /**
      * Behavior repeatedly called in the Update function,
      * where the set of keys being pressed determines special
      * behavior in some subclasses.
      *
      * @param keysBeingPressed std::set<char> of chars representing
      * all the keys being pressed at the moment the function is called
      */
    virtual void OnKeyDown(const std::set<char>& keysBeingPressed) {}



protected:

    /**
     * Item is an abstract base class. Only subclasses should be constructed.
     */
    Item(Game*, const std::wstring&, double bmapWidth , double bmapHeight);


public:

    virtual ~Item();


    /* Delete the default constructor, the copy constructor,
     * and the assignment operator. We don't want any defaults
     * doing shallow copies or inappropriate initializations
     * under the hood! No items without Games!
     */
    Item() = delete;
    Item(const Item&) = delete;
    void operator=(const Item&) = delete;


    virtual void SetLocation(double, double);

    virtual void Draw(std::shared_ptr<wxGraphicsContext> gc);

    // *Most* items load their <item> node similarly, so
    // this can be only virtual. Some Items will implement uniquely.
    virtual void XmlLoadItem(wxXmlNode *node);


    /**
     * Handle updates for animation
     * @param elapsed The time since the last update
     */
    virtual void Update(double elapsed) {}


    /**
     * Get the x-coordinate for center of item
     * @return the x-coordinate for center of item
     */
    double GetX() const { return mX; }


    /**
     * Get the y-coordinate for center of item
     * @return the y-coordinate for center of item
     */
    double GetY() const { return mY; }



    /**
     * Get the pointer to the Game object
     * @return Pointer to Game object
     */
    Game* GetGame() { return mGame; }


    /**
     * Get the width of the Item's bitmap
     * @return The width of the bitmap in pixels
     */
    double GetWidth() { return mItemBitmapWidth; }


    /**
     * Get the height of the Item's bitmap
     * @return The height of the bitmap in pixels
     */
    double GetHeight() { return mItemBitmapHeight; }


    /**
     * Accept a visitor
     * Pure virtual. Subclasses must implement.
      * @param visitor The visitor we accept
      */
    virtual void AcceptVisitor(ItemVisitor* visitor) = 0;

    /**
     * Set the id of the item
     * @param id The new id for the item
     */
    void SetId(std::wstring id);

    /**
     * In case any items (Notes...) need to be re-scaled on the go
     * @param width new width to set to
     * @param height new height to set to
     */
    void SetSize(double width, double height) { mItemBitmapWidth = width; mItemBitmapHeight = height; }

    /**
     * Get the id of the item
     * @return The id of the item
     */
    std::wstring GetId() const;

};

#endif //PROJECT1_GAMELIB_ITEM_H
