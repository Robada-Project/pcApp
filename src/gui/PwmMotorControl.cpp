#include <PwmMotorControl.h>

PwmMotorControl::PwmMotorControl(wxWindow *parent, robada::MotorID motor)
    : wxPanel(parent), motor(motor), value(0)
{
    sizer = new wxBoxSizer( wxHORIZONTAL );
    

    // content...
    slider = new wxSlider(this, wxID_ANY, value, -MAX_VALUE, MAX_VALUE,
         wxDefaultPosition, wxDefaultSize, wxSL_AUTOTICKS|wxSL_HORIZONTAL|wxSL_MIN_MAX_LABELS|wxSL_BOTTOM);
    slider->SetTickFreq(MAX_VALUE/10);
    sizer->Add(slider, 1, wxALL | wxALIGN_CENTER, 10);
    spinbox = new wxSpinCtrl(this, wxID_ANY, "0", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS,
         -MAX_VALUE, MAX_VALUE, value);
    sizer->Add(spinbox, 0, wxALL | wxALIGN_CENTER, 10);

    this->SetSizer(sizer);

    
    // setup events.
    //button->Bind(wxEVT_BUTTON, &PwmPanel::OnClick, this);
}

void PwmMotorControl::Update()
{
    // implement
}