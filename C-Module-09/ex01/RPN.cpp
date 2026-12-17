#include "RPN.hpp"

#include <climits>
#include <list>
#include <sstream>
#include <stack>

template <typename Container>
static bool applyOperation(std::stack<int, Container>& values, char operation)
{
	if (values.size() < 2)
		return false;
	int right = values.top();
	values.pop();
	int left = values.top();
	values.pop();
	int result = 0;
	if (operation == '+')
	{
		if ((right > 0 && left > INT_MAX - right)
			|| (right < 0 && left < INT_MIN - right))
			return false;
		result = left + right;
	}
	else if (operation == '-')
	{
		if ((right < 0 && left > INT_MAX + right)
			|| (right > 0 && left < INT_MIN + right))
			return false;
		result = left - right;
	}
	else if (operation == '*')
	{
		if (left > 0)
		{
			if ((right > 0 && left > INT_MAX / right)
				|| (right < 0 && right < INT_MIN / left))
				return false;
		}
		else if (left < 0)
		{
			if ((right > 0 && left < INT_MIN / right)
				|| (right < 0 && left < INT_MAX / right))
				return false;
		}
		result = left * right;
	}
	else
	{
		if (right == 0 || (left == INT_MIN && right == -1))
			return false;
		result = left / right;
	}
	values.push(result);
	return true;
}

RPN::RPN()
{
}

RPN::RPN(const RPN& other)
{
	(void)other;
}

RPN& RPN::operator=(const RPN& other)
{
	(void)other;
	return *this;
}

RPN::~RPN()
{
}

bool RPN::evaluate(const std::string& expression,
	int& result) const
{
	std::istringstream input(expression);
	std::stack<int, std::list<int> > values;
	std::string token;
	bool sawToken = false;
	while (input >> token)
	{
		sawToken = true;
		if (token.size() == 1 && token[0] >= '0' && token[0] <= '9')
			values.push(token[0] - '0');
		else if (token.size() == 1 && (token[0] == '+'
			|| token[0] == '-' || token[0] == '*'
			|| token[0] == '/'))
		{
			if (!applyOperation(values, token[0]))
				return false;
		}
		else
			return false;
	}
	if (!sawToken || values.size() != 1)
		return false;
	result = values.top();
	return true;
}
