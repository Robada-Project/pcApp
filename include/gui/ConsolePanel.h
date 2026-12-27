#pragma once
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <iostream>
#include <sstream>
#include <memory>
#include <robadaCLI/Engine.h>
#include <wx/textctrl.h>
#include <wx/panel.h>
#include <wx/textctrl.h>
#include <wx/joystick.h>

wxDECLARE_EVENT(EVT_CLI_COMMAND_FINISHED, wxCommandEvent);
wxDECLARE_EVENT(EVT_CLI_CLEAR, wxCommandEvent);

// The main UI element in pcApp currently. Has a console that interacts with robada.
// There's a few deficiencies when compared to the console version, though.

// For one, if there is output during the execution of the command, you won't see it in the pcApp until the command finishes.
// This is only really evident with the "test thread" command at the moment. On console you can see the ... being printed. Not so on this.
// That's because I realized that the std::ostream wxTextCtrl provides isn't thread safe, so I made an intermediate std::osstream that dumps its
// contents when the command finishes. This is not ideal, obviously. I only spent the minimal effort to get this gui working, here. I'd like to put 
// some more time to do this properly though.

// Another issue is modifying the text. I tried to make it imposisble to delete text that's already been typed, but you still can if you insert some text
// in the middle of the output and then delete some. Not great. It's a bit janky.

// Oh, and also on windows it's super flickery when text is being printed? Not sure what's up with that. didn't have time to investigate.

// Also, it occcurs to me I should explain how threading is working here, because it's kind of silly.
// Robadalib runs on a sperate thread. the GUI thread, in normal operation, should be able to make requests and 
// (although this bit isn't really implemented) tie the completion of those requests to wxWidgets events and buzz off and do other stuff while it's waiting.
// However, the CLI doesn't need to do anything else, so it always just blocks waiting on those requests, meaning whenever we 
// run a request, we have to do so asyncronously because it's going to block. so we do that and tie the completion of running a cli command to an event instead.
// At present it makes it seem silly that we're bothering with running the requests on a seperate thread in the first place, but once the pcApp becomes
// more fully featured, it'd just be a quirk of running the console in it. I think this makes sense even if it seems pretty silly as it stands.

class ConsolePanel: public wxPanel
{
private:
    wxFrame* mainWindow;
    wxTextCtrl* textCtrl;
    std::unique_ptr<robadaCLI::Engine> cliEngine;
    std::unique_ptr<std::istringstream> input;
    std::unique_ptr<std::ostringstream> output;

    std::string textCtrlContents;
    wxTextPos userStartPosition;

public:
    ConsolePanel(wxWindow* parent, wxFrame* mainWindow);
    ~ConsolePanel();
private:
    void OnTextChanged(wxCommandEvent& event);
    void OnUserInput(wxCommandEvent& event);
    void OnCommandFinished(wxCommandEvent& event);
    void OnCommandClear(wxCommandEvent& event);
    

};