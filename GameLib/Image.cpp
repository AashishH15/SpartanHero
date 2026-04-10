/**
 * @file Image.cpp
 * @author Shahaab Ali, Noah Austad, Eli Asmar, Aashish Harishchandre, Elijah Gleckler
 */

#include "pch.h"
#include "Image.h"

using namespace std;

/**
 * Constructor for the Image class
 * @param game Pointer to the Game object
 * @param filename The filename of the image
 * @param bmapWidth The width of the bitmap
 * @param bmapHeight The height of the bitmap
 * @param id The id of the image
 */
Image::Image(Game* game, const wstring& filename, double bmapWidth, double bmapHeight, wstring& id)
             : Item(game, filename, bmapWidth, bmapHeight)
{
    this->SetId(id);
}
