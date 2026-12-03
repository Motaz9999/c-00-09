/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Wrapper.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:41:24 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 12:48:04 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WRAPPER_HPP
#define WRAPPER_HPP
// Approach B: declarations here, definitions in Wrapper.tpp, which
// this header includes at its very bottom. Any file that includes
// Wrapper.hpp therefore sees the full definitions.
template <typename T>
class Wrapper
{
    private:
    T _value;
    public:
    Wrapper(const T& value);
    T get() const ;
};
#include "Wrapper.tpp"
#endif