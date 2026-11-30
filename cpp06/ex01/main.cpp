/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moodeh <moodeh@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 06:38:36 by moodeh            #+#    #+#             */
/*   Updated: 2026/11/30 07:46:30 by moodeh           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"

static void printResult(const std::string &label, bool passed)
{
    std::cout << (passed ? "[PASS] " : "[FAIL] ") << label << std::endl;
}

int main(void)
{
    // 1. Stack object round-trip
    Data a;
    a._name = "motaz";
    a.id = 0;

    Data b;
    b._name = "ahmad";
    b.id = 1;

    std::cout << "=== 1. Stack Objects ===" << std::endl;
    uintptr_t rawA = Serializer::serialize(&a);
    uintptr_t rawB = Serializer::serialize(&b);
    Data *ptrA = Serializer::deserialize(rawA);
    Data *ptrB = Serializer::deserialize(rawB);

    std::cout << "original &a : " << &a << " -> raw: " << rawA
              << " -> deserialized: " << ptrA << std::endl;
    std::cout << "original &b : " << &b << " -> raw: " << rawB
              << " -> deserialized: " << ptrB << std::endl;

    printResult("ptrA == &a", ptrA == &a);
    printResult("ptrB == &b", ptrB == &b);
    printResult("rawA != rawB", rawA != rawB);
    printResult("ptrA data matches a", ptrA->_name == a._name && ptrA->id == a.id);
    printResult("ptrB data matches b", ptrB->_name == b._name && ptrB->id == b.id);

    // 2. Mutating through deserialized pointer affects original
    std::cout << "\n=== 2. Shared Memory Check ===" << std::endl;
    ptrA->id = 42;
    ptrA->_name = "updated";
    printResult("a updated through ptrA", a.id == 42 && a._name == "updated");

    // 3. Heap-allocated Data round-trip
    std::cout << "\n=== 3. Heap Object ===" << std::endl;
    Data *heapData = new Data;
    heapData->_name = "heap";
    heapData->id = 99;

    uintptr_t rawHeap = Serializer::serialize(heapData);
    Data *deserializedHeap = Serializer::deserialize(rawHeap);
    printResult("deserializedHeap == heapData", deserializedHeap == heapData);
    printResult("heap data matches", deserializedHeap->_name == "heap" && deserializedHeap->id == 99);
    delete heapData;

    // 4. NULL pointer round-trip
    std::cout << "\n=== 4. NULL Pointer ===" << std::endl;
    Data *nullPtr = NULL;
    uintptr_t rawNull = Serializer::serialize(nullPtr);
    Data *deserializedNull = Serializer::deserialize(rawNull);
    printResult("serialize(NULL) == 0", rawNull == 0);
    printResult("deserialize(0) == NULL", deserializedNull == NULL);

    // 5. Corrupted raw value (compare pointer only, never dereference!)
    std::cout << "\n=== 5. Corrupted Raw Value ===" << std::endl;
    Data *corrupted = Serializer::deserialize(rawA + 10);
    printResult("deserialize(rawA + 10) != &a", corrupted != &a);

    return 0;
}
