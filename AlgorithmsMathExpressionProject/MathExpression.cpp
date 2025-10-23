#include "MathExpression.h"

MathExpression::MathExpression(std::string infixExpression)
	: infixExpression{ infixExpression } {}

MathExpression::MathExpression(const char* infixExpression)
	: MathExpression(std::string(infixExpression)) {}

MathExpression::MathExpression() : MathExpression("") {}

std::string MathExpression::InfixExpression() const
{ 
	return this->infixExpression; 
}

void MathExpression::InfixExpression(std::string infixExpression)
{
	this->infixExpression = infixExpression;
	//
}

void MathExpression::InfixExpression(const char* infixExpression)
{
	this->InfixExpression(std::string(infixExpression));
}

std::string MathExpression::PostfixExpression() const
{
	return this->postfixExpression;
}

double& MathExpression::operator[](std::string varName)
{
	if (!variables.contains(varName))
		variables.emplace(std::make_pair(varName, 0.0));
	
	return variables[varName];
}

double& MathExpression::operator[](const char* varName)
{
	return (*this)[std::string(varName)];
}

size_t MathExpression::CheckedBrackets()
{
	std::string brackets = openingBrackets + closingBrackets;
	std::stack<char> braketsStack;
	size_t position{};
	
	for (char symbol : infixExpression)
	{
		if (brackets.find(symbol) == std::string::npos)
		{
			position++;
			continue;
		}
			
		if (openingBrackets.find(symbol) != std::string::npos)
		{
			braketsStack.push(symbol);
			position++;
			continue;
		}
		if (closingBrackets.find(symbol) != std::string::npos)
		{
			if (braketsStack.empty())
				return position;
			int typeClosingBracket = closingBrackets.find(symbol);
			int typeOpeningBracket = openingBrackets.find(braketsStack.top());

			if (typeClosingBracket != typeOpeningBracket)
				return position;

			braketsStack.pop();
			position++;
		}
	}
	if (!braketsStack.empty())
		return position;

	return std::string::npos;
}

void MathExpression::PostfixCreate()
{
	std::stack<std::string> operatorsStack;
	bool isOperator{ true };
	bool isMinus{ false };

	for (size_t position{}; position < infixExpression.length(); position++)
	{
		char symbol = infixExpression[position];

		// space symbols
		if (isspace(symbol))
			continue;

		// opening brackets
		if (openingBrackets.find(symbol) != std::string::npos)
		{
			operatorsStack.push(std::string(1, symbol));
			isOperator = true;
			continue;
		}

		// closing brackets
		if (closingBrackets.find(symbol) != std::string::npos)
		{
			while (!operatorsStack.empty()
				&& openingBrackets.find(operatorsStack.top()) == std::string::npos)
			{
				postfixExpression.append(operatorsStack.top());
				operatorsStack.pop();
			}
			operatorsStack.pop();
			isOperator = false;
		}

		// variables or functions
		if (isalpha(symbol))
		{
			std::string name;

			while ((isalnum(symbol) ||
				symbol == '_') &&
				position < infixExpression.length())
			{
				name.push_back(symbol);
				symbol = infixExpression[++position];
			}

			if (this->variables.contains(name))
			{
				double value = this->variables[name];
				postfixExpression.append(std::to_string(value) + "#");
				isOperator = false;
			}
			else
				operatorsStack.push(name);

			position--;
			continue;
		}

		// numbers
		if (isdigit(symbol) || symbol == '.')
		{
			std::string number{ "" };
			while ((isdigit(symbol)
					|| symbol == '.'
					|| tolower(symbol) == 'e')
				&& position < infixExpression.length())
			{
				if (tolower(symbol) == 'e' &&
					this->infixExpression[position + 1] == '-')
				{
					number.push_back(symbol);
					number.push_back(this->infixExpression[position + 1]);
					position += 2;
					symbol = infixExpression[position];
				}
				else
				{
					number.push_back(symbol);
					symbol = infixExpression[++position];
				}
			}
			number.push_back('#');
			this->postfixExpression.append(number);
			position--;
			continue;
		}

		// power operators
		if (powerOperators.find(symbol) != std::string::npos)
		{
			while (!operatorsStack.empty()
				&& this->functions.contains(operatorsStack.top()))
			{
				postfixExpression.append(operatorsStack.top());
				operatorsStack.pop();
			}
			operatorsStack.push(std::string(1, symbol));
			isOperator = true;
			continue;
		}

		// multiplex operators
		if (multiplexOperators.find(symbol) != std::string::npos)
		{
			while (!operatorsStack.empty()
				&& additiveOperators.find(operatorsStack.top()) == std::string::npos
				&& openingBrackets.find(operatorsStack.top()) == std::string::npos)
			{
				postfixExpression.append(operatorsStack.top());
				operatorsStack.pop();
			}
			isOperator = true;
			operatorsStack.push(std::string(1, symbol));
			continue;
		}

		// additive operators
		if (additiveOperators.find(symbol) != std::string::npos)
		{
			if (symbol == '-' && isOperator)
			{
				postfixExpression.push_back('~');
				isOperator = false;
				continue;
			}

			while (!operatorsStack.empty()
				&& openingBrackets.find(operatorsStack.top()) == std::string::npos)
			{
				postfixExpression.append(operatorsStack.top());
				operatorsStack.pop();
			}
			operatorsStack.push(std::string(1, symbol));
			isOperator = true;
		}
	}

	while (!operatorsStack.empty())
	{
		postfixExpression.append(operatorsStack.top());
		operatorsStack.pop();
	}
}

double MathExpression::PostficCalculate()
{
	std::stack<double> numbersStack;
	std::string operators = this->powerOperators
							+ this->multiplexOperators
							+ this->additiveOperators;
	size_t position{};
	while (position < this->postfixExpression.length())
	{
		char symbol = this->postfixExpression[position];

		// numbers
		if (isdigit(symbol) || symbol == '.' || symbol == '~')
		{
			std::string number;

			bool isNegative;
			if(isNegative = (symbol == '~'))
				symbol = this->postfixExpression[++position];

			while (symbol != '#')
			{
				number.push_back(symbol);
				symbol = this->postfixExpression[++position];
			}

			double value = stod(number);
			if (isNegative) value = -value;

			numbersStack.push(value);
			position++;
			continue;
		}

		// operators
		if (operators.find(symbol) != std::string::npos)
		{
			double operand_right{ numbersStack.top() };
			numbersStack.pop();
			double operand_left{ numbersStack.top() };
			numbersStack.pop();

			double result;

			switch (symbol)
			{
			case '^': result = pow(operand_left, operand_right); break;
			case '/': result = operand_left / operand_right; break;
			case '*': result = operand_left * operand_right; break;
			case '-': result = operand_left - operand_right; break;
			case '+': result = operand_left + operand_right; break;
			}

			numbersStack.push(result);
			position++;
			continue;
		}

		// functions
		if (isalpha(symbol))
		{
			std::string function{ "" };
			while (isalpha(symbol))
			{
				function.push_back(symbol);
				symbol = this->postfixExpression[++position];
			}

			double operand{ numbersStack.top() };
			numbersStack.pop();

			if (function == "sin")
				numbersStack.push(sin(operand));
			if (function == "cos")
				numbersStack.push(cos(operand));
			if (function == "tg")
				numbersStack.push(tan(operand));
			if (function == "sqrt")
				numbersStack.push(sqrt(operand));
		}
	}
	return numbersStack.top();
}

