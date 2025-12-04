#include <iostream>
#include "Serializer.hpp"
#include "Data.hpp"

int main()
{
    Data originalData;
    uintptr_t raw = Serializer::serialize(&originalData);
    std::cout << "Serialized (uintptr_t): " << raw << std::endl;
    Data* deserializedData = Serializer::deserialize(raw);
    
    if (deserializedData == &originalData)
        std::cout << "✓ Success: Deserialized pointer matches original pointer!" << std::endl;
    else
        std::cout << "✗ Error: Pointers do not match!" << std::endl;
    return 0;
}