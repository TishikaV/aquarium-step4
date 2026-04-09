/**
 * @file MainFrame.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "MainFrame.h"
#include "LeftView.h"
#include "AquariumView.h"
#include "ids.h"

void MainFrame::Initialize()
{
    Create(nullptr, wxID_ANY, L"Aquarium",
           wxDefaultPosition, wxSize(1000, 800));

    auto menuBar = new wxMenuBar();

    auto fileMenu = new wxMenu();
    auto helpMenu = new wxMenu();
    auto fishMenu = new wxMenu();
    auto decorMenu = new wxMenu();

    fileMenu->Append(wxID_OPEN, "Open &File...\tCtrl-F", L"Open aquarium file...");
    fileMenu->Append(wxID_SAVEAS, "Save &As...\tCtrl-S", L"Save aquarium as...");
    fileMenu->Append(wxID_EXIT, "E&xit\tAlt-X", "Quit this program");
    helpMenu->Append(wxID_ABOUT, "&About\tF1", "Show about dialog");

    fishMenu->Append(IDM_ADDFISHBETA, L"&Beta Fish", L"Add a Beta Fish");
    fishMenu->Append(IDM_ADDFISHNEMO, L"&Nemo", L"Add a Nemo Fish");
    fishMenu->Append(IDM_ADDFISHBUBBLES, L"&Bubbles", L"Add a Bubbles Fish");

    decorMenu->Append(IDM_ADDDECORCASTLE, L"&Castle", L"Add a Castle");

    menuBar->Append(fileMenu, L"&File");
    menuBar->Append(fishMenu, L"&Add Fish");
    menuBar->Append(decorMenu, L"&Add Decor");
    menuBar->Append(helpMenu, L"&Help");

    SetMenuBar(menuBar);

    CreateStatusBar(1, wxSTB_SIZEGRIP, wxID_ANY);

    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnExit, this, wxID_EXIT);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnAbout, this, wxID_ABOUT);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnAddFishBetaFish, this, IDM_ADDFISHBETA);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnAddFishNemo, this, IDM_ADDFISHNEMO);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnAddFishBubbles, this, IDM_ADDFISHBUBBLES);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnAddDecorCastle, this, IDM_ADDDECORCASTLE);

    auto sizer = new wxBoxSizer(wxVERTICAL);

    auto aquariumView = new AquariumView();
    aquariumView->Initialize(this);
    sizer->Add(aquariumView, 1, wxEXPAND);
    mAquariumView = aquariumView;

    SetSizer(sizer);
    Layout();
}

/**
 * Exit menu option handler
 * @param event
 */
void MainFrame::OnExit(wxCommandEvent& event)
{
    Close(true);
}

/**
 * About menu option handler
 * @param event
 */
void MainFrame::OnAbout(wxCommandEvent& event)
{
    wxMessageBox(L"Welcome to the Aquarium!",
                 L"About Aquarium",
                 wxOK,
                 this);
}

void MainFrame::OnAddFishBetaFish(wxCommandEvent& event)
{
    if (mAquariumView != nullptr)
    {
        mAquariumView->AddFishBeta();
    }
}

void MainFrame::OnAddFishNemo(wxCommandEvent& event)
{
    if (mAquariumView != nullptr)
    {
        mAquariumView->AddFishNemo();
    }
}

void MainFrame::OnAddFishBubbles(wxCommandEvent& event)
{
    if (mAquariumView != nullptr)
    {
        mAquariumView->AddFishBubbles();
    }
}

void MainFrame::OnAddDecorCastle(wxCommandEvent& event)
{
    if (mAquariumView != nullptr)
    {
        mAquariumView->AddDecorCastle();
    }
}
