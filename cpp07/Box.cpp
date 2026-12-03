/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Box.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:38:47 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 12:41:01 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Box.hpp"
template <typename T>
Box<T>::Box(const T &value) : _value(value)
{
}
template <typename T>
T Box<T>::get() const
{
    return _value;
}

template <typename T>
void Box<T>::set(const T &value)
{
    _value = value;
}

// Explicit instantiation definitions: "generate the complete code for
// Box<int> and Box<double> RIGHT HERE, in this translation unit."
template class Box<int>;
template class Box<double>;