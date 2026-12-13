/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 20:41:54 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/13 21:00:17 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef>

template <typename T, typename F>
void iter(T *ar, const std::size_t n, F function)
{
    if (!ar)
        return;
    for (std::size_t i = 0; i < n; i++)
    {
        function(ar[i]);
    }
}

#endif