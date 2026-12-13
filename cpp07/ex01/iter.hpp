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
#include <unistd.h>
template <typename T  , typename F>
void iter(T*ar  ,const size_t n , F function)
{
    for (size_t i = 0; i < n; i++)
    {
        function(ar[i]);
    }
}
#endif