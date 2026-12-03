#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>

int main()
{
	Bureaucrat director("Director", 1);
	Bureaucrat junior("Junior", 140);
	ShrubberyCreationForm shrubbery("garden");
	RobotomyRequestForm robotomy("Bender");
	PresidentialPardonForm pardon("Arthur Dent");

	director.executeForm(shrubbery);
	junior.signForm(shrubbery);
	junior.executeForm(shrubbery);
	director.executeForm(shrubbery);

	director.signForm(robotomy);
	director.executeForm(robotomy);

	director.signForm(pardon);
	director.executeForm(pardon);

	try
	{
		ShrubberyCreationForm invalidShrubbery("missing-directory/tree");
		director.signForm(invalidShrubbery);
		director.executeForm(invalidShrubbery);
	}
	catch (const std::exception &e)
	{
		std::cout << "Unexpected error: " << e.what() << std::endl;
	}
	return 0;
}
