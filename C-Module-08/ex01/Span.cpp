#include "Span.hpp"

#include <algorithm>
#include <stdexcept>

Span::Span(unsigned int capacity) : _capacity(capacity), _numbers()
{
}

Span::Span(const Span& other)
	: _capacity(other._capacity), _numbers(other._numbers)
{
}

Span& Span::operator=(const Span& other)
{
	if (this != &other)
	{
		_capacity = other._capacity;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span()
{
}

void Span::addNumber(int number)
{
	if (_numbers.size() >= _capacity)
		throw std::length_error("Span is full");
	_numbers.push_back(number);
}

unsigned int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers to find a span");

	std::vector<int> sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());

	long long shortest = static_cast<long long>(sorted[1]) - sorted[0];
	for (std::vector<int>::size_type index = 2; index < sorted.size(); ++index)
	{
		long long difference =
			static_cast<long long>(sorted[index]) - sorted[index - 1];
		if (difference < shortest)
			shortest = difference;
	}
	return static_cast<unsigned int>(shortest);
}

unsigned int Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers to find a span");

	std::vector<int>::const_iterator smallest =
		std::min_element(_numbers.begin(), _numbers.end());
	std::vector<int>::const_iterator largest =
		std::max_element(_numbers.begin(), _numbers.end());
	long long difference =
		static_cast<long long>(*largest) - static_cast<long long>(*smallest);
	return static_cast<unsigned int>(difference);
}
