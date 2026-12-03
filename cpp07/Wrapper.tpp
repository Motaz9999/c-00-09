/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Wrapper.tpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:43:26 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 12:45:35 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WRAPPER_TPP
#define WRAPPER_TPP
template <typename T>
Wrapper<T>::Wrapper(const T &value) : _value(value)
{
}
template <typename T>
T Wrapper<T>::get() const 
{ return _value; }
#endif