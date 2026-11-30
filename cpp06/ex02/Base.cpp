/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:03:43 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 08:36:37 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>

Base::~Base()
{
}

// make obj from sons randomly
// we need 3 values
// from zero - 2
// soo when we return value we
Base *generate(void)
{
    int random = std::rand() % 3; // any number / 3   have always remain of 0,1,2
    switch (random)
    {
    case 0:
        return dynamic_cast<Base *>(new A()); // upcasting it happen auto from the lang but i right here to remember
    case 1:
        return dynamic_cast<Base *>(new B());
    default:
        return dynamic_cast<Base *>(new C());
    }
}

// here is ptr so it can be check to null
void identify(Base *p)
{
    // we wanna know the type by see what will be null
    if (dynamic_cast<A *>(p) != NULL)
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B *>(p) != NULL)
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C *>(p) != NULL)
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown" << std::endl;
}
// here it throws error
// use try and catch here
void identify(Base &p)
{
    try
    {
        (void)dynamic_cast<A &>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch (const std::exception &)
    {
    }

    try
    {
        (void)dynamic_cast<B &>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (const std::exception &)
    {
    }

    try
    {
        (void)dynamic_cast<C &>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (const std::exception &)
    {
    }

    std::cout << "Unknown" << std::endl;
}