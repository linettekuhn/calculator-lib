#define EN_DASH wxChar(8211)

#include "Window.h"
#include <math.h>

wxBEGIN_EVENT_TABLE(Window, wxFrame)
	EVT_BUTTON(wxID_ANY, Window::OnButtonClick)
wxEND_EVENT_TABLE()

wxSizerFlags Window::CreateSizerFlags(const int& proportion, const int& border)
{
	wxSizerFlags sizerFlag(proportion);
	sizerFlag.Expand().Border(wxALL, border);
	return sizerFlag;
}

bool Window::IsValidNumber(const wxString& number)
{
	if (number.length() == 0)
	{
		return false;
	}
	for (int i = 0; i < number.length(); i++)
	{
		if (GetType(number[i]) != TYPE_DIGIT)
		{
			return false;
		}
	}
	return true;
}

Window::buttonType Window::GetType(const wxString& label)
{
	wxString unary = "SINCOSTAN-";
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

// Checks if last operand contains a passed in substring
bool Window::OperandContains(const wxString& input, const wxString& sub)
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

wxString Window::Calculate(const wxString& equation)
{
	wxString formattedEquation = equation;
	formattedEquation.Replace("SIN ", "S");
	formattedEquation.Replace("COS ", "C");
	formattedEquation.Replace("TAN ", "T");

	wxStringTokenizer tokenizer(formattedEquation, "SCT-+–*/%");

	wxString firstToken = tokenizer.GetNextToken();
	double prevToken = 0.0;

	if (IsValidNumber(firstToken)) // check if first token is number
	{
		prevToken = std::stod(firstToken.ToStdString());

	}
	else // else it is unary operator
	{
		char currOperator = tokenizer.GetLastDelimiter();
		wxString currToken = tokenizer.GetNextToken();
		if (IsValidNumber(currToken))
		{
			switch (currOperator)
			{
			case 'S':
				prevToken = sin(std::stod(currToken.ToStdString()));
				break;
			case 'C':
				prevToken = cos(std::stod(currToken.ToStdString()));
				break;
			case 'T':
				prevToken = tan(std::stod(currToken.ToStdString()));
				break;
			case '-':
				prevToken = std::stod(currToken.ToStdString()) * -1;
			default:
				break;
			}
		}
		else
		{
			return "INVALID EQUATION";
		}
	}

	// loop for tokens after first
	while (tokenizer.HasMoreTokens())
	{
		wxChar currOperator = tokenizer.GetLastDelimiter();
		wxString currToken = tokenizer.GetNextToken();
		double nextToken;
		if (IsValidNumber(currToken)) // check if after the binary operator there is a number
		{
			nextToken = std::stod(currToken.ToStdString());
		}
		else // if after the binary operator there is a unary operation
		{
			char unaryOperator = tokenizer.GetLastDelimiter();
			wxString nextTokenCheck = tokenizer.GetNextToken();
			if (IsValidNumber(nextTokenCheck))
			{
				nextToken = std::stod(nextTokenCheck.ToStdString());
				switch (unaryOperator)
				{
				case 'S':
					nextToken = sin(nextToken);
					break;
				case 'C':
					nextToken = cos(nextToken);
					break;
				case 'T':
					nextToken = tan(nextToken);
					break;
				case '-':
					nextToken *= -1;
				default:
					break;
				}
			}
			else
			{
				return "INCOMPLETE EQUATION";
			}
			
		}
		// apply binary operation
		switch (currOperator)
		{
		case '+':
			prevToken += nextToken;
			break;
		case EN_DASH:
			prevToken -= nextToken;
			break;
		case '*':
			prevToken *= nextToken;
			break;
		case '/':
			if (nextToken == 0)
			{
				return "MATH ERROR";
			}
			prevToken /= nextToken;
			break;
		case '%':
			if (nextToken == 0)
			{
				return "MATH ERROR";
			}
			prevToken = fmod(prevToken, nextToken);
		default:
			break;
		}
	}
	return std::to_string(prevToken);
}

void Window::InitializeButtons()
{
	// default sizer flags with a proportion of 1 and border of 2
	wxSizerFlags defaultFlags = CreateSizerFlags();

	// text control & delete/enter buttons
	wxBoxSizer* textInputSizer = new wxBoxSizer(wxHORIZONTAL);

	pCalculationInput = new wxTextCtrl(this, CALCULATION_INPUT_ID, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT);
	int fontSize = pCalculationInput->GetSize().y;
	pCalculationInput->SetFont(wxFont(wxFontInfo(fontSize)));

	// text ctrl 4x horizontally larger than edit buttons sizer
	textInputSizer->Add(pCalculationInput, CreateSizerFlags(4));

	wxBoxSizer* editButtonSizer = new wxBoxSizer(wxVERTICAL);
	wxButton* deleteButton = new wxButton(this, DELETE_ID, "<-");
	wxButton* enterButton = new wxButton(this, ENTER_ID, "=");
	editButtonSizer->Add(deleteButton, defaultFlags);
	editButtonSizer->Add(enterButton, defaultFlags);
	textInputSizer->Add(editButtonSizer, defaultFlags);

	pMainSizer->Add(textInputSizer, defaultFlags);

	// buttons
	wxBoxSizer* buttonsSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* longButtonsSizer = new wxBoxSizer(wxVERTICAL);

	// unary operators
	wxBoxSizer* unaryOperatorSizer = new wxBoxSizer(wxHORIZONTAL);
	int unaryIDs[3] = { SIN_ID, COS_ID, TAN_ID };
	wxString unaryLabels[3] = { "SIN", "COS", "TAN" };

	for (int i = 0; i < 3; i++)
	{
		wxButton* unaryOperatorButton = new wxButton(this, unaryIDs[i], unaryLabels[i]);
		unaryOperatorSizer->Add(unaryOperatorButton, defaultFlags);
	}

	longButtonsSizer->Add(unaryOperatorSizer, defaultFlags);

	// numbers 0-9, dot, and negative sign
	int numberIDs[12] = { DOT_ID, ZERO_ID, NEGATION_ID, ONE_ID, TWO_ID, THREE_ID, FOUR_ID, FIVE_ID, SIX_ID, SEVEN_ID, EIGHT_ID, NINE_ID };
	wxString numberLabels[12] = { ".", "0", "-", "1", "2", "3", "4", "5", "6", "7", "8", "9" };

	int digit = 11;
	while (digit > 0)
	{
		wxBoxSizer* numbersSizer = new wxBoxSizer(wxHORIZONTAL);
		for (int j = 2; j > -1; j--)
		{
			wxButton* numberButton = new wxButton(this, numberIDs[digit - j], numberLabels[digit - j]);
			numbersSizer->Add(numberButton, defaultFlags);
		}
		digit -= 3;
		longButtonsSizer->Add(numbersSizer, defaultFlags);
	}

	// long buttons sizer 3x horizontally larger than square buttons
	buttonsSizer->Add(longButtonsSizer, CreateSizerFlags(3));

	// clear and binary operators 
	wxBoxSizer* squareButtonsSizer = new wxBoxSizer(wxVERTICAL);

	wxButton* clearButton = new wxButton(this, CLEAR_ID, "C");
	squareButtonsSizer->Add(clearButton, defaultFlags);

	int binaryIDs[5] = { ADDITION_ID, SUBTRACTION_ID, MULTIPLICATION_ID, DIVISION_ID, MOD_ID };
	wxString binaryLabels[5] = { "+","–","*","/","%" };

	for (int i = 0; i < 5; i++)
	{
		wxButton* binaryOperatorButton = new wxButton(this, binaryIDs[i], binaryLabels[i]);
		squareButtonsSizer->Add(binaryOperatorButton, defaultFlags);
	}

	buttonsSizer->Add(squareButtonsSizer, defaultFlags);

	// buttons sizer 4x vertically larger than text input sizer
	pMainSizer->Add(buttonsSizer, CreateSizerFlags(4));
}

void Window::OnButtonClick(wxCommandEvent& event)
{
	int id = event.GetId();
	wxButton* buttonObject = dynamic_cast<wxButton*>(event.GetEventObject());
	wxString label = buttonObject->GetLabel();
	int length = pCalculationInput->GetLastPosition();	
	int currPos = pCalculationInput->GetInsertionPoint();
	wxString equation = pCalculationInput->GetValue();

	if (answerDisplayed)
	{
		pCalculationInput->Clear();
		answerDisplayed = false;
	}
	
	switch (id / 1000)
	{
	case TYPE_INPUT:
		if (id == DELETE_ID)
		{
			pCalculationInput->Remove(length - 1, length);
		}
		else if (id == CLEAR_ID)
		{
			pCalculationInput->Clear();
		}
		else if (id == ENTER_ID && !pCalculationInput->IsEmpty())
		{
			if (GetType(equation.Last()) != TYPE_DIGIT)
			{
				pCalculationInput->ChangeValue(equation);
				pCalculationInput->ChangeValue("INVALID EQUATION");
			}
			else
			{
				equation = Calculate(equation);
				pCalculationInput->Clear();
				pCalculationInput->ChangeValue(equation);
				
			}
			answerDisplayed = true;
		}
		break;
	case TYPE_UNARY_OPERATOR:
		if (!pCalculationInput->IsEmpty() && GetType(equation.Last()) == TYPE_DIGIT)
		{
			if (equation.Last() == '.')
			{
				pCalculationInput->AppendText('0');
			}
			pCalculationInput->AppendText('*');
		}		
		if (label == "-")
		{
			if (OperandContains(pCalculationInput->GetValue(), '-'))
			{
				return;
			}
		}
		pCalculationInput->AppendText(label);
		if (label != "-")
		{
			pCalculationInput->AppendText(' ');
		}
		break;
	case TYPE_DIGIT:
		if (label == ".")
		{
			if (pCalculationInput->IsEmpty() || GetType(equation.Last()) != TYPE_DIGIT)
			{
				pCalculationInput->AppendText('0');
			}
			else if (OperandContains(equation, '.'))
			{
				return;
			}
		}
		pCalculationInput->AppendText(label);
		break;
	case TYPE_BINARY_OPERATOR:
		if (pCalculationInput->IsEmpty() || equation.Last() == '.')
		{
			pCalculationInput->AppendText('0');
			pCalculationInput->AppendText(label);
		}
		else if (GetType(equation.Last()) != TYPE_BINARY_OPERATOR)
		{
			pCalculationInput->AppendText(label);
		}
		break;
	default:
		break;
	}
}

Window::Window() : wxFrame(nullptr, wxID_ANY, "Calculator", wxPoint(200, 200), wxSize(700, 600)),
	pMainSizer(new wxBoxSizer(wxVERTICAL))
{
	InitializeButtons();
	SetSizer(pMainSizer);
}

Window::~Window()
{
}
