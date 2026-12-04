/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice06.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:36:41 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/04 09:44:32 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

template <typename T, unsigned int N>
class FixedArray
{
private:
    T _data[N]; // ordinary array member -- N must be known at compile time
public:
    FixedArray()
    {
        for (unsigned int i = 0; i < N; i++)
        {
            _data[i] = T();
        }
    }
    T &operator[](unsigned int index)
    {
        return _data[index];
    }
    const T &operator[](unsigned int index) const
    {
        return _data[index];
    }
    unsigned int size() const
    {
        return N; // N is compile time constant
    }
};

int main()
{
    std::cout << "--- N is baked into the type at compile time ---" << std::endl;
    FixedArray<int, 5> small;
    for (unsigned int i = 0; i < small.size(); i++)
    {
        small[i] = static_cast<int>(i * i);
    }
    std::cout << "small.size() = " << small.size() << std::endl;

    for (unsigned int i = 0; i < small.size(); i++)
    {
        std::cout << "small[" << i << "] = " << small[i] << std::endl;
    }
    std::cout << "\n--- No dynamic allocation, no stored size variable needed ---" << std::endl;
    std::cout << "sizeof(FixedArray<int, 5>) = " << sizeof(FixedArray<int, 5>) << std::endl;
    std::cout << "sizeof(int) * 5 =            " << sizeof(int) * 5 << std::endl;
    std::cout << "They match exactly -- there is no hidden size field, because N" << std::endl;
    std::cout << "isn't runtime data at all. It's part of the type itself." << std::endl;

    std::cout << "\n--- Different N produces a genuinely different, unrelated type ---" << std::endl;
    FixedArray<int, 10> big;
    std::cout << "big.size() = " << big.size() << std::endl;
    std::cout << "FixedArray<int, 5> and FixedArray<int, 10> are as unrelated to" << std::endl;
    std::cout << "each other as FixedArray<int, 5> and FixedArray<double, 5> are." << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}