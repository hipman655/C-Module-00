#include <iostream>
#include <string>
#include <exception>
#include "Array.hpp"

int main()
{
	Array<int> numbers(4);
	for (unsigned int index = 0; index < numbers.size(); ++index)
		numbers[index] = static_cast<int>(index * 10);

	Array<int> copied(numbers);
	numbers[0] = 99;
	std::cout << "Original first value: " << numbers[0] << std::endl;
	std::cout << "Copied first value: " << copied[0] << std::endl;

	Array<int> assigned;
	assigned = numbers;
	numbers[1] = 88;
	std::cout << "Assigned second value: " << assigned[1] << std::endl;

	Array<std::string> words(2);
	words[0] = "hello";
	words[1] = "world";
	const Array<std::string>& constWords = words;
	std::cout << constWords[0] << " " << constWords[1] << std::endl;

	Array<int> empty;
	std::cout << "Empty array size: " << empty.size() << std::endl;
	try
	{
		std::cout << empty[0] << std::endl;
	}
	catch (const std::exception& error)
	{
		std::cout << "Out of bounds: " << error.what() << std::endl;
	}

	return 0;
}