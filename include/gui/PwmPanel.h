#pragma once
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
 
#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <robadaLib/Robada.h>
#include <PwmMotorControl.h>

// Yeah, you can tell this is still essentially an overgrown hello world program, can't you.
// this is just a button you can click, basically. 

class PwmPanel :public wxPanel
{
private:
    wxBoxSizer* sizer;
    PwmMotorControl* motorControls[ROBADA_MOTOR_COUNT];
public:
    PwmPanel(wxWindow* parent);
    void Update();
private:

};