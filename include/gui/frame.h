#pragma once
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
#include <wx/joystick.h>
#include <wx/bookctrl.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <PwmPanel.h>



class MyFrame : public wxFrame
{
public:
    MyFrame();
 
private:
    PwmPanel* pwmPanel;
    void OnExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);

    void OnPageChanged(wxBookCtrlEvent& event);
    
};

