#include "Base.hpp"
#include <iostream>

int main() 
{
    std::cout << "=== Testing Type Identification ===" << std::endl << std::endl;
    
    for (int i = 0; i < 5; i++) {
        Base* instance = generate();
        
        std::cout << "Test " << i + 1 << ":" << std::endl;
        std::cout << "  Pointer identify: ";
        identify(instance);
        std::cout << "  Reference identify: ";
        identify(*instance);
        std::cout << std::endl;
        
        delete instance;
    }
    
    return 0;
}