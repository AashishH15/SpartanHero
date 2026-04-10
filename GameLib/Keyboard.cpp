/**
 * @file Keyboard.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "Keyboard.h"

using namespace std;

/**
* Prints all the keys currently being played
 * for debugging
*/
void Keyboard::PrintKeys()
{
    for(auto key : mPressedKeys)
    {
        cout << key << ',';
    }
    cout << endl;
}