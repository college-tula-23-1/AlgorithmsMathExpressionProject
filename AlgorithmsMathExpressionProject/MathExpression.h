#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include <stack>
#include <map>
#include <vector>
#include <cctype>

class MathExpression
{
	std::string infixExpression;
	std::string prefixExpression;

	std::string openingBrackets{ "({[" };
	std::string closingBrackets{ ")}]" };

	std::string additiveOperators{ "-+" };
	std::string multiplexOperators{ "*/" };
	std::string powerOperators{ "^" };

	std::map<std::string, double> variables;

	std::vector<std::string> functions
	{
		"sin", "cos", "tg", "ctg", "sqrt"
	};

public:
	MathExpression(std::string infixExpression);
	MathExpression(const char* infixExpression);
	MathExpression();

	std::string InfixExpression() const;
	void InfixExpression(std::string infixExpression);
	void InfixExpression(const char* infixExpression);

	double& operator[](const char* varName);
	double& operator[](std::string varName);

	size_t CheckedBrackets();
	void InfixCreate();

};

