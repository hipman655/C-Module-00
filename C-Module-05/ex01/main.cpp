#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

int main()
{
	Form taxForm("Tax form", 50, 25);
	Bureaucrat clerk("Clerk", 100);
	Bureaucrat manager("Manager", 40);

	std::cout << taxForm << std::endl;
	clerk.signForm(taxForm);
	manager.signForm(taxForm);
	std::cout << taxForm << std::endl;

	try
	{
		Form invalidForm("Invalid form", 0, 25);
		std::cout << invalidForm << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Cannot create form: " << e.what() << std::endl;
	}
	return 0;
}
