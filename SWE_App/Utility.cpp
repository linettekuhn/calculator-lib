#include "Utility.h"

buttonType Utility::GetType(const wxString& label)
{
	wxString unary = "SCT-()";
	wxString digits = "0123456789.";
	wxString binary = "+–*/%";

	if (unary.Find(label) != wxNOT_FOUND)
	{
		return TYPE_UNARY_OPERATOR;
	}
	else if (binary.Find(label) != wxNOT_FOUND)
	{
		return TYPE_BINARY_OPERATOR;
	}
	else if (digits.Find(label) != wxNOT_FOUND)
	{
		return TYPE_DIGIT;
	}
	else
	{
		return TYPE_UNKNOWN;
	}
}

buttonType Utility::GetIDType(const int& id)
{
	switch (id / 1000)
	{
	case 1:
		return TYPE_INPUT;
		break;
	case 2:
		return TYPE_UNARY_OPERATOR;
		break;
	case 3:
		return TYPE_DIGIT;
		break;
	case 4:
		return TYPE_BINARY_OPERATOR;
		break;
	default:
		return TYPE_UNKNOWN;
		break;
	}
}

bool Utility::IsValidNumber(const wxString& number)
{
	if (number.length() == 0)
	{
		return false;
	}
	for (int i = 0; i < number.length(); i++)
	{
		if (number[i] == '\0')
		{
			break;
		}
		if (GetType(number[i]) != TYPE_DIGIT)
		{
			return false;
		}
	}
	return true;
}

bool Utility::OperandContains(const wxString& input, const wxString& sub)
{
	int length = input.length();
	int lastOperand = -1;
	// try to find the position of last binary operator
	for (int i = length - 1; i >= 0; i--)
	{
		if (GetType(input[i]) == TYPE_BINARY_OPERATOR)
		{
			lastOperand = i;
			break;
		}
	}
	wxString operand;
	if (lastOperand == -1) // no binary operator found, entire input is operand
	{
		operand = input;
	}
	else
	{
		operand = input.SubString(lastOperand + 1, length - 1);
	}

	if (operand.Contains(sub))
	{
		return true;
	}
	else
	{
		return false;
	}
}

wxSizerFlags Utility::CreateSizerFlags(const int& proportion, const int& border)
{
	wxSizerFlags sizerFlag(proportion);
	sizerFlag.Expand().Border(wxALL, border);
	return sizerFlag;
}

int Utility::GetPrecedence(const wxString& symbol)
{
	if (symbol == "+" || symbol == "–")
	{
		return 1;
	}
	else if (symbol == "*" || symbol == "/" || symbol == "%")
	{
		return 2;
	}
	else if (symbol == "-")
	{
		return 3;
	}
	else if (symbol == "S" || symbol == "T" || symbol == "C" || symbol == "(" || symbol == ")")
	{
		return 4;
	}
	else
	{
		return 0;
	}
}
