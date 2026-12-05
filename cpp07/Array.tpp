/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.tpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:52:22 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/05 13:01:23 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

template <typename T>
const char *Array<T>::OutOfBoundsException::what() const throw()
{
    return "Array index out of bounds";
}

template <typename T>
Array<T>::Array() : _size(0), _data(new T[0])
{
}

template <typename T>
Array<T>::Array(unsigned int size) : _size(size), _data(new T[size]())
{
}

// this a copy const so its copy the item form 1 to another
// but must be checked first
template <typename T>
Array<T>::Array(const Array<T> &other) : _size(0), _data(NULL)
{
    *this = other;
}

// dont forget to free
template <typename T>
Array<T> &Array<T>::operator=(const Array<T> &other)
{
    if (this != &other)
    {
        T *newData = NULL;
        if (other.size() > 0)
        {
            newData = new T[other.size()];
            try
            {
                for (unsigned int i = 0; i < other.size(); i++)
                {
                    newData[i] = other._data[i];
                }
            }
            catch (...) // catch anything
            {
                // error happen when we assign or malloc new data so we delete it (its ok if null)
                delete[] newData;
                throw; // throw to caller
            }
            // now we have the data full so we do this
            delete[] _data;
            _data = newData;
            _size = other.size();
        }
    }
    return *this;
}

template <typename T>
T &Array<T>::operator[](unsigned int index)
{
    if (index >= _size)
        throw Array<T>::OutOfBoundsException();
    return _data[index];
}

template <typename T>
const T &Array<T>::operator[](unsigned int index) const
{
    if (index >= _size)
        throw Array<T>::OutOfBoundsException();
    return _data[index];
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
