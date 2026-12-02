/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice01.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:12:19 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/02 12:25:14 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cstring>
#include <string>

template <typename T>
T myMax(T a, T b)
{
    return (a > b) ? a : b;
}

template <typename T>
void mySwap(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}
const char *myMax(const char *s1, const char *s2)
{
    return (std::strcmp(s1, s2) > 0) ? s1 : s2;
}
int main()
{
    std::cout << "--- Type deduction: the compiler infers T automatically ---" << std::endl;
    std::cout << "myMax(3, 7) = " << myMax(3, 7) << std::endl;         // T deduced as int
    std::cout << "myMax(3.5, 2.1) = " << myMax(3.5, 2.1) << std::endl; // as double
    std::cout << "\n--- Explicit instantiation: forcing T when deduction can't decide ---" << std::endl;
    // myMax(3, 7.5); // would NOT compile: the compiler would need to
    //                // deduce T as BOTH int and double from the two
    //                // arguments -- deduction fails on the conflict.
    // but u can use template <typename T , typename U>  aw
    std::cout << "myMax<double>(3, 7.5) = " << myMax<double>(3, 7.5) << std::endl; // here we decide the fun just take double T act as double

    std::cout << "\n--- Overloading: a non-template match wins over instantiating the template ---" << std::endl;
    const char *s1 = "apple";
    const char *s2 = "banana";
    std::cout << "myMax(\"apple\", \"banana\") = " << myMax(s1, s2) << std::endl;
    std::cout << "Uses strcmp, not pointer comparison -- the compiler prefers the" << std::endl;
    std::cout << "exact \'non-template\' overload above over instantiating the template." << std::endl;

    std::cout << "\n--- A generic swap() ---" << std::endl;
    int x = 1, y = 2;
    std::cout << "Before swap: x=" << x << " y=" << y << std::endl;
    mySwap(x, y);
    std::cout << "After swap:  x=" << x << " y=" << y << std::endl;
    std::string s = "hello";
    std::string t = "world";
    std::cout << "mySwap also works on std::string: before s=" << s << " t=" << t << std::endl;

    mySwap(s, t);
    std::cout << "mySwap also works on std::string: after s=" << s << " t=" << t << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}