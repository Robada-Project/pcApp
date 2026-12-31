#include <PwmMotorControl.h>
#include <wx/stattext.h>
#include <robadaLib/RobadaLib.h>

PwmMotorControl::PwmMotorControl(wxWindow *parent, robada::MotorID motor)
    : wxPanel(parent), motor(motor)
{
    topLevel = new wxBoxSizer( wxVERTICAL );

    std::ostringstream labelText;
    labelText << robada::Motor::getMotorName(motor) << " PWM Power (Percent)";
    wxStaticText* label = new wxStaticText(this, wxID_ANY, labelText.str());
    topLevel->Add(label, 0, wxALL | wxALIGN_LEFT, 10);

    controlContainer = new wxPanel(this);

    controlSizer = new wxBoxSizer( wxHORIZONTAL );
    // content...
    slider = new wxSlider(controlContainer, wxID_ANY, 0, -MAX_VALUE, MAX_VALUE,
         wxDefaultPosition, wxDefaultSize, wxSL_AUTOTICKS|wxSL_HORIZONTAL|wxSL_MIN_MAX_LABELS|wxSL_BOTTOM);
    slider->SetTickFreq(MAX_VALUE/10);
    controlSizer->Add(slider, 1, wxALL | wxALIGN_CENTER, 10);
    spinbox = new wxSpinCtrl(controlContainer, wxID_ANY, "0", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS,
         -MAX_VALUE, MAX_VALUE, 0);
    controlSizer->Add(spinbox, 0, wxALL | wxALIGN_CENTER, 10);

    controlContainer->SetSizer(controlSizer);

    topLevel->Add(controlContainer, 1, wxALL | wxEXPAND, 10);

    SetSizer(topLevel);
    // setup events.

    slider->Bind(wxEVT_SLIDER, &PwmMotorControl::OnSlider, this);
    spinbox->Bind(wxEVT_SPINCTRL, &PwmMotorControl::OnSpinboxChanged, this);

}

void PwmMotorControl::Update()
{
    slider->Disable();
    spinbox->Disable();

    if(!robada::RobadaLib::getInstance().isRobadaConnected())
    {
        slider->SetValue(0);
        spinbox->SetValue(0);
        return;
    }

    // This should probably send an event from another thread after the robadalib calls are done, but this is only going to last
    // as long as events aren't implemented so I think blocking is okay.
    robada::Motor& m = robada::RobadaLib::getInstance().getRobada().getMotor(motor); 
    int value = static_cast<int>(m.getPwmSpeed().get()*MAX_VALUE);
    slider->SetValue(value);
    slider->Enable();
    spinbox->SetValue(value);
    spinbox->Enable();

}

void PwmMotorControl::OnSlider(wxCommandEvent& event)
{
    spinbox->SetValue(event.GetInt());
    SetMotor(event.GetInt());
}

void PwmMotorControl::OnSpinboxChanged(wxSpinEvent& event)
{
    slider->SetValue(event.GetPosition());
    SetMotor(event.GetPosition());
}

void PwmMotorControl::SetMotor(int value)
{
    robada::Motor& m = robada::RobadaLib::getInstance().getRobada().getMotor(motor); 
    float power = static_cast<float>(value)/static_cast<float>(MAX_VALUE); 
    m.setPwmSpeed(power).get(); // blocking on this is very important, for some reason. (Because multiple events are fired for the slider?)
}
