/**
 * @file SoundboardGetterVisitor.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "SoundboardGetterVisitor.h"

using namespace std;



/**
 * Visits a Soundboard object and stores it.
 * @param sb The Soundboard object to visit.
 */
void SoundboardGetterVisitor::VisitSoundboard(Soundboard* sb)
{
    // Easy as that...
    mSoundboard = sb;
}