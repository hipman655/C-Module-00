#include <iostream>
#include <list>
#include <vector>
#include "easyfind.hpp"

int main()
{
	std::vector<int> values;
	values.push_back(4);
	values.push_back(12);
	values.push_back(12);
	values.push_back(29);

	std::vector<int>::iterator found = easyfind(values, 12);
	std::cout << "First match: " << *found << std::endl;

	const std::vector<int>& constValues = values;
	std::vector<int>::const_iterator constFound = easyfind(constValues, 29);
	std::cout << "Const match: " << *constFound << std::endl;

	std::list<int> numbers;
	numbers.push_back(-3);
	numbers.push_back(0);
	numbers.push_back(8);
	std::cout << "List match: " << *easyfind(numbers, 0) << std::endl;

	try
	{
		easyfind(values, 100);
	}
	catch (const std::exception& error)
	{
		std::cout << "Missing value: " << error.what() << std::endl;
	}
	return 0;
}
