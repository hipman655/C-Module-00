#ifndef SPAN_HPP
#define SPAN_HPP

#include <stdexcept>
#include <vector>

class Span
{
public:
	explicit Span(unsigned int capacity);
	Span(const Span& other);
	Span& operator=(const Span& other);
	~Span();

	void addNumber(int number);

	template <typename InputIterator>
	void addNumbers(InputIterator first, InputIterator last)
	{
		std::vector<int> additions;
		for (; first != last; ++first)
			additions.push_back(*first);

		if (additions.size() > _capacity - _numbers.size())
			throw std::length_error("Span is full");
		_numbers.insert(_numbers.end(), additions.begin(), additions.end());
	}

	unsigned int shortestSpan() const;
	unsigned int longestSpan() const;

private:
	unsigned int _capacity;
	std::vector<int> _numbers;
};

#endif
