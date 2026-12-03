/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   practice02.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:47:44 by moodeh            #+#    #+#             */
/*   Updated: 2026/12/03 09:15:19 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cstddef>

// ok i am makeing an array template
// so this is how we make generic array
template <typename T>
class Array
{
private:
    size_t _size;

T *_data; // ptr to array it self with generic type that can be anything
    Array(const Array &other);            // not implemented kept simple for this demo
    Array &operator=(const Array &other); // not implemented
public:
    Array(size_t size) : _size(size), _data(new T[size]) {}
    ~Array() { delete[] _data; }                         // we here del an array of elements
    T &operator[](size_t index) { return _data[index]; } // like we have array and we want to access an element
    size_t size() const { return _size; }
    size_t bytesUsed() const { return sizeof(T) * _size; } // its like how many element * type = total size of bytes
};

// full specialization: array<bool> , packing 8 values per byte
// this a COMPLETE , independent implementation used only when T is exactly bool.
// nothing is shared with primary template the (generic class)
// the compiler picks this one instead of instantiating the generic
//  version whenever Array<bool> is written.
template <>
class Array<bool>
{
private:
    size_t _size;         // how many bits at least i need like if 8 it 1 _data if 2 its array of 2 _data

    unsigned char *_data; // this can hold till 8
    Array(const Array &other);
    Array &operator=(const Array &other);

public:
    // ok when i want like size 4 we 4+7 / 8 mean 12/8 and this mean 1.5 -> 1 and mean i want 1 byte at least
    // if we have more this mean like 9 +7 / 8  16/8 -> 2 full bytes i want
    Array(size_t size) : _size(size), _data(new unsigned char[(size + 7) / 8])
    { // here we assign the bits to null or false or 0
        for (size_t i = 0; i < (_size + 7) / 8; i++)
        {
            _data[i] = 0; // this sit the whole array of bits [8] to falses
        }
    }
    ~Array()
    {
        delete[] _data;
    } // we here delete an array
    void set(size_t index, bool value)
    {
        if (value)
        { // the index/8 to decide we are at what element first
          // then we try to but value in it useing bitwise
          //  1 mean true and << is but it in and
          //(index % 8) give us what bit we are one
          // the | if it was 1,0 -> 1|0  , 1|1  so alwaYS TRUE
            _data[index / 8] |= static_cast<unsigned char>(1 << (index % 8));
        }
        else // the & use with false bc false & false , false & true always false
            _data[index / 8] &= static_cast<unsigned char>(~(1 << (index % 8)));
    }
    bool get(size_t index) const
    {
        // first _data[index / 8]  to be sure its on the range i have of arrays of bytes {bits}
        // then we want to see if we have the value in the array of bits
        // so we & it with (1 << (index % 8)) to get the element after so the output
        // true & true , true& false , false & true , false & false
        // and the value of & != false mean if it was false != false we return false
        // and true != false return true
        return (_data[index / 8] & (1 << (index % 8))) != 0;
    }
    size_t size() const
    {
        return _size;
    }
    size_t bytesUsed() const
    {
        return (_size + 7) / 8;
    }
};

// --- PARTIAL SPECIALIZATION: Array<T*>, for any pointer type ---
// Partial specialization works for CLASS templates in C++98 (there is
// no partial specialization for function templates at all). This one
// still takes a template parameter (T), it just constrains what form
// the actual argument must take -- some pointer type.
template <typename T>
class Array<T *> // for whole ptr category
{
private:
    Array(const Array &other);
    Array &operator=(const Array &other);

    size_t _size; // how many ptrs
    T **_data;    // array of ptrs

public:
    Array(size_t size) : _size(size), _data(new T *[size])
    {
        for (size_t i = 0; i < size; i++)
            _data[i] = NULL;
    }
    ~Array() { delete[] _data; }

    T *&operator[](size_t index) { return _data[index]; }
    size_t size() const { return _size; }
    const char *description() const
    {
        return "pointer array (elements default to NULL)";
    }
};

int main()
{
    std::cout << "--- Primary template: Array<int> ---" << std::endl;
    Array<int> ints(8);
    for (size_t i = 0; i < ints.size(); i++)
        ints[i] = static_cast<int>(i * 10);
    std::cout << "ints[3] = " << ints[3] << std::endl;
    std::cout << "bytes used for 8 ints: " << ints.bytesUsed() << std::endl;
   
    std::cout << "\n--- Full specialization: Array<bool>, bit-packed ---" << std::endl;
    Array<bool> flags(8);
    flags.set(0, true);
    flags.set(3, true);
    flags.set(7, true);
    for (size_t i = 0; i < flags.size(); i++)
    {
        std::cout << "flags.get(" << i << ") = " << flags.get(i) << std::endl;
    }
    std::cout << "bytes used for 8 bools: " << flags.bytesUsed() << std::endl;
    std::cout << "(the generic Array<T> would have used " << (8 * sizeof(bool)) << " bytes instead)" << std::endl;
  
    std::cout << "\n--- Partial specialization: Array<T*> ---" << std::endl;
    Array<int *> pointers(3);
    std::cout << "pointers.description() = " << pointers.description() << std::endl;
    std::cout << "pointers[0] is NULL: " << (pointers[0] == NULL) << std::endl;
    int value = 99;
    pointers[1] = &value;
    std::cout << "*pointers[1] = " << *pointers[1] << std::endl;

    std::cout << "\n--- End of program ---" << std::endl;
    return 0;
}
