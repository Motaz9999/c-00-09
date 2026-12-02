/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice00.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 09:27:27 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/02 09:37:56 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
using std::cout;
using std::endl;
// without templates : a hand-written , duplicated overload per type.
int maxInt(int x, int y) { return x > y ? x : y; }
double maxDouble(double x, double y) { return x > y ? x : y; }
//... and again , by hand , for every type this is ever needed for.
// the logic is the same only type changes but c++ (pre-template) gives no way to say that at once
// the void * approach : "generic" by erasing the type entirely , and tracking it separately with manually-passed flag.
void *maxVoidPtr(void *a, void *b, bool isDouble)
{
    if (isDouble)
    {
        double *da = static_cast<double *>(a);
        double *db = static_cast<double *>(b);
        return (*da > *db ? a : b);
    }
    else
    {
        int *ia = static_cast<int *>(a);
        int *ib = static_cast<int *>(b);
        return (*ia > *ib) ? a : b;
    }
}
int main()
{
    std::cout << "--- Hand-duplicated overloads: correct, but doesn't scale ---" << endl;
    std::cout << "maxInt(3, 7) = " << maxInt(3, 7) << std::endl;
    std::cout << "maxDouble(3.5, 2.1) = " << maxDouble(3.5, 2.1) << std::endl;
    std::cout << "Every new type needs its own hand-written copy of identical logic." << std::endl;

    std::cout << "\n--- The void* approach: compiles for anything, checks nothing ---" << std::endl;
    int a = 3, b = 7;
    void *result = maxVoidPtr(&a, &b, false);
    std::cout << "maxVoidPtr(&3, &7, isDouble=false) = " << *static_cast<int *>(result) << std::endl;

    std::cout << "\n--- Misusing it: the flag and the real type disagree ---" << std::endl;
    double x = 3.5, y = 2.1;
    void *wrongResult = maxVoidPtr(&x, &y, false); // BUG: these are doubles, flag says int!
    std::cout << "maxVoidPtr(&3.5, &2.1, isDouble=false) = "
              << *static_cast<int *>(wrongResult) << std::endl;
    std::cout << "Garbage. The function read the first 4 bytes of a genuine 8-byte" << std::endl;
    std::cout << "double as if they were a whole int. void* erased the real type" << std::endl;
    std::cout << "entirely -- there was nothing left for the compiler to check this" << std::endl;
    std::cout << "against. This compiled cleanly and ran without crashing." << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}