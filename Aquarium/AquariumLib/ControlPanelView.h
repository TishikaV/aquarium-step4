/**
 * @file ControlPanelView.h
 * @author Tishika Vashisth
 *
 *
 */

#ifndef AQUARIUMLIB_CONTROLPANELVIEW_H
#define AQUARIUMLIB_CONTROLPANELVIEW_H

#include <wx/window.h>

/**
 * View class for the left control panel
 */
class ControlPanelView : public wxWindow
{
public:
    void Initialize(wxFrame* parent);
};

#endif
