#include <iostream>

#define MAX_MACRO(a, b) (((a) > b) ? a : b)

template <typename T>
T maxTemplate(const T &a, const T &b)
{
    return (((a) > b) ? a : b);
}

// a type that support neither operator> or operator<<
struct Opaque
{
    int id;
};

// requires T to support operator> AND operator<<
//  -- but only if the member fun are actually CALLED
template <typename T>
class Holder
{
private:
    T _value;

public:
    Holder(const T &value) : _value(value) {}
    bool isGreater(const T &other) const
    {
        return _value > other;
    }
    void print() const { std::cout << _value << std::endl; }
};

int main()
{
    std::cout << "--- Macro: arguments are pasted in as TEXT, so side effects repeat ---" << std::endl;
    int i = 5;
    int j = 3;
    int macroResult = MAX_MACRO(i++, j); // here we sent 5++ to macro
    // so we return with 7 cus macro use a twice
    std::cout << "MAX_MACRO(i++, j) with i=5, j=3 -> result=" << macroResult
              << ", i=" << i << std::endl;
    std::cout << "Expected result 5 and i=6. 'i++' was pasted in twice." << std::endl;

    std::cout << "\n--- Template: each argument is evaluated exactly once ---" << std::endl;
    int k = 5;
    int templateResult = maxTemplate(k++, j);
    std::cout << "maxTemplate(k++, j) with k=5, j=3 -> result=" << templateResult
              << ", k=" << k << std::endl;

    std::cout << "\n--- Members of a class template are only instantiated if USED ---" << std::endl;
    Opaque o = {7};

    Holder<Opaque> holder(o); // it compiles, even thought Opaque has no operator> or <<
    std::cout << "Holder<Opaque> constructed fine. isGreater() and print() were" << std::endl;
    std::cout << "never called, so the compiler never tried to compile their bodies" << std::endl;
    std::cout << "for Opaque. Calling either one would be a compile error." << std::endl;
    std::cout << "\n--- Same templates, a type that DOES meet the requirements ---" << std::endl;
    Holder<int> ok(10);
    std::cout << "Holder<int>::isGreater(3) = " << ok.isGreater(3) << std::endl;
    ok.print();

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}