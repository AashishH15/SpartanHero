/**
 * @file GameApp.h
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 *
 * Main application class of our game. Starts the whole app
 * and initializes miniaudio and wxWidgets.
 *
 */

#ifndef PROJECT1__GAMEAPP_H
#define PROJECT1__GAMEAPP_H

#include <wx/wx.h>
#include "miniaudio.h"

/**
 * The main application class for the game app.
 * This class is responsible for initializing the audio engine and cleaning it up when the application exits.
 */
class GameApp : public wxApp
{
private:

    /// The audio engine for miniaudio
    ma_engine mAudioEngine;

public:

    /**
     * Initialization function that is called when the application starts.
     * @return A boolean status code. If the function succeeds, the return value is true.
     */
    bool OnInit() override;
    /**
     * Cleanup function that is called when the application exits.
     * @return An integer status code. If the function succeeds, the return value is zero.
     */
    int OnExit() override;

};

#endif //PROJECT1__GAMEAPP_H
