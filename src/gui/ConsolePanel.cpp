#include "ConsolePanel.h" 
#include <future>  

wxDEFINE_EVENT(EVT_CLI_COMMAND_FINISHED, wxCommandEvent);
wxDEFINE_EVENT(EVT_CLI_CLEAR, wxCommandEvent);



ConsolePanel::ConsolePanel(wxWindow* parent, wxFrame* mainWindow): wxPanel(parent), mainWindow(mainWindow)
{
    auto sizer = new wxGridSizer(1);
    textCtrl = new wxTextCtrl(this, wxID_ANY, "", 
        wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_PROCESS_ENTER);

    sizer->Add(textCtrl, 1, wxALL | wxEXPAND);
    this->SetSizer(sizer);

    // setup CLI engine.
    input = std::make_unique<std::istringstream>();
    output = std::make_unique<std::ostringstream>();
    try
    {   
        cliEngine = std::make_unique<robadaCLI::Engine>(*input, *output, true);
        cliEngine->addCommand(nullptr, "clear")
            ->setDescription("Clears the CLI window.")
            ->setImplementation(
            [&](fcli::UserArgs args, std::ostream& out)->bool 
            { 
                // send a clear event. Can't directly clear the control because this is on a different thread.
                wxCommandEvent* event = new wxCommandEvent(EVT_CLI_CLEAR);
                QueueEvent(event);
                return true; 
            });

        cliEngine->initialize();
          
    }
    catch(const std::exception& e) 
    {   
        textCtrl->Clear();
        textCtrl->AppendText("Robada CLI failed to initialize. Reason below.\n");
        textCtrl->AppendText(e.what());
        textCtrl->SetEditable(false);
    }
   
    textCtrl->AppendText(output->str());
    output->str("");
    
    userStartPosition = textCtrl->GetLastPosition();
    textCtrlContents = textCtrl->GetValue();

    // bind events.
    textCtrl->Bind(wxEVT_TEXT_ENTER, &ConsolePanel::OnUserInput, this);
    textCtrl->Bind(wxEVT_TEXT, &ConsolePanel::OnTextChanged, this);
    Bind(EVT_CLI_COMMAND_FINISHED, &ConsolePanel::OnCommandFinished, this);
    Bind(EVT_CLI_CLEAR, &ConsolePanel::OnCommandClear, this);

}

ConsolePanel::~ConsolePanel()
{
    cliEngine->onExit();
}


void ConsolePanel::OnTextChanged(wxCommandEvent& event)
{
    // prevent the user from deleting text... this doesn't work very well.
    // Mainly because the user could insert characters in the middle of our output.
    // TODO: Figure out a better solution. Might involve extending wxTextCtrl.
    // Yeah, that way we could override various methods.
    if(textCtrl->GetLastPosition()<userStartPosition)
    {
        textCtrl->SetValue(textCtrlContents);
        textCtrl->SetInsertionPointEnd();
        textCtrl->DiscardEdits();
        return;
    }

}

void ConsolePanel::OnUserInput(wxCommandEvent& event)
{
    // set the input stream to get our user input.
    input->str(textCtrl->GetRange(userStartPosition, textCtrl->GetLastPosition()).ToStdString());
    input->seekg(0); // reset the position of the input as well.

    textCtrl->AppendText("\n"); // give a newline

    // Run the console command asyncronously.
    std::thread thread([&]()
    {
        int toReturn;
        try
        {
            toReturn = cliEngine->interpret();
        }
        catch(const std::exception& e)
        {
            // The way we're handling everything going wrong is rather... it's bad.
            // We use the output to transmit the error text, and have the toreturn value signal -1 as an error.
            // I'm not a fan of this.
            output->str("");
            *output << "Robada pcApp's CLI raised the following exception:\n"<< e.what() << "\npcApp cannot continue. Click OK to close the application.";
            toReturn = -1; // -1 means everything broke.
        }

        // send an event...
        wxCommandEvent* event = new wxCommandEvent(EVT_CLI_COMMAND_FINISHED);
        //event->SetEventObject(this);
 
        event->SetInt(toReturn); // set the int as the return value. Good enough, I suppose.
        QueueEvent(event);
    });
    thread.detach();

    // disable the console in the meantime, while we wait for the command to complete.
    // TODO: Also disable the notebook.
    textCtrl->Disable();
   

}


void ConsolePanel::OnCommandFinished(wxCommandEvent& event)
{



    if(event.GetInt() == -1)
    {
        // Okay, things are probably busted, then.
        (new wxMessageDialog(this, output->str(), "pcApp Ran into a Problem", wxICON_ERROR))->ShowModal();
        mainWindow->Close(true);
        return;
    }

    // append output.
    textCtrl->AppendText(output->str());
    output->str("");

    if(event.GetInt()==0)
    {
        // if cliEngine.interpret returns false, close the app.
        mainWindow->Close(true);
        return;
    }
  
    // update the last position the user can edit before re-enabling the cli text control.
    userStartPosition = textCtrl->GetLastPosition();
    textCtrlContents = textCtrl->GetValue();
    textCtrl->Enable();
    textCtrl->SetFocus(); // focus gets lost when the window is disabled. Put it back.
}

void ConsolePanel::OnCommandClear(wxCommandEvent& event)
{
    textCtrlContents = "";
    userStartPosition = 0;
    textCtrl->Clear();
}

