#pragma once
#include <wx/wx.h>
#include <wx/textctrl.h>
#include <wx/tokenzr.h>
#include "Utility.h"

class Window : public wxFrame
{
private:
	wxBoxSizer* pMainSizer;
	wxTextCtrl* pCalculationInput;
	bool answerDisplayed = false;

	wxString Calculate(const wxString& equation);
	void InitializeButtons();

	void OnButtonClick(wxCommandEvent& event);

public:
	Window();
	~Window();
	wxDECLARE_EVENT_TABLE();
};

