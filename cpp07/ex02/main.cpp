/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 22:27:03 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/13 22:44:51 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Array.hpp"

struct Point
{
    int x;
    int y;
    Point() : x(0), y(0) {}
    Point(int x, int y) : x(x), y(y) {}
};

std::ostream& operator<<(std::ostream& os, const Point& p)
{
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

template <typename T>
void printArray(const Array<T>& arr, const std::string& label)
{
    std::cout << label << " [size=" << arr.size() << "]: ";
    for (unsigned int i = 0; i < arr.size(); i++)
        std::cout << arr[i] << " ";
    std::cout << std::endl;
}

#define MAX_VAL 750
int main(int, char**)
{
    Array<int> numbers(MAX_VAL);
    int* mirror = new int[MAX_VAL];
    srand(time(NULL));
    for (int i = 0; i < MAX_VAL; i++)
    {
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }
    //SCOPE
    {
        Array<int> tmp = numbers;
        Array<int> test(tmp);
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        if (mirror[i] != numbers[i])
        {
            std::cerr << "didn't save the same value!!" << std::endl;
            return 1;
        }
    }
    
    try
    {
        numbers[-2] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    try
    {
        numbers[MAX_VAL] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    

    for (int i = 0; i < MAX_VAL; i++)
    {
        numbers[i] = rand();
    }
    delete [] mirror;

    // --- new tests ---

    std::cout << "\n--- Empty array test ---" << std::endl;
    Array<int> empty;
    printArray(empty, "empty");
    try
    {
        std::cout << empty[0] << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << "empty[0] threw: " << e.what() << std::endl;
    }

    std::cout << "\n--- int array test (all elements) ---" << std::endl;
    Array<int> nums(5);
    printArray(nums, "default init");
    for (unsigned int i = 0; i < nums.size(); i++)
        nums[i] = (i + 1) * 10;
    printArray(nums, "after fill  ");

    
    Array<int> numsCopy(nums);
    numsCopy[0] = 999;
    printArray(nums, "original    ");
    printArray(numsCopy, "copy mod[0] ");
    
    // Array<double> arrD(10);
    // arrD[0] = 1;
    



    
    std::cout << "\n--- std::string array test (all elements) ---" << std::endl;
    Array<std::string> words(3);
    words[0] = "hello";
    words[1] = "generic";
    words[2] = "array";
    const Array<std::string> constWords = words;
    printArray(constWords, "constWords  ");

    std::cout << "\n--- custom type (Point) array test (all elements) ---" << std::endl;
    Array<Point> points(4);
    printArray(points, "default pts ");
    for (unsigned int i = 0; i < points.size(); i++)
        points[i] = Point(i, i * 2);
    printArray(points, "filled pts  ");

    Array<Point> assignedPts;
    assignedPts = points;
    assignedPts[1] = Point(42, 42);
    printArray(points, "orig pts    ");
    printArray(assignedPts, "assigned pts");

    return 0;
}