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

void MathExpression::InfixCreate()
{
	std::stack<std::string> operatorsStack;
	bool isOperator{ true };
	bool isMinus{ false };

	for (size_t position{}; position < prefixExpression.length(); position++)
	{
		char symbol = prefixExpression[position];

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
				prefixExpression.append(operatorsStack.top());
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
		}
	}
}

