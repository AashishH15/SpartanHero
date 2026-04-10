/**
 * @file LongSoundVisitor.cpp
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "LongSoundVisitor.h"


void LongSoundVisitor::VisitSound(const std::wstring& name, const std::wstring& audioFilePath, bool isLong) {
    mLongMap[name] = isLong;
}

bool LongSoundVisitor::IsSoundLong(const std::wstring& soundName) const {
    auto it = mLongMap.find(soundName);
    if (it != mLongMap.end()) {
        return it->second;
    }
    return false; // Return false if sound not found
}