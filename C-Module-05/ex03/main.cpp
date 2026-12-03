#include "Intern.hpp"
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include <iostream>

static void runForm(Intern &intern, Bureaucrat &bureaucrat,
					const std::string &formName, const std::string &target)
{
	AForm *form = 0;
	try
	{
		form = intern.makeForm(formName, target);
		bureaucrat.signForm(*form);
		bureaucrat.executeForm(*form);
	}
	catch (const std::exception &e)
	{
		std::cout << "Could not create \"" << formName << "\": "
				  << e.what() << std::endl;
	}
	delete form;
}

int main()
{
	Intern intern;
	Bureaucrat director("Director", 1);

	runForm(intern, director, "shrubbery creation", "garden");
	runForm(intern, director, "robotomy request", "Bender");
	runForm(intern, director, "presidential pardon", "Arthur Dent");
	runForm(intern, director, "unknown form", "Nobody");
	return 0;
}
