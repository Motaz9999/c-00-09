/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:49:24 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/13 22:29:45 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <cstddef>
#include <exception>
template <typename T>
class Array
{
private:
    unsigned int _size;
    T *_data;

public:
    Array(); //:_data(NULL) , _size(0)
    Array(unsigned int size);
    Array(const Array<T> &other);
    ~Array();
    Array<T> &operator=(const Array<T> &other);
    // ok the []
    //  to access the element
    T &operator[](unsigned int index);             // first it return the element as non const
    const T &operator[](unsigned int index) const; // useed with const arrays
    class OutOfBoundsException : public std::exception
    {
    public:
        virtual const char *what() const throw(); // over ride it
    };
    unsigned int size() const;
};

#include "Array.tpp"

#endif