/**
* @file RightView.cpp
 * @author Tishika
 */

#include "pch.h"
#include "RightView.h"
#include <wx/dcbuffer.h>

void RightView::Initialize(wxFrame* parent)
{
    Create(parent, wxID_ANY);

    // Required for wxAutoBufferedPaintDC
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    Bind(wxEVT_PAINT, &RightView::OnPaint, this);
}

void RightView::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);

    // Clear background
    wxBrush background(*wxWHITE);
    dc.SetBackground(background);
    dc.Clear();

    // Let the Aquarium draw itself
    mAquarium.OnDraw(&dc);
}
