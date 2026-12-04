#include <iostream>
#include <string>
#include "iter.hpp"

template <typename T>
void printElement(const T& value)
{
	std::cout << value << std::endl;
}

template <typename T>
void incrementElement(T& value)
{
	++value;
}

int main()
{
	int numbers[] = {1, 2, 3, 4};
	const std::string words[] = {"one", "two", "three"};

	::iter(numbers, 4, incrementElement<int>);
	std::cout << "Updated numbers:" << std::endl;
	::iter(numbers, 4, printElement<int>);

	std::cout << "Const strings:" << std::endl;
	::iter(words, 3, printElement<std::string>);

	return 0;
}