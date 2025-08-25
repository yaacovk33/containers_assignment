// yaacovkrawiec@gmail.com

#include <iostream>
#include <string>
#include "MyContainer.hpp"

using namespace containers;

int main() {
    std::cout << "=== MyContainer Demo ===" << std::endl;
    std::cout << std::endl;
    
    // Create container with integers
    MyContainer<int> container;
    
    // Add elements as shown in the assignment example
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    std::cout << "Original container: " << container << std::endl;
    std::cout << "Container size: " << container.size() << std::endl;
    std::cout << std::endl;
    
    // Demonstrate all iterator types
    std::cout << "=== Iterator Demonstrations ===" << std::endl;
    std::cout << std::endl;
    
    // AscendingOrder iterator
    std::cout << "AscendingOrder (1,2,6,7,15): ";
    auto ascIter = container.getAscendingIterator();
    for (auto it = ascIter.begin(); it != ascIter.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != ascIter.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    
    // DescendingOrder iterator
    std::cout << "DescendingOrder (15,7,6,2,1): ";
    auto descIter = container.getDescendingIterator();
    for (auto it = descIter.begin(); it != descIter.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != descIter.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    
    // SideCrossOrder iterator
    std::cout << "SideCrossOrder (1,15,2,7,6): ";
    auto sideIter = container.getSideCrossIterator();
    for (auto it = sideIter.begin(); it != sideIter.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != sideIter.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    
    // ReverseOrder iterator
    std::cout << "ReverseOrder (2,1,6,15,7): ";
    auto revIter = container.getReverseIterator();
    for (auto it = revIter.begin(); it != revIter.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != revIter.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    
    // Order iterator
    std::cout << "Order (7,15,6,1,2): ";
    auto orderIter = container.getOrderIterator();
    for (auto it = orderIter.begin(); it != orderIter.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != orderIter.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    
    // MiddleOutOrder iterator
    std::cout << "MiddleOutOrder (6,15,1,7,2): ";
    auto middleIter = container.getMiddleOutIterator();
    for (auto it = middleIter.begin(); it != middleIter.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != middleIter.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    std::cout << std::endl;
    
    // Demonstrate container operations
    std::cout << "=== Container Operations Demo ===" << std::endl;
    std::cout << std::endl;
    
    // Remove element
    std::cout << "Removing element 15..." << std::endl;
    container.remove(15);
    std::cout << "Container after removal: " << container << std::endl;
    std::cout << "New size: " << container.size() << std::endl;
    std::cout << std::endl;
    
    // Add duplicate elements
    std::cout << "Adding duplicate element 6..." << std::endl;
    container.add(6);
    container.add(6);
    std::cout << "Container with duplicates: " << container << std::endl;
    std::cout << "Size: " << container.size() << std::endl;
    
    std::cout << "Removing all instances of 6..." << std::endl;
    container.remove(6);
    std::cout << "Container after removing all 6s: " << container << std::endl;
    std::cout << "Size: " << container.size() << std::endl;
    std::cout << std::endl;
    
    // Error handling demonstration
    std::cout << "=== Error Handling Demo ===" << std::endl;
    std::cout << "Trying to remove non-existing element 100..." << std::endl;
    try {
        container.remove(100);
    } catch (const std::runtime_error& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    std::cout << std::endl;
    
    // Demonstrate with different types
    std::cout << "=== Different Types Demo ===" << std::endl;
    std::cout << std::endl;
    
    // String container
    MyContainer<std::string> stringContainer;
    stringContainer.add("hello");
    stringContainer.add("world");
    stringContainer.add("cpp");
    stringContainer.add("assignment");
    
    std::cout << "String container: " << stringContainer << std::endl;
    std::cout << "String container ascending order: ";
    auto stringAsc = stringContainer.getAscendingIterator();
    for (auto it = stringAsc.begin(); it != stringAsc.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != stringAsc.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    std::cout << std::endl;
    
    // Double container
    MyContainer<double> doubleContainer;
    doubleContainer.add(3.14);
    doubleContainer.add(2.71);
    doubleContainer.add(1.41);
    doubleContainer.add(1.73);
    
    std::cout << "Double container: " << doubleContainer << std::endl;
    std::cout << "Double container descending order: ";
    auto doubleDesc = doubleContainer.getDescendingIterator();
    for (auto it = doubleDesc.begin(); it != doubleDesc.end(); ++it) {
        std::cout << *it;
        auto temp = it;
        ++temp;
        if (temp != doubleDesc.end()) {
            std::cout << ",";
        }
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
    std::cout << "=== Demo Complete ===" << std::endl;
    
    return 0;
}