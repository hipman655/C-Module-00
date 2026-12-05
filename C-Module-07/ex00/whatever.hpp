#ifndef WHATEVER_HPP
#define WHATEVER_HPP

template <typename A>
void swap(A& first, A& second)
{
	A temporary = first;
	first = second;
	second = temporary;
}

template <typename B>
const B& min(const B& first, const B& second)
{
	return (first < second) ? first : second;
}

template <typename C>
const C& max(const C& first, const C& second)
{
	return (first > second) ? first : second;
}

#endif