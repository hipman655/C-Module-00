#include <climits>
#include <cstdlib>
#include <iostream>
#include <list>
#include <sstream>
#include <stack>
#include <string>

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

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	std::istringstream expression(argv[1]);
	std::stack<int, std::list<int> > values;
	std::string token;
	bool sawToken = false;
	while (expression >> token)
	{
		sawToken = true;
		if (token.size() == 1 && token[0] >= '0' && token[0] <= '9')
			values.push(token[0] - '0');
		else if (token.size() == 1 && (token[0] == '+'
			|| token[0] == '-' || token[0] == '*'
			|| token[0] == '/'))
		{
			if (!applyOperation(values, token[0]))
			{
				std::cerr << "Error" << std::endl;
				return 1;
			}
		}
		else
		{
			std::cerr << "Error" << std::endl;
			return 1;
		}
	}
	if (!sawToken || values.size() != 1)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	std::cout << values.top() << std::endl;
	return 0;
}
