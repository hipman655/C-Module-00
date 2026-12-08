#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>

class PmergeMe
{
public:
	bool parseArguments(int argc, char** argv);
	bool sortAndDisplay() const;

private:
	std::vector<int> _values;
};

#endif
