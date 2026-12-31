#include <PwmPanel.h>

PwmPanel::PwmPanel(wxWindow *parent): wxPanel(parent)
{
    sizer = new wxBoxSizer( wxVERTICAL );

    // content...
  
    motorControls[0] = new PwmMotorControl(this, robada::MotorID::BASE);
    motorControls[1] = new PwmMotorControl(this, robada::MotorID::SHOULDER);

    for(int i = 0; i<ROBADA_MOTOR_COUNT; i++)
    {
        sizer->Add(motorControls[i], 0, wxALL | wxEXPAND, 10);
    }

    sizer->AddStretchSpacer(); // Adding stretch spacers to the top and bottom should vertically center the children in the sizer?

    this->SetSizer(sizer);

    
    // setup events.
    //button->Bind(wxEVT_BUTTON, &PwmPanel::OnClick, this);
}

void PwmPanel::Update()
{
    for(int i = 0; i<ROBADA_MOTOR_COUNT; i++)
    {
        motorControls[i]->Update();
    }
}