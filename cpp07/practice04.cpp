/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice04.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:19:14 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 12:47:39 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Box.hpp"
#include "Wrapper.hpp"
#include <iostream>
#include <string>
int main()
{
    std::cout << "--- Approach A: explicit instantiation (Box.cpp) ---" << std::endl;
    Box<int> bi(42);
    Box<double> bd(3.14);
    std::cout << "Box<int>.get()    = " << bi.get() << std::endl;
    std::cout << "Box<double>.get() = " << bd.get() << std::endl;
    bi.set(7);
    std::cout << "Box<int> after set(7) = " << bi.get() << std::endl;
    // Box<char> bc('x'); // would COMPILE but fail to LINK: Box.cpp only
    //                    // instantiated Box<int> and Box<double>.

    std::cout << "\n--- Approach B: .tpp included at the bottom of the header ---" << std::endl;
    Wrapper<std::string> ws("any type works here");
    Wrapper<char> wc('x');
    std::cout << "Wrapper<std::string>.get() = " << ws.get() << std::endl;
    std::cout << "Wrapper<char>.get()        = " << wc.get() << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}