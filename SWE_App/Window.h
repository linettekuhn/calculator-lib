#pragma once
#include <wx/wx.h>
#include <wx/textctrl.h>

class Window : public wxFrame
{
private:
	wxBoxSizer* pMainSizer;
	wxSizerFlags CreateSizerFlags(const int& proportion = 1, const int& border = 2);
	void InitializeButtons();

	enum buttonIDs
	{
		CALCULATION_INPUT_ID = 10001,
		DELETE_ID,
		ENTER_ID, 
		SIN_ID,
		COS_ID,
		TAN_ID,
		NINE_ID ,
		EIGHT_ID, 
		SEVEN_ID,
		SIX_ID, 
		FIVE_ID,
		FOUR_ID, 
		THREE_ID,
		TWO_ID,
		ONE_ID,
		ZERO_ID,
		DOT_ID, 
		NEGATIVE_ID,
		PLUS_ID,
		MINUS_ID,
		MULTIPLICATION_ID,
		DIVISION_ID,
		MOD_ID,
		CLEAR_ID,
	};
public:
	Window();
	~Window();
};

