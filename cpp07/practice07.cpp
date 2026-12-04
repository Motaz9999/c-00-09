/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice07.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 11:30:01 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/04 12:16:20 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <deque>
#include <stack>
#include <cstddef>

// a class template with a default template argument. if the callerr omit the second
// argument , container is std::vector<T>
template <typename T, typename Container = std::vector<T> >
class SimpleStack
{
private:
    Container _data;

public:
    void push(const T &value)
    {
        _data.push_back(value);
    }
    void pop()
    {
        _data.pop_back();
    }
    const T &top() const
    {
        return _data.back();
    }
    size_t size() const
    {
        return _data.size();
    }
};

int main()
{
    std::cout << "--- Default argument: second parameter omitted ---" << std::endl;
    SimpleStack<int> s1; // SimpleStack<int , std::vector<int>
    s1.push(1);
    s1.push(2);
    std::cout << "s1 (vector-backed) top = " << s1.top() << ", size = " << s1.size() << std::endl;
    s1.pop();
        std::cout << "s1 after pop (vector-backed) top = " << s1.top() << ", size = " << s1.size() << std::endl;

    std::cout << "\n--- Overriding the default ---" << std::endl;
    SimpleStack<int, std::deque<int> > s2;
    s2.push(10);
    s2.push(20);
    s2.push(30);
    std::cout << "s2 (deque-backed)  top = " << s2.top() << ", size = " << s2.size() << std::endl;
    //bc this acct like queue so last be on top 
    s2.pop();
    std::cout << "s2 after pop (deque-backed) top = " << s1.top() << ", size = " << s1.size() << std::endl;

    std::cout << "\n--- The standard library does exactly this ---" << std::endl;
    // std::stack<T, Container = std::deque<T> >. Writing std::stack<int>
    // is really std::stack<int, std::deque<int> >.

    std::stack<int> standardDefault;
    standardDefault.push(7);
    std::stack<int, std::vector<int> > standardOverride;
    standardOverride.push(8);
    std::cout << "std::stack<int>                  top = " << standardDefault.top() << std::endl;
    std::cout << "std::stack<int, std::vector<int> > top = " << standardOverride.top() << std::endl;
    std::cout << "\n--- Nested template arguments need '> >' in C++98 ---" << std::endl;
    std::vector <std::vector<int> > grid(2 , std::vector<int>(3,0));
    grid[1][2] = 5;
     std::cout << "grid[1][2] = " << grid[1][2] << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}