/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:00:11 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/29 06:55:25 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter()
{
}

// implement these 2 fun
ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
    (void)other;
}
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
    // if (this != &other)
    (void)other;
    return *this;
}
ScalarConverter::~ScalarConverter() {}

bool ScalarConverter::isInt(const std::string &str)
{
   std::size_t i = 0;
    // int sig = 1; // positive  this fun for classification
    if (str[i] == '-')
    {
        // sig = -1;
        i++;
    }
    else if (str[i] == '+')
        i++;
    // now after i skip the symbol check for len
    if (i == (str.length())) // means the str just have symbols
        return false;
    // next step is to check all chars if they are numbers
    while (str[i])
    {
        if (!std::isdigit(static_cast<unsigned char>(str[i])))
        {
            return false; // mean u found something not number
        }

        i++;
    }

    return true;
}
// fix here isChar to take only printables  fixed
bool ScalarConverter::isChar(const std::string &str)
{
    if ((str.length() == 1 && std::isprint(static_cast<unsigned char>(str[0])) && !std::isdigit(static_cast<unsigned char>(str[0]))) ||
        (str.length() == 3 && std::isprint(static_cast<unsigned char>(str[1])) && (str[0] == '\'' && str[2] == '\''))) //'5' is char in this case
        return true;
    return false;
}

// float must be number optional +- then number with dot and with f
//-0f fix and 42f fix
// bool ScalarConverter::isFloat(const std::string &str)
// {
// int i = 0;
// int _isDot = 0;
// int _isE = 0;
// int _digitCount = 0; // at least 1
// if (str[i] == '-')
// {
//     // sig = -1;
//     i++;
// }
// else if (str[i] == '+')
//     i++;

// if (i == str.length()) // means the str just have symbols
//     return false;

// if (str[str.length() - 1] != 'f')
//     return false;

// while (str[i] && i < str.length() - 1)
// {
//     if (_isE && str[i] == '.') // there is no dot after e just int number
//     {                          // 2.5e3f 1.5e2f  1.5e-2f
//         // false 1e2.5f
//         // btw this is valid 10e10f  so at least there are dot or e or both together
//         return false;
//     }

//     if (!std::isdigit(str[i]))
//     {
//         if (str[i] == '.')
//         {
//             i++;
//             _isDot++;
//             if (_isDot > 1)
//                 return false;
//             continue;
//         }
//         else if (str[i] == 'E' || str[i] == 'e')
//         {
//             if (_digitCount == 0)
//                 return false; // must be there at least 1 digit before e

//             _isE++; // after e there is no dot so if there it must be before
//             if (_isE > 1)
//                 return false;
//             i++;
//             if (str[i] == '+' || str[i] == '-') // its optional to be there +- after the e
//                 i++;
//             // and after must at least 1 number
//             if (!std::isdigit(str[i]))
//                 return false;
//             i++; // check on and its number
//             _digitCount++;
//             continue;
//         }
//         return false;
//     }
//     _digitCount++;
//     i++;
// }
// if (_digitCount == 0)
//     return false;   // this for this kind of cases .ef or .f
// if (_isE || _isDot) // at least 1 true like what if i have 10000000000e or 10000000.0 both double not int
//     return true;    // this is the fix
// else
//     return false;
// }

bool ScalarConverter::isFloatingLiteral(const std::string &str, std::size_t end)
{
    std::size_t i = 0;
    int _isDot = 0;
    int _isE = 0;
    int _digitCount = 0; // at least 1
    if (str[i] == '-')
    {
        // sig = -1;
        i++;
    }
    else if (str[i] == '+')
        i++;

    if (i == end) // means the str just have symbols
        return false;

    while (str[i] && i < end)
    {
        if (_isE && str[i] == '.') // there is no dot after e just int number
        {                          // 2.5e3f 1.5e2f  1.5e-2f
            // false 1e2.5f
            // btw this is valid 10e10f  so at least there are dot or e or both together
            return false;
        }

        if (!std::isdigit(static_cast<unsigned char>(str[i])))
        {
            if (str[i] == '.')
            {
                i++;
                _isDot++;
                if (_isDot > 1)
                    return false;
                continue;
            }
            else if (str[i] == 'E' || str[i] == 'e')
            {
                if (_digitCount == 0)
                    return false;
                _isE++; // after e there is no dot so if there it must be before
                if (_isE > 1)
                    return false;
                i++;
                if (str[i] == '+' || str[i] == '-') // its optional to be there +- after the e
                    i++;
                // and after must at least 1 number
                if (!std::isdigit(static_cast<unsigned char>(str[i])))
                    return false;
                i++; // check on and its number
                _digitCount++;
                continue;
            }
            return false;
        }
        _digitCount++;
        i++;
    }
    if (_digitCount == 0)
        return false;
    if (_isE || _isDot) // at least 1 true like what if i have 10000000000e or 10000000.0 both double not int
        return true;
    else
        return false;
}
bool ScalarConverter::isFloat(const std::string &str)
{
    if (str[str.length() - 1] != 'f')
        return false;
    return isFloatingLiteral(str, str.length() - 1);
}
bool ScalarConverter::isDouble(const std::string &str)
{
    return isFloatingLiteral(str, str.length());
}

ScalarConverter::e_type ScalarConverter::detectType(const std::string &str)
{
    if (str.empty())
    {
        // std::cout << std::left << std::setw(8) << "char" << ": impossible\n"
        //           << std::left << std::setw(8) << "int" << ": impossible\n"
        //           << std::left << std::setw(8) << "float" << ": impossible\n"
        //           << std::left << std::setw(8) << "double" << ": impossible" << std::endl;
        return TYPE_INVALID;
    }
    // start with classification
    // first check if it special values
    // float special "-inff", "+inff", "nanf", "inff"  ,
    // double special "-inf", "+inf", "nan", "inf"
    if ((str == "-inff" || str == "+inff" || str == "inff" || str == "nanf"))
    {
        // std::cout << "special" << std::endl;
        return TYPE_SPECIAL_FLOAT;
    }
    else if ((str == "-inf" || str == "+inf" || str == "inf" || str == "nan"))
    {
        // std::cout << "special" << std::endl;
        return TYPE_SPECIAL_DOUBLE;
    }
    else if (isChar(str)) // next is to check if it char  "a" or " 'a' " these are valid but watch out 0-9 not chars
    {

        // std::cout << "char" << std::endl;
        return TYPE_CHAR;
    }
    else if (isInt(str)) // next to check if it int its ok to start with
    {
        // std::cout << "int" << std::endl;
        return TYPE_INT;
    }
    else if (isFloat(str))
    {
        // std::cout << "float" << std::endl;
        return TYPE_FLOAT;
    }
    else if (isDouble(str))
    {
        // std::cout << "double" << std::endl;
        return TYPE_DOUBLE;
    }
    else // INVALID
    {
        // error
        // std::cout << std::left << std::setw(8) << "char" << ": impossible\n"
        //           << std::left << std::setw(8) << "int" << ": impossible\n"
        //           << std::left << std::setw(8) << "float" << ": impossible\n"
        //           << std::left << std::setw(8) << "double" << ": impossible" << std::endl;
        return TYPE_INVALID;
    }
}
void ScalarConverter::convert(const std::string &str)
{
    // double _value;
    e_type type = detectType(str); // inside it we do the classification
    // here we start with step 2 but just use this
    if (type == TYPE_INVALID)
    {
        std::cout << "char" << ": impossible\n"
                  << "int" << ": impossible\n"
                  << "float" << ": impossible\n"
                  << "double" << ": impossible" << std::endl;
        return;
    } // end of it
}

// recheck them  i mean double and float