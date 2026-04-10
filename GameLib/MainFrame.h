/**
 * @file MainFrame.h
 * @author Eli Asmar, Noah Austad, Elijah Gleckler, Aashish Harishchandre, Shahaab Ali
 *
 *
 */

#ifndef GAME_MAINFRAME_H
#define GAME_MAINFRAME_H

#include <wx/wx.h>
#include "miniaudio.h"
#include "GameView.h"

/**
 * The top-level (main) frame of the application
 */
class MainFrame : public wxFrame
{

public:

    /**
     * @brief Initializes the MainFrame window.
     * @param audioEngine Pointer to the audio engine.
     */
    void Initialize(ma_engine* audioEngine);


private:

    /**
     * @brief Handles the exit event.
     * @param event The event data.
     */
    void OnExit(wxCommandEvent& event);

    /**
     * @brief The game view instance.
     *
     * This variable is responsible for managing the game view.
     * Add more details here about what the game view instance does and any side effects it might have.
     */
    GameView* mGameView = nullptr;


};

#endif //GAME_MAINFRAME_H
