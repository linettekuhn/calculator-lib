#pragma once
#include <wx/wx.h>
#include "Utility.h"
#include <wx/tokenzr.h>

class CalculatorProcessor
{
private:
	CalculatorProcessor() {};
	static CalculatorProcessor* mInstance;
	void Format(wxString& equation);
	void InfixToPostfix(wxString& equation);
public:
	wxString Calculate(wxString& equation);
	static CalculatorProcessor* GetInstance();
};

