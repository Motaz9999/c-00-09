/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice05.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:27:51 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 14:28:18 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Pair.hpp"

#include <string>

#include <iostream>

int main()
{
    Pair<int, std::string> p1(42, "hello");
    std::cout << "p1 = " << p1 << std::endl;

    Pair<double, char> p2(3.14, 'x');
    std::cout << "p2 = " << p2 << std::endl;

    p1.setFirst(100);
    std::cout << "p1 after setFirst(100) = " << p1 << std::endl;

    Pair<std::string, std::string> p3("key", "value");
    std::cout << "p3 = " << p3 << std::endl;

    return 0;
}
