/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 06:28:44 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 07:30:22 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERIALIZER_HPP
#define SERIALIZER_HPP
#include <stdint.h>
#include <iostream>
#include <cstddef>
#include <cstdlib>
#include <cctype>
struct Data
{
    std::string _name;
    int id;
};

//static class
class Serializer
{
    private://ocf
    Serializer();
    Serializer(const Serializer &other);
    Serializer& operator=(const Serializer &other);
    ~Serializer();
    
    public:
    static uintptr_t serialize(Data *ptr);
    static Data* deserialize(uintptr_t raw);
    
};
#endif