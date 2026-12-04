/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice08.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:28:56 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/04 13:50:18 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>

template <typename T>
class Item
{
private:
    T _value;
    static int _count; // this for all obj have same type as the class instantiation
public:
    Item(const T &value) : _value(value)
    {
        _count++;
    }
    Item(const Item &other) : _value(other._value)
    {
        _count++;
    }
    ~Item()
    {
        _count--;
    }

    static int count() 
    {
        return _count;
    }
    // Friend defined INSIDE the class body. Each instantiation of
    // Item<T> gets its own ordinary, non-template operator<< --
    // the simplest C++98-safe way to give a friend access to
    // private members of a class template.
    friend std::ostream &operator<<(std::ostream &out, const Item &item)
    {
        out << "Item(" << item._value << ")"; // reads a PRIVATE member
        return out;
    }
};
// The static member's definition: ONE definition, in the header,
// repeated template<> prefix, defines the counter for EVERY Item<T>.
template <typename T>
int Item<T>::_count = 0;
int main()
{
    std::cout << "--- Each instantiation has its OWN static member ---" << std::endl;
    std::cout << "Item<int>::count()    = " << Item<int>::count() << std::endl;
    std::cout << "Item<double>::count() = " << Item<double>::count() << std::endl;
    Item<int> a(1);
    Item<int> b(2);
    Item<double> c(3.5);

    std::cout << "after creating two Item<int> and one Item<double>:" << std::endl;
    std::cout << "Item<int>::count()    = " << Item<int>::count() << std::endl;
    std::cout << "Item<double>::count() = " << Item<double>::count() << std::endl;
    {
        Item<int> temp(a); // copy
        std::cout << "inside a scope with a copy: Item<int>::count() = "
                  << Item<int>::count() << std::endl;
    }
    std::cout << "after the copy is destroyed: Item<int>::count() = "
              << Item<int>::count() << std::endl;

    std::cout << "\n--- Friend operator<< reading a private member ---" << std::endl;
    std::cout << a << " " << b << " " << c << std::endl;

    Item<std::string> s("text");
    std::cout << s << std::endl;
    std::cout << "Item<std::string>::count() = " << Item<std::string>::count() << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}