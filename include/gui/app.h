#pragma once
// For compilers that support precompilation, includes "wx/wx.h".
#include <wx/wxprec.h>
 
#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif

// This just defines the app itself. the examples had this all in one header,
// and this is pretty short for a header so maybe I should've done the same?

class MyApp : public wxApp
{
public:
    virtual bool OnInit();
};

// This defines the equivalent of main() for the current platform.
wxIMPLEMENT_APP(MyApp);
