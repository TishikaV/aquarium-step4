/**
* @file MainFrame.h
 * @author Tishika Vashisth
 *
 * The top-level frame for the application
 */

#ifndef TISHIKAVASHISTHLIB_MAINFRAME_H
#define TISHIKAVASHISTHLIB_MAINFRAME_H

#include <wx/frame.h>

class AquariumView;

class MainFrame : public wxFrame
{
public:
    void Initialize();

private:
    void OnExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);
    void OnAddFishBetaFish(wxCommandEvent& event);
    void OnAddFishNemo(wxCommandEvent& event);
    void OnAddFishBubbles(wxCommandEvent& event);
    void OnAddDecorCastle(wxCommandEvent& event);

    AquariumView* mAquariumView = nullptr;
};

#endif // TISHIKAVASHISTHLIB_MAINFRAME_H
