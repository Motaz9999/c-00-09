/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:36:07 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/29 06:51:00 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP
#include <string>
#include <cstddef>
#include <iostream>
#include <cctype>

class ScalarConverter
{
private:
    // ocf
    ScalarConverter();
    ScalarConverter(const ScalarConverter &other);
    ScalarConverter &operator=(const ScalarConverter &other);
    ~ScalarConverter();
    enum e_type
    {
        TYPE_CHAR,           // 0
        TYPE_INT,            // 1
        TYPE_FLOAT,          // 2
        TYPE_DOUBLE,         // 3
        TYPE_SPECIAL_DOUBLE, // 4
        TYPE_SPECIAL_FLOAT,  // 5
        TYPE_INVALID         // 6
    };
    static e_type detectType(const std::string &literal);
    // helper fun must be static bc convert is static
    static bool isInt(const std::string &str);
    static bool isFloat(const std::string &str);
    static bool isDouble(const std::string &str);
    static bool isChar(const std::string &str);
    static bool isFloatingLiteral(const std::string &str, std::size_t end);

public:
    static void convert(const std::string &str);
};
#endif