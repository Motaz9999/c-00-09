/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice12.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:12:26 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/05 14:27:49 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <cstddef>

template <typename T, typename F>
void iter(T* array, size_t length, F function)
{
    for (size_t i = 0; i < length; i++)
        function(array[i]);
}


void printInt(int value)
{
    std::cout << value << " ";
}

void printString(const std::string &value)
{
    std::cout << "\"" << value << "\" ";
}

template <typename T>
void increment(T &value)
{
    value++;
}
// T appears ONLY in the return type here -- nowhere in the parameter
// list. The compiler has no argument to deduce T FROM, so a call must
// always specify it explicitly.
template <typename T>
T getDefaultValue()
{
    return T();
}

int main()
{
    std::cout << "--- iter() over an int array ---" << std::endl;
    int numbers[] = {1, 2, 3, 4, 5};
    iter(numbers, 5, printInt);
    std::cout << std::endl;

    std::cout << "\n--- iter() over a std::string array ---" << std::endl;
    std::string words[] = {"generic", "programming", "with", "templates"};
    iter(words, 4, printString);
    std::cout << std::endl;
    std::cout << "\n--- iter() modifying elements in place ---" << std::endl;
    iter(numbers, 5, increment<int>); // explicit instantiation: passing a
                                      // template function BY NAME as a
                                      // value requires picking exactly
                                      // one instantiation of it first.
    iter(numbers, 5, printInt);
    std::cout << std::endl;
    std::cout << "\n--- A template function with no deducible type ---" << std::endl;
    // getDefaultValue(); // would NOT compile: nothing in the (empty)
    //                    // argument list tells the compiler what T is.
    std::cout << "getDefaultValue<int>() = " << getDefaultValue<int>() << std::endl;
    std::cout << "getDefaultValue<double>() = " << getDefaultValue<double>() << std::endl;
    std::cout << "getDefaultValue<std::string>() = \"" << getDefaultValue<std::string>() << "\"" << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}