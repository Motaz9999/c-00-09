/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:58:24 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 08:37:15 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

class Unknown : public Base
{
};

int main(void)
{
    std::srand(static_cast<unsigned int>(std::time(NULL))); // we want each time new value base on the current time of ruining
    // must be in main so not each time we get the same value from generate

    std::cout << "=== 1. Explicit A / B / C Tests ===" << std::endl;
    Base *a = new A();
    Base *b = new B();
    Base *c = new C();

    std::cout << "A -> ptr: ";
    identify(a);
    std::cout << "A -> ref: ";
    identify(*a);

    std::cout << "B -> ptr: ";
    identify(b);
    std::cout << "B -> ref: ";
    identify(*b);

    std::cout << "C -> ptr: ";
    identify(c);
    std::cout << "C -> ref: ";
    identify(*c);

    delete a;
    delete b;
    delete c;

    std::cout << "\n=== 2. Random generate() Tests ===" << std::endl;
    for (int i = 0; i < 9; i++)
    {
        Base *obj = generate();
        std::cout << "Test " << i << " ptr: ";
        identify(obj);
        std::cout << "Test " << i << " ref: ";
        identify(*obj);
        delete obj;
    }

    std::cout << "\n=== 3. Edge Cases (NULL & Unknown) ===" << std::endl;
    Base *nullPtr = NULL;
    std::cout << "NULL ptr    : ";
    identify(nullPtr);

    Unknown u;
    std::cout << "Unknown ptr : ";
    identify(&u);
    std::cout << "Unknown ref : ";
    identify(u);

    return 0;
}
