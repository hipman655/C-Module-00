#include <iostream>
#include <stack>
#include "MutantStack.hpp"

int main()
{
	MutantStack<int> values;
	values.push(5);
	values.push(17);
	std::cout << "Top: " << values.top() << std::endl;
	values.pop();
	values.push(3);
	values.push(5);
	values.push(737);
	values.push(0);
	std::cout << "Size: " << values.size() << std::endl;

	std::cout << "Forward iteration:" << std::endl;
	for (MutantStack<int>::iterator it = values.begin();
		it != values.end(); ++it)
		std::cout << *it << std::endl;

	std::cout << "Reverse iteration:" << std::endl;
	for (MutantStack<int>::reverse_iterator it = values.rbegin();
		it != values.rend(); ++it)
		std::cout << *it << std::endl;

	const MutantStack<int>& constValues = values;
	std::cout << "Const iteration:";
	for (MutantStack<int>::const_iterator it = constValues.begin();
		it != constValues.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;

	std::stack<int> copiedStack(values);
	std::cout << "Copied stack top: " << copiedStack.top() << std::endl;
	return 0;
}
