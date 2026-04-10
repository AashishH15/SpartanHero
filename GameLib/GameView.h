/**
 * @file GameView.h
 * @author Aashish Harishchandre, Elijah Gleckler, Noah Austad, Eli Asmar, Shahaab Ali
 * View class for our game
 */

#ifndef PROJECT1_GAMEVIEW_H
#define PROJECT1_GAMEVIEW_H

#include "Game.h"
#include "Sound.h"
#include "GameState.h"



/**
 * View class for our game
 */
class GameView : public wxWindow
{
private:
    /// An object that describes our game
    Game mGame;

    /// The timer that allows for animation
    wxTimer mTimer;

    /// Stopwatch used to measure elapsed time
    wxStopWatch mStopWatch;


    /// The last stopwatch time
    long mTime = 0;

    /**
     * Flag to determine whether to show the "Level Begin" message
     */
    bool mShowLevelBeginMessage = false;
    /**
     * Timer for controlling the display duration of the "Level Begin" message
     */
    wxTimer mLevelBeginMessageTimer;

    //wxTimer mCountdownTimer;

    /**
     * Timer event handler for countdown timer
     * @param event Timer event
     */
    void OnCountdown(wxTimerEvent& event);

    void OnPaint(wxPaintEvent &event);
    void OnTimer(wxTimerEvent &event);
    void OnLoadLevelZero(wxCommandEvent &event);
    void OnLoadLevelOne(wxCommandEvent &event);
    void OnLoadLevelTwo(wxCommandEvent &event);
    void OnLoadLevelThree(wxCommandEvent &event);
    void OnKeyDown(wxKeyEvent &event);
    void OnKeyUp(wxKeyEvent &event);


    void LoadLevel(int levelNum);


    void StartLevelSequence(int currentlevel);


    /**
     * Draws the "Level Begin" message with the level name
     * @param gc Graphics context to draw the message on
     */
    void DrawLevelBeginMessage(std::shared_ptr<wxGraphicsContext> gc);


    /**
     * Draws the "Level Complete" message
     * @param gc Graphics context to draw the message on
     */
    void DrawLevelCompleteMessage(std::shared_ptr<wxGraphicsContext> gc);


    int mCurrentLevel = 0; ///< The level number we are on
    double mLevelTime = 0; ///< Time since the level has started in seconds
    double mLevelEndTime = 0; ///< Time since the level has ended in seconds
    GameState mGameState = GameState::Starting; ///< State of the game enum


    /**
     * Draws the "Level Begin" message with the level name
     * @param levelName The name of the level
     * @param gc Graphics context to draw the message on
     */
    void DrawLevelBeginMessage(std::wstring levelName, std::shared_ptr<wxGraphicsContext> gc);
    void LevelTransition();
    void SwitchAutoplay(wxCommandEvent &event);

    void UpdateTime();


public:
    void Initialize(wxFrame *parent);
    void InitializeLevelOne();

    /**
     * @brief Stops the game view.
     *
     * This function is responsible for stopping the game view.
     * Add more details here about what stopping the game view entails and any side effects it might have.
     */
    void Stop() {mTimer.Stop();}

    /**
    * Constructor
    * @param audioEngine audio engine for our game to load sounds
    */
    GameView(ma_engine* audioEngine) : mGame(audioEngine) {}
};


#endif //PROJECT1_GAMEVIEW_H
