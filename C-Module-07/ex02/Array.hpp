#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdexcept>

template <typename T>
class Array
{
public:
	Array() : _elements(0), _size(0)
	{
	}

	explicit Array(unsigned int size) : _elements(new T[size]()), _size(size)
	{
	}

	Array(const Array& other) : _elements(0), _size(other._size)
	{
		if (_size == 0)
			return;
		_elements = new T[_size]();
		try
		{
			for (unsigned int index = 0; index < _size; ++index)
				_elements[index] = other._elements[index];
		}
		catch (...)
		{
			delete[] _elements;
			throw;
		}
	}

	~Array()
	{
		delete[] _elements;
	}

	Array& operator=(const Array& other)
	{
		if (this != &other)
		{
			Array copy(other);
			T* oldElements = _elements;
			_elements = copy._elements;
			copy._elements = oldElements;

			unsigned int oldSize = _size;
			_size = copy._size;
			copy._size = oldSize;
		}
		return *this;
	}

	T& operator[](unsigned int index)
	{
		if (index >= _size)
			throw std::out_of_range("Array index out of bounds");
		return _elements[index];
	}

	const T& operator[](unsigned int index) const
	{
		if (index >= _size)
			throw std::out_of_range("Array index out of bounds");
		return _elements[index];
	}

	unsigned int size() const
	{
		return _size;
	}

private:
	T* _elements;
	unsigned int _size;
};

#endif