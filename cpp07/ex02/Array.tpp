/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.tpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:59:25 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/13 22:35:15 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_TPP
#define ARRAY_TPP

// Array(); //:_data(NULL) , _size(0)
// Array(unsigned int size);
// Array(const Array<T> &other);
// Array<T>& operator=(const Array<T> &other);
// //ok the []
// // to access the element
// T& operator[](unsigned int index);//first it return the element as non const
// const T& operator[](unsigned int index); //useed with const arrays
// class OutOfBoundException : public std::exception
// {
//     virtual const char *what() const throw();//over ride it
// };
// const int size() const;

template <typename T>
Array<T>::Array() : _size(0), _data(NULL)
{
}
template <typename T>
Array<T>::Array(unsigned int size) : _size(size), _data(_size > 0 ? new T[_size]() : NULL)
{
}

template <typename T>
Array<T>::Array(const Array<T> &other) : _size(other._size), _data(NULL)
{
    // make new array by copying other array
    if (_size > 0)
    {
        _data = new T[_size]();
        try
        {

            for (unsigned int i = 0; i < _size; i++)
            {
                _data[i] = other._data[i];
            }
        }
        catch (...)
        {
            delete[] _data;
            throw;
        }
    }
}

template <typename T>
Array<T> &Array<T>::operator=(const Array<T> &other)
{
    if (this != &other)
    {
        T *newData = NULL;
        if (other._size > 0)
        { // ok now we must

            newData = new T[other._size](); // watch out for throwing error from the []
            try
            {
                for (unsigned int i = 0; i < other._size; i++)
                {
                    newData[i] = other._data[i];
                }
            }
            catch (...)
            {
                delete[] newData;
                throw;
            }
        }
        _size = other._size;
        delete[] _data;
        _data = newData;
    }
    return *this;
}
template <typename T>
T &Array<T>::operator[](unsigned int index)
{
    if (index >= _size)
    {
        throw Array<T>::OutOfBoundsException();
    }
    return _data[index];
}

template <typename T>
const T &Array<T>::operator[](unsigned int index) const
{
    if (index >= _size)
    {
        throw Array<T>::OutOfBoundsException();
    }
    return _data[index];
}

template <typename T>
const char *Array<T>::OutOfBoundsException::what() const throw()
{
    return "Array index out of bounds";
}
template <typename T>
unsigned int Array<T>::size() const
{
    return _size;
}
template <typename T>
Array<T>::~Array()
{
    delete[] _data;
}
#endif