#ifndef BOX_HPP
#define BOX_HPP

// Approach A: declarations only here. Definitions live in Box.cpp,
// together with EXPLICIT INSTANTIATION definitions for the types we
// choose to support.
template <typename T>
class Box
{
    private:
    T _value;
    public:
    Box(const T& value);
    T get()const;
    void set(const T&value);
};
#endif