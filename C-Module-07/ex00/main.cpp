#include <iostream>
#include <string>
#include "whatever.hpp"

int main()
{
	int a = 2;
	int b = 3;

	::swap(a, b);
	std::cout << "a = " << a << ", b = " << b << std::endl;
	std::cout << "min(a, b) = " << ::min(a, b) << std::endl;
	std::cout << "max(a, b) = " << ::max(a, b) << std::endl;

	std::string c = "chaine1";
	std::string d = "chaine2";

	::swap(c, d);
	std::cout << "c = " << c << ", d = " << d << std::endl;
	std::cout << "min(c, d) = " << ::min(c, d) << std::endl;
	std::cout << "max(c, d) = " << ::max(c, d) << std::endl;

	const int equalFirst = 7;
	const int equalSecond = 7;
	std::cout << "min(equal values) returns second: "
		<< (&::min(equalFirst, equalSecond) == &equalSecond) << std::endl;
	std::cout << "max(equal values) returns second: "
		<< (&::max(equalFirst, equalSecond) == &equalSecond) << std::endl;
	return 0;
}