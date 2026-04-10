/**
 * @file TrackGetterVisitor.cpp
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include "TrackGetterVisitor.h"

#include "Soundboard.h"

using namespace std;

/**
 * @brief Visits a Soundboard object and stores it.
 * @param sb The Soundboard object to visit.
 */
void TrackGetterVisitor::VisitSoundboard(Soundboard* sb)
{
    vector<shared_ptr<Track>> tracks = sb->GetTracks();

    for (auto track : tracks)
    {
       mTracks.push_back(track);
    }

}
