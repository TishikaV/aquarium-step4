/**
 * @file ControlPanelView.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "ControlPanelView.h"

void ControlPanelView::Initialize(wxFrame* parent)
{
    Create(parent, wxID_ANY);
    SetBackgroundColour(wxColour(20, 70, 60)); // dark green
}
