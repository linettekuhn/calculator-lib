#pragma once
#include <wx/wx.h>
#include <wx/textctrl.h>
#include <wx/tokenzr.h>

class Window : public wxFrame
{
private:
	wxBoxSizer* pMainSizer;
	wxTextCtrl* pCalculationInput;
	bool answerDisplayed = false;

	enum buttonType
	{
		TYPE_INPUT = 1,
		TYPE_UNARY_OPERATOR,
		TYPE_DIGIT,
		TYPE_BINARY_OPERATOR,
		TYPE_UNKNOWN
	};

	enum buttonID
	{
		CALCULATION_INPUT_ID = 1000, // text control
		DELETE_ID,
		CLEAR_ID,
		ENTER_ID, 
		SIN_ID = 2000, // unary operators
		COS_ID,
		TAN_ID,
		NEGATION_ID,
		ZERO_ID = 3000, // digits
		ONE_ID,
		TWO_ID,
		THREE_ID,
		FOUR_ID,
		FIVE_ID,
		SIX_ID,
		SEVEN_ID,
		EIGHT_ID,
		NINE_ID,
		DOT_ID,
		ADDITION_ID = 4000, // binary operators
		SUBTRACTION_ID,
		MULTIPLICATION_ID,
		DIVISION_ID,
		MOD_ID
	};
	wxString Calculate(const wxString& equation);

	bool IsValidNumber(const wxString& number);
	buttonType GetType(const wxString& label);
	bool OperandContains(const wxString& input, const wxString& sub);
	wxSizerFlags CreateSizerFlags(const int& proportion = 1, const int& border = 2);
	void InitializeButtons();

	void OnButtonClick(wxCommandEvent& event);

public:
	Window();
	~Window();
	wxDECLARE_EVENT_TABLE();
};

