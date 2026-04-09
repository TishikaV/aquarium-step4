/**
* @file AquariumView.h
 * @author Tishika Vashisth
 *
 * View class for displaying the aquarium.
 */

#ifndef AQUARIUMLIB_AQUARIUMVIEW_H
#define AQUARIUMLIB_AQUARIUMVIEW_H

#include <wx/window.h>
#include <wx/timer.h>
#include <wx/stopwatch.h>
#include <memory>
#include "Aquarium.h"

/**
 * View class for our aquarium
 */
class AquariumView : public wxWindow {
private:
    /// An object that describes our aquarium
    Aquarium mAquarium;

    /// Any item we are currently dragging
    std::shared_ptr<Item> mGrabbedItem;

    /// The timer that allows for animation
    wxTimer mTimer;

    /// Stopwatch used to measure elapsed time
    wxStopWatch mStopWatch;

    /// The last stopwatch time
    long mTime = 0;

    void OnPaint(wxPaintEvent& event);

    void OnLeftDown(wxMouseEvent &event);
    void OnLeftUp(wxMouseEvent &event);
    void OnMouseMove(wxMouseEvent &event);

    void OnFileSaveAs(wxCommandEvent& event);
    void OnFileOpen(wxCommandEvent& event);

    void OnTimer(wxTimerEvent& event);

public:
    void Initialize(wxFrame* parent);

    void AddFishBeta();
    void AddFishNemo();
    void AddFishBubbles();
    void AddDecorCastle();
};

#endif // AQUARIUMLIB_AQUARIUMVIEW_H
