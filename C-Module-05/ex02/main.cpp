#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int main()
{
	try
	{
		Bureaucrat president("President", 1);
		ShrubberyCreationForm shrubbery("garden");
		RobotomyRequestForm robotomy("Bender");
		PresidentialPardonForm pardon("Arthur Dent");
		president.signForm(shrubbery);
		president.executeForm(shrubbery);
		president.signForm(robotomy);
		president.executeForm(robotomy);
		president.signForm(pardon);
		president.executeForm(pardon);
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	return 0;
}
