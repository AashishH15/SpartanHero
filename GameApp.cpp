/**
 * @file GameApp.cpp
 * @author Noah Austad, Elijah Gleckler, Aashish Harishchandre, Eli Asmar, Shahaab Ali
 */


#include "pch.h"
#include <MainFrame.h>
#include "GameApp.h"
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

/**
 * Initialize the application.
 * @return bool describing success of the initialization
 */
bool GameApp::OnInit()
{

    if (!wxApp::OnInit())
        return false;

    // HOLY Cow
    wxInitAllImageHandlers();

    // Initialize the audio engine
    auto result = ma_engine_init(NULL, &mAudioEngine);

    // Create root frame object
    auto frame = new MainFrame();
    frame->Initialize(&mAudioEngine);
    frame->Show(true);


    if (result != MA_SUCCESS)
    {
        wxString msg;
        msg.Printf(L"Unable to initialize miniaudio engine - %d", result);
        wxMessageBox( msg, wxT("miniaudio failure"), wxICON_ERROR);
        return false;
    }

    return true;
}

/**
 * Handling behavior for exit, making sure to disable
 * the audio engine.
 * @return Hm not sure exactly what this means actually.
 */
int GameApp::OnExit()
{
    ma_engine_uninit(&mAudioEngine);
    return wxAppBase::OnExit();
}