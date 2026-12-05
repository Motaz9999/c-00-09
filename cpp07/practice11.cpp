/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice11.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 10:17:00 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/05 12:58:28 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Array.hpp"
#include <iostream>
#include <string>
void printConst(const Array<int> &arr)
{
    std::cout << "  const access, arr[1] = " << arr[1] << std::endl;
}

int main()
{
    std::cout << "--- Empty array ---" << std::endl;
    Array<int> empty;
    std::cout << "empty.size() = " << empty.size() << std::endl;

    try
    {
        std::cout << empty[0] << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cout << "  empty[0] threw: " << e.what() << std::endl;
    }

    std::cout << "\n--- Array(n): every element value-initialized ---" << std::endl;
    Array<int> a(5);
    for (unsigned int i = 0; i < a.size(); i++)
    {
        std::cout << "a[" << i << "] = " << a[i] << std::endl;
    }

    std::cout << "\n--- Writing, then bounds checking ---" << std::endl;
    for (unsigned int i = 0; i < a.size(); i++)
    {
        a[i] = static_cast<int>((i + 1) * 10);
    }

    try
    {
        a[5] = 99;
    }
    catch (const std::exception &e)
    {
        std::cout << "  a[5] threw: " << e.what() << std::endl;
    }

    printConst(a);

    std::cout << "\n--- Deep copy: the copy owns its own storage ---" << std::endl;
    Array<int> b(a);
    b[0] = 99;
    std::cout << "a[0] = " << a[0] << "  (unchanged)" << std::endl;
    std::cout << "b[0] = " << b[0] << "  (changed only in the copy)" << std::endl;

    std::cout << "\n--- Assignment, including self-assignment ---" << std::endl;
    Array<int> c(2);
    c = a;
    c[1] = -1;
    std::cout << "c.size() = " << c.size() << ", c[1] = " << c[1]
              << ", a[1] = " << a[1] << std::endl;
    c = c;
    std::cout << "after c = c: c.size() = " << c.size() << ", c[1] = " << c[1] << std::endl;

    std::cout << "\n--- Works with class types too ---" << std::endl;
    Array<std::string> words(3);
    words[0] = "templates";
    words[2] = "arrays";
    Array<std::string> wordsCopy(words);
    wordsCopy[0] = "changed";
    std::cout << "words[0] = \"" << words[0] << "\", words[1] = \"" << words[1]
              << "\" (default-constructed), wordsCopy[0] = \"" << wordsCopy[0] << "\"" << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}