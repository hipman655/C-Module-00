#include "Intern.hpp"
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include <iostream>

int main()
{
	Intern intern;
	AForm *form = 0;
	try
	{
		form = intern.makeForm("robotomy request", "Bender");
		Bureaucrat bureaucrat("Director", 1);
		bureaucrat.signForm(*form);
		bureaucrat.executeForm(*form);
		delete form;
		form = 0;
		intern.makeForm("unknown form", "Nobody");
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
		delete form;
	}
	return 0;
}
