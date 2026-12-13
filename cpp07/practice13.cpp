/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice13.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:54:48 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/13 20:26:59 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Whatever.hpp"
#include <iostream>
#include <cstddef>

// a type whose ordering looks only at 'key' , so two diff objs
// can compare as equal -- which lets us see which one min/max return
struct Tagged
{
    int key;
    const char *name;
    bool operator<(const Tagged &o) const
    {
        return key < o.key;
    }
    bool operator>(const Tagged &o) const
    {
        return key > o.key;
    }
};

void printInt(int value)
{
    std::cout << value << " ";
}
template <typename T>
void printConstRef(const T &ref)
{
    std::cout << ref << " ";
}

// Arrays passed BY REFERENCE keep their size in the type, so N can be
// deduced -- no separate length argument to get wrong.
template <typename T, size_t N, typename F>
void iterArray(T (&array)[N], F fun)
{
    for (size_t i = 0; i < N; i++)
    {
        fun(array[i]);
    }
}

template <typename T, typename F>
void iter(T *array, size_t len, F fun)
{
    for (size_t i = 0; i < len; i++)
    {
        fun(array[i]);
    }
}

int main()
{
    std::cout << "--- swap, min, max on ints (qualified with :: ) ---" << std::endl;
    int a = 2;
    int b = 3;
    ::swap(a, b);
    std::cout << "after ::swap: a=" << a << " b=" << b << std::endl;
    std::cout << "::min(a, b) = " << ::min(a, b) << std::endl;
    std::cout << "::max(a, b) = " << ::max(a, b) << std::endl;
    std::cout << "\n--- Equal values: the SECOND argument is returned ---" << std::endl;
    Tagged first = {5, "first"};
    Tagged second = {5, "second"};
    std::cout << "::min(first, second) returned: " << ::min(first, second).name << std::endl;
    std::cout << "::max(first, second) returned: " << ::max(first, second).name << std::endl;
    std::cout << "::min(second, first) returned: " << ::min(second, first).name << std::endl;
    std::cout << "\n--- iter on a NON-const array ---" << std::endl;

    int numbers[] = {1, 2, 3};
    iter(numbers, 3, printInt);
    std::cout << std::endl;

    std::cout << "\n--- iter on a const array, const-correct callback ---" << std::endl;
    const int fixed[] = {4, 5, 6};
    iter(fixed, 3, printConstRef<int>);
    std::cout << std::endl;
    std::cout << "\n--- iterArray: N deduced from the array's type ---" << std::endl;
    iterArray(numbers, printInt);
    std::cout << std::endl;
    iterArray(fixed, printConstRef<int>);
    std::cout << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}