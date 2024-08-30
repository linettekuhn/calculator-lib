#include "CppUnitTest.h"
#include "wx/wx.h"
#include "../SWE_App/ButtonFactory.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ButtonFactoryTests
{
	TEST_CLASS(ButtonFactoryTests)
	{
	public:

		TEST_METHOD(TestCreateSizerFlagsProportion)
		{
			wxSizerFlags testFlags = Utility::CreateSizerFlags(1, 2);
			Assert::AreEqual(1, testFlags.GetProportion());
		}
		TEST_METHOD(TestCreateSizerFlagsBorder)
		{
			wxSizerFlags testFlags = Utility::CreateSizerFlags(1, 2);
			Assert::AreEqual(2, testFlags.GetBorderInPixels());
		}
		TEST_METHOD(TestCreateSizerFlags)
		{
			wxSizerFlags correctFlags = wxSizerFlags(1);
			correctFlags.Border(wxALL, 1);
			correctFlags.Expand();
			wxSizerFlags testFlags = Utility::CreateSizerFlags(1, 1);
			Assert::AreEqual(correctFlags.GetFlags(), testFlags.GetFlags());
		}
		TEST_METHOD(TestCreateButtonLabel)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxButton* exampleButton = testFactory.CreateButton(wxID_ANY, "Test Label");
			Assert::AreEqual("Test Label", exampleButton->GetLabel());
			delete exampleButton;
			delete testFrame;
		}
		
		TEST_METHOD(TestCreateButtonId)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxButton* exampleButton = testFactory.CreateButton(1001, "Test Label");
			Assert::AreEqual(1001, exampleButton->GetId());
			delete exampleButton;
			delete testFrame;
		}
		
		TEST_METHOD(TestCreateButtonWidth)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxButton* exampleButton = testFactory.CreateButton(wxID_ANY, "Test Label");
			wxSize expectedSize(100, 100);
			exampleButton->SetSize(expectedSize);
			Assert::AreEqual(expectedSize.x, exampleButton->GetSize().x);
			delete exampleButton;
			delete testFrame;
		}
		TEST_METHOD(TestCreateButtonHeight)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxButton* exampleButton = testFactory.CreateButton(wxID_ANY, "Test Label");
			wxSize expectedSize(100, 100);
			exampleButton->SetSize(expectedSize);
			Assert::AreEqual(expectedSize.y, exampleButton->GetSize().y);
			delete exampleButton;
			delete testFrame;
		}
		
		TEST_METHOD(TestCreateTextInput)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxTextCtrl* testTxtCtrl = new wxTextCtrl(testFrame, wxID_ANY);
			wxBoxSizer* exampleTextSizer = testFactory.CreateTextInput(testTxtCtrl);
			Assert::IsNotNull(exampleTextSizer);
			delete exampleTextSizer;
			delete testTxtCtrl;
			delete testFrame;
		}

		TEST_METHOD(TestTextInputChildren)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxTextCtrl* testTxtCtrl = new wxTextCtrl(testFrame, wxID_ANY);
			wxBoxSizer* exampleTextSizer = testFactory.CreateTextInput(testTxtCtrl);
			Assert::AreEqual(2, (int)(exampleTextSizer->GetChildren().GetCount()));
			delete exampleTextSizer;
			delete testTxtCtrl;
			delete testFrame;
		}

		TEST_METHOD(TestCreateButtons)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxBoxSizer* exampleButtonsSizer = testFactory.CreateButtons();
			Assert::IsNotNull(exampleButtonsSizer);
			delete exampleButtonsSizer;
			delete testFrame;
		}

		TEST_METHOD(TestButtonsChildren)
		{
			wxFrame* testFrame = new wxFrame(nullptr, wxID_ANY, "Test");
			ButtonFactory testFactory(testFrame);
			wxBoxSizer* exampleButtonsSizer = testFactory.CreateButtons();
			Assert::AreEqual(2, (int)(exampleButtonsSizer->GetChildren().GetCount()));
			delete exampleButtonsSizer;
			delete testFrame;
		}
	};
}