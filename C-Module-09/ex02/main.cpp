#include "PmergeMe.hpp"

#include <iostream>

int main(int argc, char** argv)
{
	PmergeMe sorter;
	if (!sorter.parseArguments(argc, argv))
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}
	if (!sorter.sortAndDisplay())
		return 1;
	return 0;
}
