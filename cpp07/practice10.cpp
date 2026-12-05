/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice10.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 09:13:06 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/05 09:31:59 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <list>
#include <string>

//' container::const_iterator' depends on the template parameter
// so the compiler know while reading this template , whether it names a
// TYPE or a static data member. 'typename' tells it: a type

// this is function template
template <typename Container>
void printFirst(const Container &c)
{
    typename Container::const_iterator it = c.begin();
    if (it != c.end())
        std::cout << "first element : " << *it << std::endl;
}

template <typename T>
class Base
{
protected:
    T value;

public:
    Base(const T &v) : value(v)
    {
    }
    void hello() const
    {
        std::cout << "Base<T>::hello(), value = " << value << std::endl;
    }
};

template <typename T>
class Derived : public Base<T>
{
protected:
    using Base<T>::value; // must defin the value again here to be sure that its from the same type
                          // btw 3thd fix   // keeps 'value' protected, not public
public:
    Derived(const T &v) : Base<T>(v)
    {
    }
    void show() const
    {
        // 'value' and 'hello' live in a DEPENDENT base class, so
        // unqualified names are not looked up there. Three fixes:
        std::cout << "this->value = " << this->value << std::endl; // 1) this->
        Base<T>::hello();                                          // 2) Base<T>::
    }
    void showWithUsing() const
    {
        std::cout << "value (via using) = " << value << std::endl; // 3) using-declaration up
    }
};
int main()
{
    std::cout << "--- typename: telling the compiler a dependent name is a type ---" << std::endl;
    std::vector<int> numbers;
    numbers.push_back(10);
    numbers.push_back(20);
    printFirst(numbers);

    std::list<std::string> words;
    words.push_back("dependent");
    printFirst(words);

    std::cout << "\n--- Members of a dependent base need this -> or Base<T>:: ---" << std::endl;
    Derived<int> d(99);
    d.show();
    d.showWithUsing();
    std::cout << "\n--- End of program ---" << std::endl;

    return 0;
}