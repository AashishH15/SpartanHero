/**
 * @file MainFrame.cpp
 * @author Eli Asmar, Aashish Harishchandre, Noah Austad, Elijah Gleckler, Shahaab Ali
 */

#include "pch.h"
#include "MainFrame.h"
#include "GameView.h"
#include "ids.h"

/**
 * Initialize the MainFrame window.
 */
void MainFrame::Initialize(ma_engine* audioEngine)
{
    Create(nullptr, wxID_ANY, L"Spartan Hero", wxDefaultPosition,  wxSize( 1000,800 ));


    auto sizer = new wxBoxSizer( wxVERTICAL );


    auto gameView = new GameView(audioEngine);
    gameView->Initialize(this);

    sizer->Add(gameView, 1, wxEXPAND | wxALL);
    SetSizer(sizer);
    Layout();
    auto menuBar = new wxMenuBar( );
    auto fileMenu = new wxMenu();
    auto levelMenu = new wxMenu();

    // We use CallAfter to ensure that the loading happens after the event loop starts.

    CallAfter([gameView](){
            gameView->InitializeLevelOne(); // Assuming LoadLevelOne is a public method of GameView.
        });


    menuBar->Append(fileMenu, L"&File" );
    menuBar->Append(levelMenu, L"&Level");
    levelMenu->Append(IDM_Leve0, "&Level 0", L"Load level 0");
    levelMenu->Append(IDM_Leve1, "&Level 1", L"Load level 1");
    levelMenu->Append(IDM_Level2, "&Level 2", L"Load level 2");
    levelMenu->Append(IDM_Leve3, "&Level 3", L"Load level 3");
    levelMenu->AppendSeparator();


    // Add "Auto Play" as a checkable item
    auto autoPlayMenuItem = levelMenu->Append(IDM_Auto, "&Auto Play", "Automatically play the level", wxITEM_CHECK);

    // Initially unchecked
    autoPlayMenuItem->Check(false);

    // levelMenu->Append(IDM_Auto, "&Auto Play", L"Automatically Play the Level");



    fileMenu->Append(wxID_EXIT, "E&xit\tAlt-X", "Quit this program");
    SetMenuBar( menuBar );
    CreateStatusBar( 1, wxSTB_SIZEGRIP, wxID_ANY );
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnExit, this, wxID_EXIT);

}


void MainFrame::OnExit(wxCommandEvent& event)
{
    mGameView->Stop();
    Destroy();
}

