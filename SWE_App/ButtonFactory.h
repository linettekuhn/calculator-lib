#pragma once
#include <wx/wx.h>
#include "Utility.h"
class Window;

class ButtonFactory
{
private:
    wxWindow* pMainWindow;
    wxSizerFlags mDefaultFlags;
    
    wxButton* CreateButton(const int& id, const wxString& label);
    wxBoxSizer* CreateUnaryButtons();
    wxBoxSizer* CreateBinaryButtons();
    wxBoxSizer* CreateDigitButtons();
public:
    wxBoxSizer* CreateTextInput(wxTextCtrl* textCtrl);
    wxBoxSizer* CreateButtons();
    ButtonFactory(wxWindow* mainWindowPtr);
    ~ButtonFactory();
};

