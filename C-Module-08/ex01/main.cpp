#include <iostream>
#include <limits>
#include <vector>
#include "Span.hpp"

int main()
{
	Span sample(5);
	sample.addNumber(6);
	sample.addNumber(3);
	sample.addNumber(17);
	sample.addNumber(9);
	sample.addNumber(11);
	std::cout << "Sample shortest span: " << sample.shortestSpan() << std::endl;
	std::cout << "Sample longest span: " << sample.longestSpan() << std::endl;

	std::vector<int> values;
	for (int number = 0; number < 10000; ++number)
		values.push_back(number * 3);

	Span large(10000);
	large.addNumbers(values.begin(), values.end());
	std::cout << "10,000-number shortest span: "
		<< large.shortestSpan() << std::endl;
	std::cout << "10,000-number longest span: "
		<< large.longestSpan() << std::endl;

	try
	{
		large.addNumber(42);
	}
	catch (const std::exception& error)
	{
		std::cout << "Capacity check: " << error.what() << std::endl;
	}

	Span oneNumber(1);
	oneNumber.addNumber(5);
	try
	{
		oneNumber.shortestSpan();
	}
	catch (const std::exception& error)
	{
		std::cout << "Insufficient values: " << error.what() << std::endl;
	}

	Span extremes(2);
	extremes.addNumber(std::numeric_limits<int>::min());
	extremes.addNumber(std::numeric_limits<int>::max());
	std::cout << "Full int-range shortest span: "
		<< extremes.shortestSpan() << std::endl;
	std::cout << "Full int-range longest span: "
		<< extremes.longestSpan() << std::endl;
	return 0;
}
