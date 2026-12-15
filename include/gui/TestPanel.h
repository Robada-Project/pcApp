#pragma once
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
 
#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif

// Yeah, you can tell this is still essentially an overgrown hello world program, can't you.
// this is just a button you can click, basically. 

class TestPanel :public wxPanel
{
private:
    bool clicked;
    wxBoxSizer* sizer;
    wxStaticText* label;
    wxButton* button;

public:
    TestPanel(wxWindow* parent);

private:
    void OnClick(wxCommandEvent& event);
};