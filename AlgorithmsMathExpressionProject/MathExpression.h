#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <stack>
#include <map>
#include <set>
#include <cctype>

class MathExpression
{
	std::string infixExpression;
	std::string postfixExpression;

	std::string openingBrackets{ "({[" };
	std::string closingBrackets{ ")}]" };

	std::string additiveOperators{ "-+" };
	std::string multiplexOperators{ "*/" };
	std::string powerOperators{ "^" };

	std::map<std::string, double> variables;

	std::set<std::string> functions
	{
		"sin", "cos", "tg", "sqrt"
	};

public:
	MathExpression(std::string infixExpression);
	MathExpression(const char* infixExpression);
	MathExpression();

	std::string InfixExpression() const;
	void InfixExpression(std::string infixExpression);
	void InfixExpression(const char* infixExpression);

	std::string PostfixExpression() const;

	double& operator[](const char* varName);
	double& operator[](std::string varName);

	size_t CheckedBrackets();
	void PostfixCreate();
	double PostficCalculate();

};

