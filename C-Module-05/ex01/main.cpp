#include "Bureaucrat.hpp"
#include "Form.hpp"

int main()
{
	try
	{
		Bureaucrat alice("Alice", 40);
		Form form("Tax form", 50, 25);
		std::cout << form << std::endl;
		alice.signForm(form);
		std::cout << form << std::endl;
	}
	catch (const std::exception &exception) { std::cout << exception.what() << std::endl; }
	return 0;
}
