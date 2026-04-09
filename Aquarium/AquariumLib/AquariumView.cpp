/**
 * @file AquariumView.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "AquariumView.h"
#include "FishBeta.h"
#include "FishNemo.h"
#include "FishBubbles.h"
#include "DecorCastle.h"
#include "ids.h"
#include <wx/dcbuffer.h>
#include <wx/filedlg.h>

using namespace std;

/// Frame duration in milliseconds
const int FrameDuration = 30;

void AquariumView::Initialize(wxFrame* parent)
{
    Create(parent, wxID_ANY);

    SetBackgroundStyle(wxBG_STYLE_PAINT);

    Bind(wxEVT_PAINT, &AquariumView::OnPaint, this);

    Bind(wxEVT_LEFT_DOWN, &AquariumView::OnLeftDown, this);
    Bind(wxEVT_LEFT_UP, &AquariumView::OnLeftUp, this);
    Bind(wxEVT_MOTION, &AquariumView::OnMouseMove, this);

    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnFileSaveAs, this, wxID_SAVEAS);
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED, &AquariumView::OnFileOpen, this, wxID_OPEN);

    mTimer.SetOwner(this);
    mTimer.Start(FrameDuration);

    Bind(wxEVT_TIMER, &AquariumView::OnTimer, this);

    mStopWatch.Start();
}

void AquariumView::OnPaint(wxPaintEvent& event)
{
    // Compute elapsed time
    auto newTime = mStopWatch.Time();
    auto elapsed = (double)(newTime - mTime) * 0.001;
    mTime = newTime;

    mAquarium.Update(elapsed);

    wxAutoBufferedPaintDC dc(this);

    wxBrush background(*wxWHITE);
    dc.SetBackground(background);
    dc.Clear();

    mAquarium.OnDraw(&dc);
}

void AquariumView::AddFishBeta()
{
    auto fish = make_shared<FishBeta>(&mAquarium);
    mAquarium.Add(fish);
    Refresh();
    Update();
}

void AquariumView::AddFishNemo()
{
    auto fish = make_shared<FishNemo>(&mAquarium);
    mAquarium.Add(fish);
    Refresh();
    Update();
}

void AquariumView::AddFishBubbles()
{
    auto fish = make_shared<FishBubbles>(&mAquarium);
    mAquarium.Add(fish);
    Refresh();
    Update();
}

void AquariumView::AddDecorCastle()
{
    auto decor = make_shared<DecorCastle>(&mAquarium);
    mAquarium.Add(decor);
    Refresh();
    Update();
}

void AquariumView::OnLeftDown(wxMouseEvent &event)
{
    mGrabbedItem = mAquarium.HitTest(event.GetX(), event.GetY());
    if (mGrabbedItem != nullptr)
    {
        mAquarium.MoveToFront(mGrabbedItem);
    }
}

void AquariumView::OnLeftUp(wxMouseEvent &event)
{
    OnMouseMove(event);
}

void AquariumView::OnMouseMove(wxMouseEvent &event)
{
    if (mGrabbedItem != nullptr)
    {
        if (event.LeftIsDown())
        {
            mGrabbedItem->SetLocation(event.GetX(), event.GetY());
        }
        else
        {
            mGrabbedItem = nullptr;
        }

        Refresh();
    }
}

void AquariumView::OnFileSaveAs(wxCommandEvent& event)
{
    wxFileDialog saveFileDialog(this, L"Save Aquarium file", L"", L"",
            L"Aquarium Files (*.aqua)|*.aqua", wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    if (saveFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    auto filename = saveFileDialog.GetPath();
    mAquarium.Save(filename);
}

void AquariumView::OnFileOpen(wxCommandEvent& event)
{
    wxFileDialog loadFileDialog(this, L"Load Aquarium file", L"", L"",
            L"Aquarium Files (*.aqua)|*.aqua", wxFD_OPEN);
    if (loadFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    auto filename = loadFileDialog.GetPath();
    mAquarium.Load(filename);
    Refresh();
}

void AquariumView::OnTimer(wxTimerEvent& event)
{
    Refresh();
}
