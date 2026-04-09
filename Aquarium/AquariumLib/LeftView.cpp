/**
 * @file LeftView.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "LeftView.h"

void LeftView::Initialize(wxFrame* parent)
{
    Create(parent, wxID_ANY);
    SetBackgroundColour(wxColour(24, 69, 59)); // MSU Green
}
