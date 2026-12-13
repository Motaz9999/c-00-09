/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:00:25 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/13 21:09:15 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "iter.hpp"
#include <iostream>
#include <string>
using std::cout;
using std::endl;

// void printInt(int value)
// {
//     cout << value << " ";
// }
//or just create template fun that print all 
template <typename T>
void printAll(const T& value)
{
    cout << value << " ";
}

template <typename T>
void increment(T& value)
{
    ++value;
}

void printUpper(char& c)
{
    if (c >= 'a' && c <= 'z')
        c = c - ('a' - 'A');
    cout << c << " ";
}

struct Point
{
    int x;
    int y;
};

std::ostream& operator<<(std::ostream& os, const Point& p)
{
    os << "(" << p.x << "," << p.y << ")";
    return os;
}

int main()
{
    // ::iter();//must take any type of array
    //first array of ints
    cout << "non-const fixed array" << endl;
    int arr1[3] = {1, 2, 3};
    ::iter(arr1, 3, printAll<int>);//fixed array

    cout << endl << "non-const fixed array (increment)" << endl;
    ::iter(arr1, 3, increment<int>);
    ::iter(arr1, 3, printAll<int>);

    cout << endl << "const fixed array" << endl;
    const int arr2[3] = {4, 5, 6};
    ::iter(arr2, 3, printAll<int>);//fixed array

    //now other types
    cout << endl ;

    cout << "double array (non-const)" << endl;
    double dArr[3] = {1.5, 2.5, 3.5};
    ::iter(dArr, 3, printAll<double>);

    cout << endl << "const double array" << endl;
    const double cdArr[3] = {4.2, 5.2, 6.2};
    ::iter(cdArr, 3, printAll<double>);


    
    cout << endl << "char array (non-const function)" << endl;
    char cArr[4] = {'a', 'b', 'c', 'd'};
    ::iter(cArr, 4, printUpper);

    cout << endl << "std::string array (const)" << endl;
    const std::string sArr[3] = {"hello", "cpp07", "ex01"};
    ::iter(sArr, 3, printAll<std::string>);


    
    cout << endl << "struct array" << endl;
    Point pArr[2] = {{1, 2}, {3, 4}};
    ::iter(pArr, 2, printAll<Point>);


    

    
    cout << endl << "dynamic array" << endl;
    int* dynArr = new int[3];
    dynArr[0] = 10;
    dynArr[1] = 20;
    dynArr[2] = 30;
    ::iter(dynArr, 3, printAll<int>);
    delete[] dynArr;



    
    //next edge cases
    cout << endl << endl << "--- edge cases ---" << endl;

    cout << "single element array (n = 1)" << endl;
    int singleArr[1] = {42};
    ::iter(singleArr, 1, printAll<int>);

    cout << endl << "zero length array (n = 0, prints nothing)" << endl;
    ::iter(arr1, 0, printAll<int>);

    cout << endl << "NULL pointer with n = 0 (safe, prints nothing)" << endl;
    int* nullArr = NULL;
    ::iter(nullArr, 0, printAll<int>);

    cout << endl;
    return 0;
}