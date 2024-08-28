#pragma once
#include <wx/wx.h>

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
	LEFT_PARENTHESIS_ID,
	RIGHT_PARENTHESIS_ID,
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

class Utility
{
public:
	// Returns button type based on the passed in label
	static buttonType GetType(const wxString& label);
	// Returns button type based on the passed in ID
	static buttonType GetIDType(const int& id);
	// Checks if a string is a valid number
	static bool IsValidNumber(const wxString& number);
	// Checks if last operand contains a passed in substring
	static bool OperandContains(const wxString& input, const wxString& sub);
	// Creates box sizer flags with passed in proportion and border size
	static wxSizerFlags CreateSizerFlags(const int& proportion = 1, const int& border = 2);
	// Returns precedence value (1-4) of passed in symbol
	static int GetPrecedence(const wxString& symbol);
};

