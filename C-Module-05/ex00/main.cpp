#include "Bureaucrat.hpp"

int main()
{
	try
	{
		Bureaucrat alice("Alice", 2);
		std::cout << alice << std::endl;
		alice.incrementGrade();
		std::cout << alice << std::endl;
		alice.incrementGrade();
	}
	catch (const std::exception &exception)
	{
		std::cout << exception.what() << std::endl;
	}
	try
	{
		Bureaucrat invalid("Invalid", 151);
		std::cout << invalid << std::endl;
	}
	catch (const std::exception &exception)
	{
		std::cout << exception.what() << std::endl;
	}
	return 0;
}
