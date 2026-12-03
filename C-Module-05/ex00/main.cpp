#include "Bureaucrat.hpp"
#include <iostream>

int main()
{
	try
	{
		Bureaucrat alice("Alice", 2);
		std::cout << alice << std::endl;
		alice.incrementGrade();
		std::cout << alice << std::endl;
		alice.decrementGrade();
		std::cout << alice << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	try
	{
		Bureaucrat tooHigh("Too high", 0);
		std::cout << tooHigh << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Invalid grade: " << e.what() << std::endl;
	}

	try
	{
		Bureaucrat tooLow("Too low", 151);
		std::cout << tooLow << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Invalid grade: " << e.what() << std::endl;
	}

	try
	{
		Bureaucrat chief("Chief", 1);
		chief.incrementGrade();
	}
	catch (const std::exception &e)
	{
		std::cout << "Cannot increment grade 1: " << e.what() << std::endl;
	}
	return 0;
}
