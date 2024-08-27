#include "CalculatorProcessor.h"
#include <math.h>
#include <queue>
#include <stack>

// eager instantiation
CalculatorProcessor* CalculatorProcessor::mInstance = new CalculatorProcessor();

wxString CalculatorProcessor::Calculate(wxString& equation)
{
	Format(equation);
	InfixToPostfix(equation);
	// postfix stack evaluator
	return equation;
}

void CalculatorProcessor::Format(wxString& equation)
{
	wxString formattedEquation = "";
	
	equation.Replace("SIN ", "S");
	equation.Replace("COS ", "C");
	equation.Replace("TAN ", "T");

	wxStringTokenizer tokenizer(equation, "()SCT-+–*/%");
	
	while (tokenizer.HasMoreTokens())
	{
		wxString token = tokenizer.GetNextToken();
		// if token is a number append number and a space
		if (Utility::IsValidNumber(token))
		{
			formattedEquation.append(token);
			// if no tokens remain, avoid adding a trailing space
			if (tokenizer.CountTokens() == 0)
			{
				continue;
			}
			formattedEquation.append(" ");
		}
		// append the delimiter and a space
		formattedEquation.append(tokenizer.GetLastDelimiter());
		formattedEquation.append(" ");
	}
	equation = formattedEquation;
	return;
}

void CalculatorProcessor::InfixToPostfix(wxString& equation)
{
	std::queue<wxString> numberQueue;
	std::stack<wxString> operatorStack;

	wxStringTokenizer tokenizer(equation, " ");

	while (tokenizer.HasMoreTokens())
	{
		wxString token = tokenizer.GetNextToken();
		if (Utility::IsValidNumber(token))
		{
			numberQueue.push(token);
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
						numberQueue.push(topOperator);
						topOperator = operatorStack.top();
					}
					// and discard of parenthesis
					operatorStack.pop();
					continue;
				}
				// if the operator at the top of the stack has higher precedence 
				if (Utility::GetPrecedence(topOperator) > Utility::GetPrecedence(token))
				{
					// then it needs to be enqueued at numberQueue, so it follows order of operations
					operatorStack.pop();
					numberQueue.push(topOperator);
				}
			}
			operatorStack.push(token);
		}
	}

	equation.Clear();
	
	// enqueue any remaining operators in the stack 
	while (!operatorStack.empty())
	{
		numberQueue.push(operatorStack.top());
		operatorStack.pop();
	}

	// turn numberQueue into a postfix notation string
	while (!numberQueue.empty())
	{
		equation.Append(numberQueue.front());
		numberQueue.pop();
	}

	return;
}

CalculatorProcessor* CalculatorProcessor::GetInstance()
{
	// singleton instance accessible to outside
    return mInstance;
}
