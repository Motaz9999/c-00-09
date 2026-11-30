/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:26:36 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 07:38:17 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"

// struct Data
// {
//     std::string _name;
//     int id;
// };
Serializer::Serializer()
{
}
Serializer::Serializer(const Serializer &other)
{
    (void)other;
}
Serializer &Serializer::operator=(const Serializer &other)
{
    (void)other;
    return *this;
}
Serializer::~Serializer()
{
}

uintptr_t Serializer::serialize(Data *ptr)
{
    uintptr_t bits;
    bits = reinterpret_cast<uintptr_t>(ptr);
    return bits;
}

Data *Serializer::deserialize(uintptr_t raw)
{ // this converter from raw data to Data obj
    // so take the bits and just convert it again
    Data *p = reinterpret_cast<Data *>(raw);
    if (p == NULL) // it fall to convert
    {
        return NULL;
    }
    return p;
}
