#define EN_DASH wxChar(8211)

#include "Window.h"
#include <math.h>

wxBEGIN_EVENT_TABLE(Window, wxFrame)
	EVT_BUTTON(wxID_ANY, Window::OnButtonClick)
wxEND_EVENT_TABLE()

wxString Window::Calculate(const wxString& equation)
{
	wxString formattedEquation = equation;
	formattedEquation.Replace("SIN ", "S");
	formattedEquation.Replace("COS ", "C");
	formattedEquation.Replace("TAN ", "T");

	wxStringTokenizer tokenizer(formattedEquation, "SCT-+–*/%");

	wxString firstToken = tokenizer.GetNextToken();
	double prevToken = 0.0;

	if (Utility::IsValidNumber(firstToken)) // check if first token is number
	{
		prevToken = std::stod(firstToken.ToStdString());

	}
	else // else it is unary operator
	{
		char currOperator = tokenizer.GetLastDelimiter();
		wxString currToken = tokenizer.GetNextToken();
		if (Utility::IsValidNumber(currToken))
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
		if (Utility::IsValidNumber(currToken)) // check if after the binary operator there is a number
		{
			nextToken = std::stod(currToken.ToStdString());
		}
		else // if after the binary operator there is a unary operation
		{
			char unaryOperator = tokenizer.GetLastDelimiter();
			wxString nextTokenCheck = tokenizer.GetNextToken();
			if (Utility::IsValidNumber(nextTokenCheck))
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
	
	switch (Utility::GetIDType(id))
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
			if (Utility::GetType(equation.Last()) != TYPE_DIGIT)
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
		if (!pCalculationInput->IsEmpty() && Utility::GetType(equation.Last()) == TYPE_DIGIT)
		{
			if (equation.Last() == '.')
			{
				pCalculationInput->AppendText('0');
			}
			pCalculationInput->AppendText('*');
		}		
		if (label == "-")
		{
			if (Utility::OperandContains(pCalculationInput->GetValue(), '-'))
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
			if (pCalculationInput->IsEmpty() || Utility::GetType(equation.Last()) != TYPE_DIGIT)
			{
				pCalculationInput->AppendText('0');
			}
			else if (Utility::OperandContains(equation, '.'))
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
		else if (Utility::GetType(equation.Last()) != TYPE_BINARY_OPERATOR)
		{
			pCalculationInput->AppendText(label);
		}
		break;
	default:
		break;
	}
}

Window::Window() : wxFrame(nullptr, wxID_ANY, "Calculator", wxPoint(200, 200), wxSize(700, 600)),
	pMainSizer(new wxBoxSizer(wxVERTICAL)),
	pCalculationInput(new wxTextCtrl(this, CALCULATION_INPUT_ID, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT))
{	
	SetMinSize(wxSize(320, 270));
	ButtonFactory buttonFactory(this);

	// text input
	int fontSize = pCalculationInput->GetSize().y;
	pCalculationInput->SetFont(wxFont(wxFontInfo(fontSize)));

	pMainSizer->Add(buttonFactory.CreateTextInput(pCalculationInput), Utility::CreateSizerFlags(1));

	// buttons sizer 4x vertically larger than text input sizer
	pMainSizer->Add(buttonFactory.CreateButtons(), Utility::CreateSizerFlags(4));

	SetSizer(pMainSizer);
}

Window::~Window()
{
}
