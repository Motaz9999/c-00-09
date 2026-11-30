/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:52:08 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 07:53:10 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BASE_HPP
#define BASE_HPP
class Base
{
    public:
        virtual ~Base();
};

Base    *generate(void);
void    identify(Base *p);
void    identify(Base &p);

#endif