#include "ButtonFactory.h"

wxButton* ButtonFactory::CreateButton(const int& id, const wxString& label)
{
    wxButton* button = new wxButton(pMainWindow, id, label);
    return button;
}

wxButton* ButtonFactory::CreateClearButton()
{
	wxButton* clearButton = new wxButton(pMainWindow, CLEAR_ID, "C");
	return clearButton;
}

wxButton* ButtonFactory::CreateDeleteButton()
{
	wxButton* deleteButton = new wxButton(pMainWindow, DELETE_ID, "<-");
	return deleteButton;
}

wxButton* ButtonFactory::CreateEnterButton()
{
	wxButton* enterButton = new wxButton(pMainWindow, ENTER_ID, "=");
	return enterButton;
}

wxButton* ButtonFactory::CreateInputButton(const int& id, const wxString& label)
{
    return CreateButton(id, label);
}

wxBoxSizer* ButtonFactory::CreateTextInput(wxTextCtrl* textCtrl)
{	
	// text ctrl 4x horizontally larger than edit buttons sizer
	wxBoxSizer* textInputSizer = new wxBoxSizer(wxHORIZONTAL);
	textInputSizer->Add(textCtrl, Utility::CreateSizerFlags(4));

	wxBoxSizer* editButtonSizer = new wxBoxSizer(wxVERTICAL);
	editButtonSizer->Add(CreateInputButton(DELETE_ID, "<-"), mDefaultFlags);
	editButtonSizer->Add(CreateInputButton(ENTER_ID, "="), mDefaultFlags);

	textInputSizer->Add(editButtonSizer, mDefaultFlags);
    
	return textInputSizer;
}

wxBoxSizer* ButtonFactory::CreateUnaryButtons()
{
	wxBoxSizer* unaryOperatorSizer = new wxBoxSizer(wxHORIZONTAL);

	int unaryIDs[3] = { SIN_ID, COS_ID, TAN_ID };
	wxString unaryLabels[3] = { "SIN", "COS", "TAN" };

	for (int i = 0; i < 3; i++)
	{
		unaryOperatorSizer->Add(CreateButton(unaryIDs[i], unaryLabels[i]), mDefaultFlags);
	}

	return unaryOperatorSizer;
}

wxBoxSizer* ButtonFactory::CreateBinaryButtons()
{
	wxBoxSizer* binaryOperatorSizer = new wxBoxSizer(wxVERTICAL);

	int binaryIDs[5] = { ADDITION_ID, SUBTRACTION_ID, MULTIPLICATION_ID, DIVISION_ID, MOD_ID };
	wxString binaryLabels[5] = { "+","–","*","/","%" };

	for (int i = 0; i < 5; i++)
	{
		binaryOperatorSizer->Add(CreateButton(binaryIDs[i], binaryLabels[i]), mDefaultFlags);
	}

	return binaryOperatorSizer;
}

wxBoxSizer* ButtonFactory::CreateDigitButtons()
{
	wxBoxSizer* digitButtonsSizer = new wxBoxSizer(wxVERTICAL);

	int numberIDs[12] = { DOT_ID, ZERO_ID, NEGATION_ID, ONE_ID, TWO_ID, THREE_ID, FOUR_ID, FIVE_ID, SIX_ID, SEVEN_ID, EIGHT_ID, NINE_ID };
	wxString numberLabels[12] = { ".", "0", "-", "1", "2", "3", "4", "5", "6", "7", "8", "9" };

	int digit = 11;
	while (digit > 0)
	{
		wxBoxSizer* numbersSizer = new wxBoxSizer(wxHORIZONTAL);
		for (int j = 2; j > -1; j--)
		{
			numbersSizer->Add(CreateButton(numberIDs[digit - j], numberLabels[digit - j]), mDefaultFlags);
		}
		digit -= 3;
		digitButtonsSizer->Add(numbersSizer, mDefaultFlags);
	}

	return digitButtonsSizer;
}

wxBoxSizer* ButtonFactory::CreateButtons()
{
	wxBoxSizer* buttonsSizer = new wxBoxSizer(wxHORIZONTAL);

	// longer shaped buttons
	wxBoxSizer* longButtonsSizer = new wxBoxSizer(wxVERTICAL);

	longButtonsSizer->Add(CreateUnaryButtons(), mDefaultFlags);
	longButtonsSizer->Add(CreateDigitButtons(), Utility::CreateSizerFlags(5));

	// long buttons sizer 3x horizontally larger than short buttons
	buttonsSizer->Add(longButtonsSizer, Utility::CreateSizerFlags(3));

	// shorter shaped buttons
	wxBoxSizer* shortButtonsSizer = new wxBoxSizer(wxVERTICAL);

	shortButtonsSizer->Add(CreateClearButton(), mDefaultFlags);
	shortButtonsSizer->Add(CreateBinaryButtons(), Utility::CreateSizerFlags(5));
	
	buttonsSizer->Add(shortButtonsSizer, mDefaultFlags);

	return buttonsSizer;
}

ButtonFactory::ButtonFactory(wxWindow* mainWindowPtr) : pMainWindow(mainWindowPtr), mDefaultFlags(Utility::CreateSizerFlags(1))
{
}

ButtonFactory::~ButtonFactory()
{
}
