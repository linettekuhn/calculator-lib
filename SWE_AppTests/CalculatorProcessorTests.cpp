#include "CppUnitTest.h"
#include "../SWE_App/CalculatorProcessor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CalculatorProcessorTests
{
	TEST_CLASS(CalculatorProcessorTests)
	{
	public:

		TEST_METHOD(TestInstance)
		{
			auto instance = CalculatorProcessor::GetInstance();
			Assert::IsNotNull(instance);
		}

		TEST_METHOD(TestMismatchParenthesis)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("((2+3)+5"));
			Assert::IsTrue(result.IsSameAs("INCOMPLETE EQUATION"));
		}

		TEST_METHOD(TestEmptyTrigFunc)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("Sin()"));
			Assert::AreEqual("INCOMPLETE EQUATION", result.c_str());
		}
		
		TEST_METHOD(TestDivisionByZero)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("5/SIN(0)"));
			Assert::AreEqual("MATH ERROR", result.c_str());			
		}
				
		TEST_METHOD(TestModByZero)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("21%(4–4)"));
			Assert::AreEqual("MATH ERROR", result.c_str());
		}
						
		TEST_METHOD(TestAddition)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("2+2"));
			Assert::AreEqual("4.000000", result.c_str());
		}

		TEST_METHOD(TestSubtraction)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("2–2"));
			Assert::AreEqual("0.000000", result.c_str());
		}
		TEST_METHOD(TestDivision)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("2/2"));
			Assert::AreEqual("1.000000", result.c_str());
		}

		TEST_METHOD(TestModulo)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("2/2"));
			Assert::AreEqual("1.000000", result.c_str());

		}
		TEST_METHOD(TestTrigFunction)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("COS(0)"));
			Assert::AreEqual("1.000000", result.c_str());
		}

		TEST_METHOD(TestPEMDAS)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("6+3*2–8/4"));
			Assert::AreEqual("10.000000", result.c_str());
		}

		TEST_METHOD(TestParenthesis)
		{
			wxString result = CalculatorProcessor::GetInstance()->Calculate(wxString("(6+3)*(2–8)/4"));
			Assert::AreEqual("-13.500000", result.c_str());
		}
	};
}