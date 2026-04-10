/**
 * @file LongSoundVisitor.h
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 *
 *
 */

#ifndef PROJECT1_GAMELIB_LONGSOUNDVISITOR_H
#define PROJECT1_GAMELIB_LONGSOUNDVISITOR_H

#include "SoundVisitor.h"

/**
 * Visitor to determine if a sound is long
 */
class LongSoundVisitor : public SoundVisitor
{
private:

    /// @brief A map storing the sound names and their corresponding 'long' status.
    std::unordered_map<std::wstring, bool> mLongMap;

public:

    /**
     * @brief Visits a sound object.
     * @param name The name of the sound.
     * @param audioFilePath The file path of the audio file.
     * @param isLong A boolean indicating whether the sound is long.
     */
    virtual void VisitSound(const std::wstring& name, const std::wstring& audioFilePath, bool isLong) override;

    /**
     * @brief Checks if a sound is long.
     * @param soundName The name of the sound.
     * @return A boolean indicating whether the sound is long.
     */
    bool IsSoundLong(const std::wstring& soundName) const;

};

#endif //PROJECT1_GAMELIB_LONGSOUNDVISITOR_H
