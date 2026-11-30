/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:00:11 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 05:23:18 by moodeh           ###   ########.fr       */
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
//this is for validation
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
void ScalarConverter::printChar(double value)
{
    if (value != value || value < std::numeric_limits<char>::min() || value > std::numeric_limits<char>::max()) //first check if it  real value then check the range of char
    {
        std::cout << "char: impossible" << std::endl;
        return;
    }
    char c = static_cast<char>(value); // handle -nums thats why we use unsign char and bc the fun cant take negative
    if (!std::isprint(static_cast<unsigned char>(c)))
    {
        std::cout << "char: Non displayable" << std::endl;
        return;
    }

    std::cout << "char" << ": \'" << static_cast<char>(value) << "\'" << std::endl;//print it 
}

void ScalarConverter::printInt(double value)
{ // here just check of it inside the int range if it outrange or not
    if (value != value || value < static_cast<double>(std::numeric_limits<int>::min()) || value > static_cast<double>(std::numeric_limits<int>::max())) // same shit here but we use double cast bc we comp with int and for more precision
    {
        std::cout << "int: impossible" << std::endl;
        return;
    }
    std::cout << "int" << ": " << static_cast<int>(value) << std::endl;
}

//this very important fun to always print the float point with precision its ok if it was outside the scope but we only use here so its from the class
//npos-> no postion
std::string ScalarConverter::formatFloating(double value)
{
    std::ostringstream oss;
    oss << value; // put the float in it
    std::string out = oss.str();
    if (out.find('.') == std::string::npos && out.find('e') == std::string::npos && out.find('E') == std::string::npos) // then check if it have  . and e and E
        out += ".0";
    return out;
}

void ScalarConverter::printFloat(double value, bool overflow)
{
    if (overflow)
    { // cant print
        std::cout << "float" << ": impossible" << std::endl;
        return;
    }
    if (value != value)
    {
        std::cout << "float" << ": nanf" << std::endl;
        return;
    }
    if (value == std::numeric_limits<double>::infinity())
    {
        std::cout << "float: +inff" << std::endl;
        return;
    }
    if (value == -std::numeric_limits<double>::infinity())
    {
        std::cout << "float: -inff" << std::endl;
        return;
    }
    // check range out range mean +-inff
    if (-std::numeric_limits<float>::max() > value || std::numeric_limits<float>::max() < value)
    {
        std::cout << "float" << ": impossible" << std::endl;
        return;
    }

    float f = static_cast<float>(value);
    std::cout << "float: " << formatFloating(f) << "f" << std::endl;
}
void ScalarConverter::printDouble(double value, bool overflow)
{
    if (overflow)
    { // cant print
        std::cout << "double: impossible" << std::endl;
        return;
    }
    if (value != value)
    {
        std::cout << "double: nan" << std::endl;
        return;
    }
    if (value == std::numeric_limits<double>::infinity())
    {
        std::cout << "double: +inf" << std::endl;
        return;
    }
    if (value == -std::numeric_limits<double>::infinity())
    {
        std::cout << "double: -inf" << std::endl;
        return;
    }
    std::cout << "double: " << formatFloating(value) << std::endl;//we already checked the range outside
}

void ScalarConverter::convert(const std::string &str)
{
    double value;
    bool doubleOverFlow = false;
    bool floatOverFlow = false;
    char *end = NULL;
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
    // now part 2 parsing
    // ok here we have different type of casting
    switch (type)
    {
    case TYPE_CHAR:
    {
        char c = (str.length() == 3) ? str[1] : str[0];//take the char 
        value = static_cast<double>(c);
        break;
    }
    case TYPE_FLOAT:
    {
        errno = 0;
        double raw = std::strtod(str.c_str(), &end);//first take the value
        doubleOverFlow = (errno == ERANGE && (raw == HUGE_VAL || raw == -HUGE_VAL));//now see it if it overflow the double  // if it yes it return errno true and the raw is HUGE_VAL ==  +-Infinity
        floatOverFlow = (doubleOverFlow || raw > std::numeric_limits<float>::max() || raw < -std::numeric_limits<float>::max());//bc its float we check also if it outrange the float if the double didnt overflow
        value = floatOverFlow ? raw : static_cast<double>(static_cast<float>(raw));//lastly we take the value good or overflowed we have 2 casting to save precision
        break;
    }
    case TYPE_INT:
    case TYPE_DOUBLE:
    {
        errno = 0;
        value = std::strtod(str.c_str(), &end);
        doubleOverFlow = (errno == ERANGE && (value == HUGE_VAL || value == -HUGE_VAL));
        floatOverFlow = (doubleOverFlow || value > std::numeric_limits<float>::max() || value < -std::numeric_limits<float>::max()); // same as float we need it when we try to print float from int so we just check here
        break;
    }
    case TYPE_SPECIAL_DOUBLE:
    case TYPE_SPECIAL_FLOAT:
    {
        if (str == "nan" || str == "nanf")
            value = std::numeric_limits<double>::quiet_NaN();
        else if (str[0] == '-')
            value = -std::numeric_limits<double>::infinity();
        else
            value = std::numeric_limits<double>::infinity();
        break;//here are special cases for float and double but with no errors
    }
    default:
        return;
    }
    printChar(value);
    printInt(value);
    printFloat(value, floatOverFlow || doubleOverFlow);
    printDouble(value, doubleOverFlow);
}

// recheck them  i mean double and float