#define EN_DASH wxChar(8211)

#include "CalculatorProcessor.h"
#include <math.h>
#include <stack>

// eager instantiation
CalculatorProcessor* CalculatorProcessor::mInstance = nullptr;

wxString CalculatorProcessor::Calculate(wxString& equation)
{
	mOutputQueue = std::queue<wxString>();
	
	Format(equation);
	InfixToPostfix(equation);
	wxString result = Evaluate(equation);
	
	return result;
}

void CalculatorProcessor::Format(wxString& equation)
{
	wxString formattedEquation = "";
	
	equation.Replace("SIN", "S");
	equation.Replace("COS", "C");
	equation.Replace("TAN", "T");

	wxStringTokenizer tokenizer(equation, "()SCT-+–*/%", wxTOKEN_RET_EMPTY_ALL);

	while (tokenizer.HasMoreTokens())
	{
		wxString token = tokenizer.GetNextToken();
		wxString lastDelimiter = tokenizer.GetLastDelimiter();
		
		if (Utility::IsValidNumber(token))
		{
			formattedEquation.append(token);
			formattedEquation.append(" ");
		}
		if (lastDelimiter[0] != 0)
		{
			formattedEquation.append(lastDelimiter);
			formattedEquation.append(" ");	
		}
	}
	formattedEquation.Trim();
	equation = formattedEquation;
	return;
}

void CalculatorProcessor::InfixToPostfix(wxString& equation)
{
	std::stack<wxString> operatorStack;

	wxStringTokenizer tokenizer(equation, " ");

	while (tokenizer.HasMoreTokens())
	{
		wxString token = tokenizer.GetNextToken();
		if (Utility::IsValidNumber(token))
		{
			mOutputQueue.push(token);
		}
		else
		{
			if (!operatorStack.empty())
			{
				wxString topOperator = operatorStack.top();
				// if reached a closing parenthesis, enqueue all operators in stack
				if (token == ")")
				{
					while (topOperator != "(")
					{
						operatorStack.pop();
						mOutputQueue.push(topOperator);
						topOperator = operatorStack.top();
					}
					// and discard of parenthesis
					operatorStack.pop();
					continue;
				}

				// while the operator at the top of the stack has higher precedence than holding
				while (topOperator != "(" && (Utility::GetPrecedence(topOperator) > Utility::GetPrecedence(token)))
				{
					// then it needs to be enqueued at numberQueue, so it follows order of operations
					operatorStack.pop();
					mOutputQueue.push(topOperator);    
					if (operatorStack.empty())
					{
						break;
					}
					topOperator = operatorStack.top();
				}
			}
			operatorStack.push(token);
		}
	}
	// enqueue any remaining operators in the stack 
	while (!operatorStack.empty())
	{
		mOutputQueue.push(operatorStack.top());
		operatorStack.pop();
	}
	return;
}

wxString CalculatorProcessor::Evaluate(wxString& equation)
{
	if (equation.Freq('(') != equation.Freq(')'))
	{
		return "INCOMPLETE EQUATION";
	}

	std::stack<wxString> numberStack;
	while (!mOutputQueue.empty())
	{
		wxString frontElement = mOutputQueue.front();
		if (Utility::IsValidNumber(frontElement))
		{
			numberStack.push(frontElement);
		}
		else
		{
			wxChar operatorSymbol = frontElement[0];
			double rightNum;
			double leftNum;

			if (numberStack.empty()) { return "INCOMPLETE EQUATION"; }
			// get right number
			numberStack.top().ToDouble(&rightNum);
			numberStack.pop();

			// if binary get left number too
			if (Utility::GetType(frontElement) == TYPE_BINARY_OPERATOR)
			{
				if (numberStack.empty()) { return "INCOMPLETE EQUATION"; }
				numberStack.top().ToDouble(&leftNum);
				numberStack.pop();
			}

			// compute
			double answer = 0;
			switch (operatorSymbol)
			{
			case '+':
				answer = leftNum + rightNum;
				break;
			case EN_DASH:
				answer = leftNum - rightNum;
				break;
			case '*':
				answer = leftNum * rightNum;
				break;
			case '/':
				if (rightNum == 0) { return "MATH ERROR"; }
				answer = leftNum / rightNum;
				break;
			case '%':
				if (rightNum == 0) { return "MATH ERROR"; }
				answer = fmod(leftNum, rightNum);
				break;
			case 'S':
				answer = sin(rightNum);
				break;
			case 'C':
				answer = cos(rightNum);
				break;
			case 'T':
				answer = tan(rightNum);
				break;
			case '-':
				answer = rightNum * -1;
				break;
			default:
				break;
			}

			// add result back to the stack
			numberStack.push(std::to_string(answer));
		}
		mOutputQueue.pop();
	}
	if (numberStack.size() == 1)
	{
		equation = numberStack.top();
	}

	return equation;
}

CalculatorProcessor* CalculatorProcessor::GetInstance()
{
	if (mInstance == nullptr)
	{
		mInstance = new CalculatorProcessor();
	}
	// singleton instance accessible to outside
    return mInstance;
}

void CalculatorProcessor::DeleteInstance()
{
	if (mInstance != nullptr)
	{
		delete mInstance;
	}
}
