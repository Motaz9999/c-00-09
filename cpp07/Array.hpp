/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 10:18:16 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/05 12:51:03 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_HPP
#define ARRAY_HPP
#include <exception>
#include <cstddef>

// so it take t as a size or what ,or type or take as fixed array?
// this is generic array with diff sizes so one type parameter <int> , <double>
//...
template <typename T>
class Array
{
private:
    unsigned int _size;
    T *_data; // ptr to heap location of element made from T type

public:
    class OutOfBoundsException : public std::exception
    {
    public:
        virtual const char *what() const throw(); // for custom error so [] can use it
    };
    Array();                  // empty and btw def value is 0
    Array(unsigned int size); // size is how many elements //btw
    Array(const Array<T> &other);
    Array<T> &operator=(const Array<T> &other); // btw this is free old
    ~Array();                                   // ocf
    T &operator[](unsigned int index);                   // return the element in the index if it within the size
                                                // if it not found throw out-of-range
                                                //  ok here we also must have conversion constructor and copy assign operator
                                                //  as template to other types
    const T &operator[](unsigned int index) const;       // this is for const overload
    // template <typename U>
    // Array(const Array<U> &other);
    // template <typename U>
    // Array &operator=(const Array<U> &other); // free old elements //maybe later

    unsigned int size() const; // return size
};
#include "Array.tpp"
#endif