/**
 * @file SoundVisitor.h
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 *
 *
 */

#ifndef PROJECT1_GAMELIB_SOUNDVISITOR_H
#define PROJECT1_GAMELIB_SOUNDVISITOR_H

/**
 * @class SoundVisitor
 * This class is a visitor that processes sound objects in the game.
 *
 * It provides a method to visit a sound object, which takes the name of the sound, the file path of the audio file, and a boolean indicating whether the sound is long.
 */
class SoundVisitor
{
private:

public:
    virtual ~SoundVisitor() {}

    /**
     * @brief Visits a Sound object and performs an operation.
     * @param name The name of the Sound object.
     * @param audioFilePath The file path of the audio file associated with the Sound object.
     * @param isLong A boolean indicating whether the sound is long or not.
     */
    virtual void VisitSound(const std::wstring& name, const std::wstring& audioFilePath, bool isLong) = 0;

};

#endif //PROJECT1_GAMELIB_SOUNDVISITOR_H
