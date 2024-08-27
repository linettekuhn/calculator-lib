#pragma once
#include <wx/wx.h>
#include <wx/textctrl.h>
#include "Utility.h"
#include "ButtonFactory.h"
#include "CalculatorProcessor.h"

class Window : public wxFrame
{
private:
	wxBoxSizer* pMainSizer;
	wxTextCtrl* pCalculationInput;
	bool answerDisplayed = false;
	void OnButtonClick(wxCommandEvent& event);
public:
	Window();
	~Window();
	wxDECLARE_EVENT_TABLE();
};

