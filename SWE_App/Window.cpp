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

Window::buttonType Window::GetType(const wxString& label)
{
	wxString unary = "SINCOSTAN—";
	wxString digits = "0123456789.";
	wxString binary = "+-*/%";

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
// Checks if last operand contains a dot
bool Window::CanAddDot(const wxString& input, int currPos)
{
	int lastOperand = -1;
	// try to find the position of last binary operator
	for (int i = currPos - 1; i >= 0; i--)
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
		operand = input.SubString(lastOperand + 1, currPos - 1);
	}

	if (operand.Contains('.'))
	{
		return false;
	}
	else
	{
		return true;
	}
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
	wxString numberLabels[12] = { ".", "0", "—", "1", "2", "3", "4", "5", "6", "7", "8", "9" };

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
	wxString binaryLabels[5] = { "+","-","*","/","%" };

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

	int length = pCalculationInput->GetLastPosition();	
	int currPos = pCalculationInput->GetInsertionPoint();
	wxString equation = pCalculationInput->GetValue();
	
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
			//equation = std::to_string(Calculate(equation));
			pCalculationInput->Clear();
			pCalculationInput->ChangeValue(equation);
		}
		break;
	case TYPE_UNARY_OPERATOR:
		if (!pCalculationInput->IsEmpty() && GetType(equation.Last()) == TYPE_DIGIT)
		{
			pCalculationInput->AppendText('*');
		}
		pCalculationInput->AppendText(buttonObject->GetLabel());
		pCalculationInput->AppendText(' ');
		break;
	case TYPE_DIGIT:
		if (buttonObject->GetLabel() == ".")
		{
			if (pCalculationInput->IsEmpty() || GetType(equation.Last()) != TYPE_DIGIT)
			{
				pCalculationInput->AppendText('0');
			}
			else if (!CanAddDot(equation, currPos))
			{
				return;
			}
		}
		pCalculationInput->AppendText(buttonObject->GetLabel());
		break;
	case TYPE_BINARY_OPERATOR:
		if (pCalculationInput->IsEmpty())
		{
			pCalculationInput->AppendText('0');
			pCalculationInput->AppendText(buttonObject->GetLabel());
		}
		else if (GetType(equation.Last()) != TYPE_BINARY_OPERATOR)
		{
			pCalculationInput->AppendText(buttonObject->GetLabel());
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
