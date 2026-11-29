/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:08:19 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/29 06:58:20 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// first we get str input from the user
// next is to know what kind of input we have
// CLASSIFICATION

// char: Length == 1 AND printable (std::isprint) AND not a digit (!std::isdigit)
//"a", "Z", "*", " ", "~"   ("0"–"9" have length 1, but they belong to INT, not CHAR.)

// int :INT_MIN - INT_MAX int  Optional +/-,
//"0", "42", "-42", "+100"
// followed by 1+ digits (0–9), no ., no 'f'

// float: Optional +/-, digits, exactly one ., digits, ending in 'f'
// "0.0f", "-4.2f", "+42.5f"  (Must contain a (.) — "42f" without a decimal point is INVALID.)

// double: Optional +/-, (digits+ exactly one .+ digits), no 'f'
//"0.0", "-4.2", "+42.5"  (Same structure as FLOAT, just without the trailing 'f'.)

// FLOAT_PSEUDO : Literally "-inff", "+inff", "nanf" (and optionally "inff")
//  "-inff", "+inff", "nanf", "inff" (Must be detected before general float parsing because they have no digits or .)

// DOUBLE_PSEUDO:Literally "-inf", "+inf", "nan" (and optionally "inf")
//"-inf", "+inf", "nan", "inf" (Notice "nanf" ends in 'f', while "nan" does not.)

// INVALID : Anything that fails all 6 rules above (make it like exception)
//"", "abc", "42f", "4.2.1", "++4", "4.2ff", ".", ".f", "\n"
//(Immediately prints "impossible" for all four types.)

// starting with 1.char ./convert a
// internally char also has numeric var 'A' == 65
// so we can represent like double value = static_cast<double>('A')
// now we have it as double value
// now we can convert it to other int , float , double

// 2. integer ./convert 42;
// must check first if it valid int -int -> +int
// thats it

// 3.float literal ./convert 42.5f
// f tell is this number is float or not
// double is same as it but without f

// we use double as the main converter bc its the bigger and can be converted to anything we want
// double value = 42.0; it also more precision than float so no data losing we inter a double
// char c = static_cast<char>(value);
//  int i = static_cast<int>(value);
//  float f = static_cast<float>(value);
//  double d = static_cast<double>(value);

// Why static_cast?
// Because you're converting between ordinary built-in scalar types.

// impossible vs Non displayed   this for char
// when we have a char it has 2 separate requirements
// 1.The numeric value must fit inside the char range.
// 2.The character must be printable if you want to display it.

// impossible mean that the value too big to but it inside char
// so we cant convert it
//  ./convert 1000
// the char is  8bit length so it can be from
//-128 <= char <= 128
// so 1000 is outside this range
// so char print impossible   ,char: impossible.
//  The value cannot be represented by that char type.
// Non display ./convert 7
// 7 fit inside char but it ascii its nonprintable
//  so it -->char: Non displayable
//  ./convert 65
// this output A  ///we stop here for now (complete  after finishing studying )

// //numeric limits  #include <limits>
// std::numeric_limits<int>::min();
// std::numeric_limits<int>::max();
// just add the type to this obj and use the funs
// On a typical 32-bit int:
// -2147483648  <= int  <= 2147483647
// if it outrange it print impossible

// same problem for double and float btw and same sol and output
// like for float float has approximately: 3.4 * 10^38
// for example and btw this valid number
//  ./convert 1e100  this mean 1 * 10^100   (double can handle it)
// float: impossible
// double can take till 1.79 * 10^308

// floating-point concepts.
// NaN -> not a number
// It's a special floating-point value
// used to represent undefined or invalid numerical results
// double result = std::numeric_limits<double>::quiet_NaN();
// like 0.0/0.0 == NaN
// btw its wired bc
// NaN != NaN
// double value = 5.0;
//  value == value; // true

// double value = std::numeric_limits<double>::quiet_NaN();
// value == value; // false
// value != value; // true
// Because IEEE-754 defines NaN as unordered, including with itself.
// You cannot meaningfully convert NaN into an integer or character
// char: impossible
// int: impossible
// float: nanf
// double: nan

// Infinity represents a value beyond the finite floating-point range.
// std::numeric_limits<double>::infinity();
//-std::numeric_limits<double>::infinity();
//-♾️ or  ♾️
// value == std::numeric_limits<double>::infinity()
// value == -std::numeric_limits<double>::infinity()
//./convert +inf  btw same as ./convert inf
// The program should recognize that this isn't an ordinary integer or decimal number.
//
//  char: impossible
//  int: impossible
//  float: +inff
//  double: +inf

// same as ./convert nan
//  char: impossible
//  int: impossible
//  float: nanf
//  double: nan

// These special values are valid floating-point values,
// but they cannot be converted meaningfully into integer or character values.

// THE class dont need any constructor bc it doesent represent obj
// it provide utility
// ScalarConverter::convert("42");
// dont need this ScalarConverter converter; // Not intended
// so its called STATIC-ONLY utility class
//
//  class ScalarConverter
//  {
//  private:
// ocf and  all private so u cant make an obj from it
//      ScalarConverter();
//      ScalarConverter(const ScalarConverter &other);
//      ScalarConverter &operator=(const ScalarConverter &other);
//      ~ScalarConverter();

// public:
//     static void convert(const std::string &literal); //the only one public and btw its static
// };
// so it just use like this ScalarConverter::convert(str)

// ok now u have all u need to start building
// u will have to start with this approach
// 1.input validation check if it from the supported literal done
// 2.classification determine whether the literal is char , int, float , double done

// 3.parsing Extract the numerical value and store it in a common representation.   

// 4.char conversion  Check numeric range, then printable range.
// 5.Int conversion Check integer boundaries before casting.
// 6.Float conversion Check floating-point boundaries and handle special values.
// 7.Double conversion Handle special values and format the result correctly.

// btw output formating is important
#include <iostream>
#include "ScalarConverter.hpp"
int main(int argc, char **argv)
{
    if (argc != 2 || argv[1] == NULL) // no input
    {
        std::cerr << "Error : no value entered" << std::endl;
        return 1;
    }
    // ok now we take the char * and make to string;
    std::string str = argv[1];
    if (str.empty())
    {
        std::cerr << "Error : no value entered" << std::endl;
        return 1;
    }
    // next is aall on the class handled
    ScalarConverter::convert(str); // here we finish
    return 0;
}