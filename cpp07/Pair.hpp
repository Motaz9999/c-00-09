/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Pair.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:13:56 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 14:27:41 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PAIR_HPP
#define PAIR_HPP
#include <iostream>
template <typename T, typename U>
class Pair
{
private:
    T _first;
    U _second;

public:
    Pair(const T &first, const U &second);
    Pair(const Pair &other);
    Pair &operator=(const Pair &other);
    ~Pair();

    T getFirst() const;
    U getSecond() const;

    void setFirst(const T &first);
    void setSecond(const U &first);
};
// Every single member function definition needs its own
// "template <typename T, typename U>" line immediately before it --
// there is no way to write it once for the whole class the way the
// class declaration above might suggest.
template <typename T, typename U>
Pair<T, U>::Pair(const Pair &other) : _first(other._first), _second(other._second)
{
}
template <typename T, typename U>
Pair<T, U>::Pair(const T &first, const U &second) : _first(first), _second(second)
{
}
template <typename T, typename U>
Pair<T, U> &Pair<T, U>::operator=(const Pair &other)
{
    if (this != &other)
    {
        _first = other._first;
        _second = other._second;
    }
    return *this;
}
template <typename T, typename U>
Pair<T, U>::~Pair()
{
}
template <typename T, typename U>
T Pair<T, U>::getFirst() const
{
    return _first;
}
template <typename T, typename U>
U Pair<T, U>::getSecond() const
{
    return _second;
}
template <typename T, typename U>
void Pair<T, U>::setFirst(const T &first)
{
    _first = first;
}
template <typename T, typename U>
void Pair<T, U>::setSecond(const U &second)
{
    _second = second;
}
template <typename T, typename U>
std::ostream &operator<<(std::ostream &out, const Pair<T, U> &pair)
{
    out << "(" << pair.getFirst() << ", " << pair.getSecond() << ")";
    return out;
}
#endif