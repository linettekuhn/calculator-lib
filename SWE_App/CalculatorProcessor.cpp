#include "CalculatorProcessor.h"

CalculatorProcessor* CalculatorProcessor::GetInstance()
{
	if (mInstance == nullptr)
	{
		mInstance = new CalculatorProcessor();
	}
    return mInstance;
}
