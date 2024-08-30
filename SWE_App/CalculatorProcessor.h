#pragma once
#include <wx/wx.h>
#include "Utility.h"
#include <wx/tokenzr.h>
#include <queue>

class CalculatorProcessor
{
private:
	CalculatorProcessor() {};

	std::queue<wxString> mOutputQueue;
	static CalculatorProcessor* mInstance;
	
	// Turns a passed in equation into a spaced-out infix notation string
	void Format(wxString& equation);
	// Turns an infix notation string into a postfix notation queue
	void InfixToPostfix(wxString& equation);
	// Postfix stack evaluator
	wxString Evaluate(wxString& equation);
public:
	wxString Calculate(wxString& equation);
	static CalculatorProcessor* GetInstance();
	static void DeleteInstance();
};

