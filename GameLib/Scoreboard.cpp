/**
 * @file Scoreboard.cpp
 * @author Eli Asmar, Elijah Gleckler, Aashish Harishchandre, Noah Austad, Shahaab Ali
 */

#include "pch.h"
#include <wx/graphics.h>
#include <wx/xml/xml.h>
#include "Note.h"
#include "Scoreboard.h"
#include "Item.h"
#include "Game.h"

using namespace std;

/// Max Bonus possible
const int MaxBonus = 10;

/// Size to display "Get Ready" before the level begins
const int ReadySize = 20;

/// Y location to display "Get Ready" relative to the
/// vertical center of the scoreboard. The X value is
/// chosen that centers the text
const int ReadyY = -10;

/// Font size for the measure and beat indicator
const int BeatSize = 35;

/// Y location to display the measure and beat
/// relative to the vertical center of the scoreboard.
const int BeatsY = -25;

/// Font size to use to display the score
const int ScoreSize = 30;

/// Y location to display the score
/// relative to the vertical center of the scoreboard.
const int ScoreY = 15;


Scoreboard::Scoreboard(Game* game, const wstring& filename, double bmapWidth, double bmapHeight, wstring& id)
    : Item(game, filename, bmapWidth, bmapHeight)
{
    this->SetId(id);
    mCountdown = 0;

    // This should be set to true at construction!
    mIsLevelAboutToBegin = true;
}


void Scoreboard::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    Item::Draw(graphics);

    // Set font and color for the score text
    wxFont font(wxFontInfo(ScoreSize).Family(wxFONTFAMILY_SWISS).Style(wxFONTSTYLE_NORMAL).Weight(wxFONTWEIGHT_BOLD));
    graphics->SetFont(font, *wxBLACK);


    // Set font size
    font.SetPointSize(BeatSize);
    if(mIsLevelAboutToBegin)
    {
        wxFont font(ReadySize, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
        graphics->SetFont(font, *wxBLACK);
        wxString readyText = "Get Ready";
        double textWidth, textHeight;
        graphics->GetTextExtent(readyText, &textWidth, &textHeight);
        graphics->DrawText(readyText, GetX() - (textWidth/2), GetY() + ReadyY - (textHeight/2));
    }
    if(!mIsLevelAboutToBegin)
    {
        if(mCountdown > 0)
        {
            wxString countdownText = wxString::Format("%d", mCountdown);
            double countdownWidth, countdownHeight;
            graphics->GetTextExtent(countdownText, &countdownWidth, &countdownHeight);
            graphics->DrawText(countdownText, GetX() - (countdownWidth/2), GetY() + ReadyY - (countdownHeight/2));
        }
        else
        {
            // Prepare and draw the score text along with "1:1"
            wxString beatText = wxString::Format("%d:%d", mMeasure, mBeat);
            wxString scoreText = wxString::Format("%06d", mScore);

            double textWidth, textHeight;

            wxFont beatFont(BeatSize, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
            graphics->SetFont(beatFont, *wxBLACK);
            graphics->GetTextExtent(beatText, &textWidth, &textHeight);
            graphics->DrawText(beatText, GetX() - (textWidth/2), GetY() + BeatsY - (textHeight/2));

            wxFont scoreFont(ScoreSize, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
            graphics->SetFont(scoreFont, *wxBLACK);
            graphics->GetTextExtent(scoreText, &textWidth, &textHeight);
            graphics->DrawText(scoreText, GetX() - (textWidth/2), GetY() + ScoreY - (textHeight/2));
        }
    }
}

void Scoreboard::SetLevelAboutToBegin(bool isAboutToBegin)
{
    mIsLevelAboutToBegin = isAboutToBegin;
}


void Scoreboard::SetCountdown(int countdown)
{
    mCountdown = countdown;
}





void Scoreboard::DecreaseCountdown()
{
    if (mCountdown > 0)
    {
        mCountdown--;
    }
}



void Scoreboard::AcceptVisitor(ItemVisitor* visitor)
{
    // Implementation goes here
    // For instance, if there's nothing to do, you can leave it empty or log the visit.
    visitor->VisitScoreboard(this);
}

void Scoreboard::UpdateBeat(double absoluteBeat)
{
    int beatsPerMeasure = GetGame()->GetMusic()->GetBeatsPerMeasure();
    mMeasure = (int)((absoluteBeat / beatsPerMeasure));
    mBeat = ((int)(absoluteBeat) % beatsPerMeasure) + 1;
}



void Scoreboard::AddScoreBonus(Note* note, double currentBeat, bool autoPlayOn)
{
    double totalDuration = note->GetDuration();
    double durationHeld = note->GetHoldTime();
    double startBeat = note->GetAbsoluteBeat();

    if(currentBeat > startBeat + totalDuration)
    {
        if(durationHeld < totalDuration)
        {
            if(autoPlayOn)
            {
                mScore += 10;
            }
            else
            {
                mScore += MaxBonus * (durationHeld/totalDuration);
            }
            note->SetAddBonusFalse();
        }
    }
}

void Scoreboard::UpdateScore()
{
    mScore += 10;
}
