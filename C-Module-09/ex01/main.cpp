#include "ReversePolishNotation.hpp"

#include <iostream>

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	ReversePolishNotation calculator;
	int result = 0;
	if (!calculator.evaluate(argv[1], result))
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	std::cout << result << std::endl;
	return 0;
}
