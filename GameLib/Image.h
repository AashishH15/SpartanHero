/**
 * @file Image.h
 * @author Shahaab Ali, Noah Austad, Eli Asmar, Aashish Harishchandre, Elijah Gleckler
 *
 * Contains image information
 */

#ifndef PROJECT1_GAMELIB_IMAGE_H
#define PROJECT1_GAMELIB_IMAGE_H

#include "Item.h"

/**
 * Contains image information
 */
class Image : public Item
{
private:

public:
    Image(Game* game, const std::wstring& filename, double bmapWidth, double bmapHeight, std::wstring& id);
    /**
     * This function is used to accept a visitor for the Image object.
     * @param visitor The visitor object that is visiting this Image object.
     */
    void AcceptVisitor(ItemVisitor* visitor) override {}

};

#endif //PROJECT1_GAMELIB_IMAGE_H
