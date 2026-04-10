/**
 * @file GameView.cpp
 * @author Aashish Harishchandre, Elijah Gleckler, Noah Austad, Eli Asmar, Shahaab Ali
 */

#include "pch.h"
#include <wx/dcbuffer.h>
#include <wx/graphics.h>
#include "GameView.h"
#include "LevelLoader.h"
#include "ids.h"
#include <wx/math.h>


using namespace std;

/// Frame duration in milliseconds
const int FrameDuration = 30;


// Constants for drawing level begin message:
/// Level notices duration in millisseconds
const double LevelNoticeDuration = 2.0;

/// Size of notices displayed on screen in virtual pixels
const int NoticeSize = 100;

/// Color to draw the level notices
const auto LevelNoticeColor = wxColour(192, 252, 207);



/**
 * Initialize the game view class.
 *
 * @param parent The parent window for this class
 */
void GameView::Initialize(wxFrame* parent)
{


    Create(parent, wxID_ANY,
           wxDefaultPosition, wxDefaultSize,
           wxFULL_REPAINT_ON_RESIZE);
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    Bind(wxEVT_PAINT, &GameView::OnPaint, this);

    // Bind the Key presses
    Bind(wxEVT_KEY_DOWN, &GameView::OnKeyDown, this);
    Bind(wxEVT_KEY_UP, &GameView::OnKeyUp, this);

    // Binding functions to menu options using IDs goes here
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &GameView::OnLoadLevelZero, this, IDM_Leve0);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &GameView::OnLoadLevelOne, this, IDM_Leve1);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &GameView::OnLoadLevelTwo, this, IDM_Level2);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &GameView::OnLoadLevelThree, this, IDM_Leve3);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &GameView::SwitchAutoplay, this, IDM_Auto);



    // Starts timer to initiate refresh every FrameDuration
    mTimer.SetOwner(this);
    mTimer.Start(FrameDuration);
    mLevelBeginMessageTimer.SetOwner(this);
    Bind(wxEVT_TIMER, &GameView::OnTimer, this);
    mStopWatch.Start();



}


/**
 * Updates the game based on the stopwatch time
 */
void GameView::UpdateTime()
{
    // Compute the time that has elapsed
    // since the last call to OnPaint.
    auto newTime = mStopWatch.Time();
    auto elapsed = (double)(newTime - mTime) * 0.001;
    mTime = newTime;

    // If the game has stopped, increment level end time
    // We know the level has ended because the LevelTime
    // is greater than 0.

    mLevelTime += elapsed;
    //cout << mLevelTime << endl;

    // Update every Item in the Game to make sure everything
    // is animated properly
    mGame.Update(elapsed);

    // This is so messed up...
    if (mGameState == GameState::LevelCompleted)
    {
        mLevelEndTime += elapsed;
    }


}





/**
 * Paint event, draws the window.
 *
 * @param event Paint event object
 */
void GameView::OnPaint(wxPaintEvent& event)
{


    // Yeah
    UpdateTime();


    // dear lord...
    if (mLevelEndTime >= LevelNoticeDuration)
    {
        mLevelEndTime = 0;
        LevelTransition();

    }

    // Create a double-buffered display context
    wxAutoBufferedPaintDC dc(this);


    // Clear the image to black
    wxBrush background(*wxBLACK);
    dc.SetBackground(background);
    dc.Clear();


    // Create a graphics context
    auto gc =
        std::shared_ptr<wxGraphicsContext>(wxGraphicsContext::Create(dc));


    // Tell the game class to draw
    wxRect rect = GetRect();
    mGame.OnDraw(gc, rect.GetWidth(), rect.GetHeight());


    // Do we need to draw the level message?
    if (mGameState == GameState::Starting)
    {
        DrawLevelBeginMessage(gc);
    }

    // Do we need to draw the end level message
    if (mGameState == GameState::LevelCompleted)
    {
        DrawLevelCompleteMessage(gc);
    }


    // Now check the Game object to set mGameState
    if (!mGame.GetLevelStatus() && mGameState == GameState::Playing)
    {
        // The game must be ending!
        mGameState = GameState::LevelCompleted;
    }



}





/**
 * Timer event handler
 * @param event Timer event
 */
void GameView::OnTimer(wxTimerEvent& event)
{

    // Start the level on the LevelNotice duration has passed!
    if (mGameState == GameState::Starting && mLevelTime >= LevelNoticeDuration)
    {
        mGameState = GameState::Playing;
        mGame.StartLevel();
    }

    // We need to call this every time the function runs.
    Refresh();

}




/**
 * Runs the start sequence for a level
 * @param currentLevel The current level number
 */
void GameView::StartLevelSequence(int currentLevel)
{
    // Essential to rest the game level
    mGameState = GameState::Starting;
    mGame.GetMusic()->ResetTime();
    mGame.StopLevel();
    mLevelTime = 0;
    mCurrentLevel = currentLevel;
}


/**
 * Runs the transition between levels
 */
void GameView::LevelTransition()
{
    // Go to the next level, numerically!?!?!
    LoadLevel(mCurrentLevel + 1);
}


/**
 * Loads and starts a level
 * @param levelNum number level to load
 */
void GameView::LoadLevel(int levelNum)
{
    LevelLoader level = LevelLoader(&mGame);
    const wstring filepath = L"./levels/level" + to_wstring(levelNum) + L".xml";
    level.LoadLevelFromXML(filepath);
    StartLevelSequence(levelNum);
    Refresh();
}



/**
 * Menu handler for loading level zero
 * @param event Mouse event
 */
void GameView::OnLoadLevelZero(wxCommandEvent& event)
{
    LoadLevel(0);
}



/**
 * Menu handler for loading level one
 * @param event Mouse event
 */
void GameView::OnLoadLevelOne(wxCommandEvent& event)
{
    LoadLevel(1);
}



/**
 * Initializes Level One so it loads to start
 *
 */
void GameView::InitializeLevelOne()
{
    LoadLevel(1);
}



/**
 * Menu handler for loading level two
 * @param event Mouse event
 */
void GameView::OnLoadLevelTwo(wxCommandEvent& event)
{
    LoadLevel(2);
}



/**
 * Menu handler for loading level three
 * @param event Mouse event
 */
void GameView::OnLoadLevelThree(wxCommandEvent& event)
{
    LoadLevel(3);
}


/**
 * Autoplay Handler
 * @param event Mouse event
 */
void GameView::SwitchAutoplay(wxCommandEvent& event)
{
    mGame.SetAutoplay();
}


/**
 * Handle a key press event
 * @param event Keypress event
 */
void GameView::OnKeyDown(wxKeyEvent& event)
{
    char keyCode = event.GetKeyCode();
    mGame.GetKeyboard()->AddKey(keyCode);

    // Update time for higher accuracy
    UpdateTime();

}



/**
 * Handle a key release event
 * @param event Key release event
 */
void GameView::OnKeyUp(wxKeyEvent& event)
{
    char keyCode = event.GetKeyCode();
    mGame.GetKeyboard()->RemoveKey(keyCode);
}




/**
 * Draws the "Level Begin" message
 */
void GameView::DrawLevelBeginMessage(std::shared_ptr<wxGraphicsContext> gc)
{

    // Get the size
    auto size = GetSize();

    // Determine the level text to display
    wxString levelText = wxString::Format("Level %d Begin!", mCurrentLevel);

    // Choose a font size and color for the message
    wxFont font(NoticeSize, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
    gc->SetFont(font, LevelNoticeColor);

    // Measure the text size
    double textWidth, textHeight, descent, externalLeading;
    gc->GetTextExtent(levelText, &textWidth, &textHeight, &descent, &externalLeading);

    // Calculate the position to center the text horizontally and vertically
    double xPos = (size.GetX() - textWidth) / 2;
    double yPos = (size.GetY() - textHeight) / 2;

    // Draw the centered text
    gc->DrawText(levelText, xPos, yPos);

}


/**
 * Draw the "Level Complete" message
 */
void GameView::DrawLevelCompleteMessage(shared_ptr<wxGraphicsContext> gc)
{
    // Get the size of the drawing area
    auto size = GetSize();

    // Text to display for level completion
    wxString levelText = "Level Complete!";

    // Choose a font size and color for the message
    wxFont font(NoticeSize, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
    gc->SetFont(font, LevelNoticeColor);

    // Measure the text size
    double textWidth, textHeight, descent, externalLeading;
    gc->GetTextExtent(levelText, &textWidth, &textHeight, &descent, &externalLeading);

    // Calculate the position to center the text horizontally and vertically
    double xPos = (size.GetWidth() - textWidth) / 2;
    double yPos = (size.GetHeight() - textHeight) / 2;

    // Draw the centered text
    gc->DrawText(levelText, xPos, yPos);
}
