#pragma once
class CalculatorProcessor
{
private:
	static CalculatorProcessor* mInstance;
	CalculatorProcessor();
public:
	static CalculatorProcessor* GetInstance();
};

