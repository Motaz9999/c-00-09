#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <algorithm>

// our own algorithm: it knows Nothing about the type of the container
// it only needs an iterator type that supports ++ , * , != , ==
template <typename Iter, typename T>
Iter my_find(Iter first, Iter last, const T &value)
{
    while (first != last)
    {
        if (*first == value)
            return first;
        first++;
    }
    return last;
}
// generic fun that works on any container of ints
template <typename Container>
void report(const char *name, const Container &c, int target)
{
    typename Container::const_iterator it = my_find(c.begin(), c.end(), target);
    std::cout << name << ": ";
    if (it != c.end())
        std::cout << "found " << *it << std::endl;
    else
        std::cout << "not found" << std::endl;
}

int main()
{
    int raw[] = {10, 20, 30, 40};
    std::vector<int> v(raw, raw + 4);
    std::list<int> l(raw, raw + 4);
    std::deque<int> d(raw, raw + 4);

    // all these are  containers
    // same algo 3 diff containers
    report("vector", v, 30);
    report("list", l, 30);
    report("deque", d, 99);
    // even a plain C array works : a pointer is an iterator
    int *p = my_find(raw, raw + 4, 40);
    std::cout << "array : found " << *p << std::endl;

    // the std lib version works identically
    std::cout << "std::count on list : " << std::count(l.begin(), l.end(), 20) << std::endl;
    return 0;
}