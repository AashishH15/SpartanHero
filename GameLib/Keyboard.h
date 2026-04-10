/**
 * @file Keyboard.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * Sole purpose is to keep track of which keys are being pressed
 */

#ifndef PROJECT1_GAMELIB_KEYBOARD_H
#define PROJECT1_GAMELIB_KEYBOARD_H

#include <unordered_set>

/**
 * Knows what keys are being pressed and nothing else
 */
class Keyboard
{
private:
    /// Set of all keys being pressed
    std::unordered_set<char> mPressedKeys;

public:

    // Will be default constructed

    /**
     * @brief Get the set of all keys being pressed
     *
     * @return std::unordered_set<char>& The set of all keys being pressed
     */
    std::unordered_set<char>& GetPressedKeys() { return mPressedKeys; }


    /**
     * @brief Adds a key to the keyboard
     *
     * @param keyCode The key to add
     */
    void AddKey(char keyCode) { mPressedKeys.insert(keyCode); }


    /**
     * @brief Removes a key from the keyboard
     *
     * @param keyCode The key to remove
     */
    void RemoveKey(char keyCode) { mPressedKeys.erase(keyCode); }

    void PrintKeys();

};

#endif //PROJECT1_GAMELIB_KEYBOARD_H


