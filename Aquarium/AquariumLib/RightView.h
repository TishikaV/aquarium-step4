/**
* @file RightView.h
 * @author Tishika
 */

#ifndef AQUARIUMLIB_RIGHTVIEW_H
#define AQUARIUMLIB_RIGHTVIEW_H

#include <wx/window.h>
#include "Aquarium.h"

/**
 * Right-side view where the aquarium is displayed
 */
class RightView : public wxWindow
{
private:
    /// An object that describes our aquarium
    Aquarium mAquarium;

    /// Paint event handler
    void OnPaint(wxPaintEvent& event);

public:
    /// Initialize the view
    void Initialize(wxFrame* parent);
};

#endif // AQUARIUMLIB_RIGHTVIEW_H
