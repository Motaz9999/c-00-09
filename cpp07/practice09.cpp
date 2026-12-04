/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice09.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:16:32 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/04 16:34:46 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
template <typename T>
class Wrapper
{
private:
    T _value;

public:
    Wrapper(const T &value) : _value(value)
    {
        std::cout << "  [Wrapper] ordinary constructor" << std::endl;
    }
    Wrapper(const Wrapper<T> &other) : _value(other._value)
    {
        std::cout << "  [Wrapper] copy constructor (non-template)" << std::endl;
    }
    // A MEMBER TEMPLATE: a converting constructor from Wrapper<U>
    // for ANY other type U. It is never, by definition, a copy
    // constructor -- a copy constructor takes the class's own type.
    template <typename U>
    Wrapper(const Wrapper<U> &other) : _value(static_cast<T>(other.get()))
    {
        std::cout << "  [Wrapper] converting constructor (member template)" << std::endl;
    }

    Wrapper &operator=(const Wrapper<T> &other)
    {
        std::cout << "  [Wrapper] copy assignment (non-template)" << std::endl;
        if (this != &other)
            _value = other._value;
        return *this;
    }

    template <typename U>
    Wrapper &operator=(const Wrapper<T> &other)
    {
        std::cout << "  [Wrapper] copy assignment (template)" << std::endl;
        if (this != &other)
            _value = static_cast<T>(other.get());
        return *this;
    }
    T get() const { return _value; }
};

// only a member  template -- No user-written copy constructor.
template <typename T>
class OnlyTemplateCtor
{

private:
    T _value;

public:
    OnlyTemplateCtor(const T &value) : _value(value) {}
    template <typename U>
    OnlyTemplateCtor(const OnlyTemplateCtor<U> &other) : _value(other.get())
    {
        std::cout << "  [OnlyTemplateCtor] member-template constructor ran" << std::endl;
    } // no normall copy const

    T get() const { return _value; }
};
int main()
{
    std::cout << "---Same-type copy : the real copy constructor is used---" << std::endl;
    Wrapper<int> a(42);
    Wrapper<int> b(a);
    std::cout << "\n--- Different type: the member template is used ---" << std::endl;
    Wrapper<double> c(a);
    std::cout << "  c.get() = " << c.get() << std::endl;
    std::cout << "\n--- Narrowing through the converting constructor ---" << std::endl;
    Wrapper<double> pi(3.99);
    Wrapper<int> truncated(pi);
    std::cout << "  truncated.get() = " << truncated.get() << std::endl;

    std::cout << "\n--- Assignment uses the non-template operator= ---" << std::endl;
    Wrapper<int> d(0);
    d = a;  // now d have same value as a
    d = pi; // same here but use the template

    std::cout << "\n--- A member template does NOT suppress the implicit copy constructor ---" << std::endl;
    OnlyTemplateCtor<int> x(5);
    OnlyTemplateCtor<int> y(x); // same type: compiler-generated copy ctor, NOT the template cus no other type was used

    std::cout << "  y.get() = " << y.get() << " (no template message above: the" << std::endl;
    std::cout << "  compiler still generated its own copy constructor)" << std::endl;
    OnlyTemplateCtor<double> z(x); // different type: the template runs
    std::cout << "  z.get() = " << z.get() << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}