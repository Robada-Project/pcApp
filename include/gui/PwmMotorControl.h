#pragma once
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
 
#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <wx/spinctrl.h>
#include <wx/slider.h>
#include <robadaLib/Motor.h>

// Currently this class just assumes that robada's connected. It'll crash if it's not. 
class PwmMotorControl : public wxPanel
{
private:
    wxBoxSizer* topLevel;
    wxBoxSizer* controlSizer;
    wxPanel* controlContainer;

    wxSlider* slider;
    wxSpinCtrl* spinbox; 

    robada::MotorID motor; // the motor that we (nominally) control.
    
public:
    static const int MAX_VALUE = 100; // range of values is [-MAX_VALUE, MAX_VALUE]
    PwmMotorControl(wxWindow* parent, robada::MotorID motor);

    // sets value to current motor values.
    void Update();
private:
    void OnSlider(wxCommandEvent& event); // any time the slider value changes
    void OnSpinboxChanged(wxSpinEvent& event); 
    void SetMotor(int value);

};