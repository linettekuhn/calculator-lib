#include "Window.h"

wxBEGIN_EVENT_TABLE(Window, wxFrame)
	EVT_BUTTON(wxID_ANY, Window::OnButtonClick)
wxEND_EVENT_TABLE()


void Window::OnButtonClick(wxCommandEvent& event)
{
	if (answerDisplayed)
	{
		pCalculationInput->Clear();
		answerDisplayed = false;
	}

	int id = event.GetId();
	wxButton* buttonObject = dynamic_cast<wxButton*>(event.GetEventObject());
	wxString label = buttonObject->GetLabel();
	int length = pCalculationInput->GetLastPosition();	
	int currPos = pCalculationInput->GetInsertionPoint();
	wxString equation = pCalculationInput->GetValue();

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
			pCalculationInput->Clear();
			pCalculationInput->ChangeValue(CalculatorProcessor::GetInstance()->Calculate(equation));
			answerDisplayed = true;
		}
		break;

	case TYPE_UNARY_OPERATOR:
		
		if (!pCalculationInput->IsEmpty())
		{	
			// after a negative there must be a digit or trig func
			if (equation.Last() == '-' && label == ")")
			{
				return;
			}
			// add multiplication after closing parenthesis
			if ((equation.Last() == ')'))
			{
				if (label != ")")
				{
					pCalculationInput->AppendText('*');
				}
			}
			// add multiplication after digit (unless we're adding a closing parenthesis)
			if (Utility::GetType(equation.Last()) == TYPE_DIGIT)
			{
				// add 0 after dot
				if (equation.Last() == '.')
				{
					pCalculationInput->AppendText('0');
				}
				if (label != ")")
				{
					pCalculationInput->AppendText('*');
				}
			}
		}	

		// if attempting to write a negative when the operand already contains one return
		if (label == "-" && Utility::OperandContains(pCalculationInput->GetValue(), '-')) { return; }

		pCalculationInput->AppendText(label);
		
		// if trig function add ( after
		if (!(label == "-" || label == "(" || label == ")"))
		{
			pCalculationInput->AppendText("(");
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
		if ((!pCalculationInput->IsEmpty()) && equation.Last() == ')')
		{
			pCalculationInput->AppendText("*");
		}
		pCalculationInput->AppendText(label);
		break;

	case TYPE_BINARY_OPERATOR:
		// after a negative there must be a digit or trig func
		if (equation.Last() == '-')
		{
			return;
		}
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
	pCalculationInput(new wxTextCtrl(this, CALCULATION_INPUT_ID, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_READONLY))
{	
	SetMinSize(wxSize(500, 320));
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
	CalculatorProcessor::DeleteInstance();
}
