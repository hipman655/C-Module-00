#include "PmergeMe.hpp"

#include <cerrno>
#include <climits>
#include <ctime>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

struct Node
{
	int value;
	std::size_t id;
};

struct Pair
{
	Node small;
	Node large;
};

static bool lessNode(const Node& left, const Node& right)
{
	return left.value < right.value;
}

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe& other) :
	_values(other._values)
{
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
	if (this != &other)
		_values = other._values;
	return *this;
}

PmergeMe::~PmergeMe()
{
}

template <typename Sequence>
static std::size_t findId(const Sequence& values, std::size_t id)
{
	for (std::size_t i = 0; i < values.size(); ++i)
	{
		if (values[i].id == id)
			return i;
	}
	return values.size();
}

template <typename Sequence>
static void binaryInsert(Sequence& values, const Node& value,
	std::size_t end)
{
	std::size_t first = 0;
	std::size_t last = end;
	while (first < last)
	{
		std::size_t middle = first + (last - first) / 2;
		if (lessNode(values[middle], value))
			first = middle + 1;
		else
			last = middle;
	}
	values.insert(values.begin() + first, value);
}

template <template <typename, typename> class Sequence>
static Sequence<Node, std::allocator<Node> > fordJohnsonSort(
	const Sequence<Node, std::allocator<Node> >& input)
{
	if (input.size() < 2)
		return input;

	Sequence<Node, std::allocator<Node> > highs;
	Sequence<Pair, std::allocator<Pair> > pairs;
	bool hasOddElement = input.size() % 2 != 0;
	Node oddElement;
	std::size_t pairedEnd = input.size();
	if (hasOddElement)
	{
		oddElement = input.back();
		--pairedEnd;
	}
	for (std::size_t i = 0; i < pairedEnd; i += 2)
	{
		Pair pair;
		if (lessNode(input[i], input[i + 1]))
		{
			pair.small = input[i];
			pair.large = input[i + 1];
		}
		else
		{
			pair.small = input[i + 1];
			pair.large = input[i];
		}
		pairs.push_back(pair);
		highs.push_back(pair.large);
	}

	Sequence<Node, std::allocator<Node> > sortedHighs =
		fordJohnsonSort<Sequence>(highs);
	Sequence<Pair, std::allocator<Pair> > sortedPairs;
	for (std::size_t i = 0; i < sortedHighs.size(); ++i)
	{
		std::size_t pairIndex = 0;
		while (pairIndex < pairs.size()
			&& pairs[pairIndex].large.id != sortedHighs[i].id)
			++pairIndex;
		sortedPairs.push_back(pairs[pairIndex]);
	}

	Sequence<Node, std::allocator<Node> > result;
	result.push_back(sortedPairs[0].small);
	for (std::size_t i = 0; i < sortedPairs.size(); ++i)
		result.push_back(sortedPairs[i].large);

	std::size_t pairCount = sortedPairs.size();
	std::size_t previousJacobsthal = 1;
	std::size_t jacobsthal = 3;
	while (previousJacobsthal < pairCount)
	{
		std::size_t upper = jacobsthal < pairCount
			? jacobsthal : pairCount;
		for (std::size_t index = upper; index > previousJacobsthal; --index)
		{
			std::size_t pendingIndex = index - 1;
			const Pair& pending = sortedPairs[pendingIndex];
			std::size_t bound = findId(result, pending.large.id);
			binaryInsert(result, pending.small, bound);
		}
		if (upper == pairCount)
			break;
		std::size_t nextJacobsthal = jacobsthal + 2 * previousJacobsthal;
		previousJacobsthal = jacobsthal;
		jacobsthal = nextJacobsthal;
	}
	if (hasOddElement)
		binaryInsert(result, oddElement, result.size());
	return result;
}

template <typename Sequence>
static void printValues(const Sequence& values)
{
	for (std::size_t i = 0; i < values.size(); ++i)
	{
		if (i != 0)
			std::cout << " ";
		std::cout << values[i].value;
	}
	std::cout << std::endl;
}

static double elapsedMicroseconds(std::clock_t start, std::clock_t finish)
{
	return static_cast<double>(finish - start) * 1000000.0 / CLOCKS_PER_SEC;
}

bool PmergeMe::parseArguments(int argc, char** argv)
{
	if (argc < 2)
		return false;
	for (int i = 1; i < argc; ++i)
	{
		std::istringstream argument(argv[i]);
		std::string token;
		while (argument >> token)
		{
			if (token.empty())
				return false;
			for (std::string::size_type j = 0; j < token.size(); ++j)
			{
				if (token[j] < '0' || token[j] > '9')
					return false;
			}
			errno = 0;
			char* end = 0;
			long value = std::strtol(token.c_str(), &end, 10);
			if (errno == ERANGE || end == token.c_str() || *end != '\0'
				|| value <= 0 || value > INT_MAX)
				return false;
			_values.push_back(static_cast<int>(value));
		}
	}
	return !_values.empty();
}

bool PmergeMe::sortAndDisplay() const
{
	std::vector<Node> original;
	for (std::size_t i = 0; i < _values.size(); ++i)
	{
		Node node;
		node.value = _values[i];
		node.id = i;
		original.push_back(node);
	}

	std::cout << "Before: ";
	printValues(original);
	std::clock_t vectorStart = std::clock();
	std::vector<Node> vectorInput(original);
	std::vector<Node> vectorSorted = fordJohnsonSort<std::vector>(vectorInput);
	std::clock_t vectorFinish = std::clock();
	std::clock_t dequeStart = std::clock();
	std::deque<Node> dequeInput;
	for (std::size_t i = 0; i < original.size(); ++i)
		dequeInput.push_back(original[i]);
	std::deque<Node> dequeSorted = fordJohnsonSort<std::deque>(dequeInput);
	std::clock_t dequeFinish = std::clock();

	std::cout << "After:  ";
	printValues(vectorSorted);
	std::cout << "Time to process a range of " << original.size()
		<< " elements with std::vector: "
		<< elapsedMicroseconds(vectorStart, vectorFinish) << " us"
		<< std::endl;
	std::cout << "Time to process a range of " << original.size()
		<< " elements with std::deque: "
		<< elapsedMicroseconds(dequeStart, dequeFinish) << " us"
		<< std::endl;
	if (vectorSorted.size() != dequeSorted.size())
	{
		std::cerr << "Error: sorting containers produced different sizes."
			<< std::endl;
		return false;
	}
	for (std::size_t i = 0; i < vectorSorted.size(); ++i)
	{
		if (vectorSorted[i].value != dequeSorted[i].value)
		{
			std::cerr << "Error: sorting containers produced different results."
				<< std::endl;
			return false;
		}
	}
	return true;
}
