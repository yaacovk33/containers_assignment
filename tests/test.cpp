// yaacovkrawiec@gmail.com

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.hpp"
#include "MyContainer.hpp"
#include <sstream>

using namespace containers;

TEST_CASE("MyContainer basic operations") {
    MyContainer<int> container;
    
    SUBCASE("Initial container is empty") {
        CHECK(container.size() == 0);
    }
    
    SUBCASE("Adding elements") {
        container.add(5);
        container.add(3);
        container.add(8);
        CHECK(container.size() == 3);
    }
    
    SUBCASE("Removing existing element") {
        container.add(5);
        container.add(3);
        container.add(8);
        container.add(3); // duplicate
        
        container.remove(3);
        CHECK(container.size() == 2); // should remove all instances
    }
    
    SUBCASE("Removing non-existing element throws exception") {
        container.add(5);
        container.add(3);
        
        CHECK_THROWS_AS(container.remove(10), std::runtime_error);
    }
}

TEST_CASE("MyContainer with different types") {
    SUBCASE("String container") {
        MyContainer<std::string> strContainer;
        strContainer.add("hello");
        strContainer.add("world");
        strContainer.add("test");
        
        CHECK(strContainer.size() == 3);
        
        strContainer.remove("world");
        CHECK(strContainer.size() == 2);
    }
    
    SUBCASE("Double container") {
        MyContainer<double> doubleContainer;
        doubleContainer.add(3.14);
        doubleContainer.add(2.71);
        doubleContainer.add(1.41);
        
        CHECK(doubleContainer.size() == 3);
        
        doubleContainer.remove(2.71);
        CHECK(doubleContainer.size() == 2);
    }
}

TEST_CASE("AscendingOrder iterator") {
    MyContainer<int> container;
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    auto iter = container.getAscendingIterator();
    std::vector<int> result;
    
    for (auto it = iter.begin(); it != iter.end(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {1, 2, 6, 7, 15};
    CHECK(result == expected);
}

TEST_CASE("DescendingOrder iterator") {
    MyContainer<int> container;
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    auto iter = container.getDescendingIterator();
    std::vector<int> result;
    
    for (auto it = iter.begin(); it != iter.end(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {15, 7, 6, 2, 1};
    CHECK(result == expected);
}

TEST_CASE("SideCrossOrder iterator") {
    MyContainer<int> container;
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    auto iter = container.getSideCrossIterator();
    std::vector<int> result;
    
    for (auto it = iter.begin(); it != iter.end(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {1, 15, 2, 7, 6};
    CHECK(result == expected);
}

TEST_CASE("ReverseOrder iterator") {
    MyContainer<int> container;
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    auto iter = container.getReverseIterator();
    std::vector<int> result;
    
    for (auto it = iter.begin(); it != iter.end(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {2, 1, 6, 15, 7};
    CHECK(result == expected);
}

TEST_CASE("Order iterator") {
    MyContainer<int> container;
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    auto iter = container.getOrderIterator();
    std::vector<int> result;
    
    for (auto it = iter.begin(); it != iter.end(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {7, 15, 6, 1, 2};
    CHECK(result == expected);
}

TEST_CASE("MiddleOutOrder iterator") {
    MyContainer<int> container;
    container.add(7);
    container.add(15);
    container.add(6);
    container.add(1);
    container.add(2);
    
    auto iter = container.getMiddleOutIterator();
    std::vector<int> result;
    
    for (auto it = iter.begin(); it != iter.end(); ++it) {
        result.push_back(*it);
    }
    
    std::vector<int> expected = {6, 15, 1, 7, 2};
    CHECK(result == expected);
}

TEST_CASE("Iterator edge cases") {
    SUBCASE("Empty container iterators") {
        MyContainer<int> container;
        
        auto ascIter = container.getAscendingIterator();
        CHECK(ascIter.begin() == ascIter.end());
        
        auto descIter = container.getDescendingIterator();
        CHECK(descIter.begin() == descIter.end());
        
        auto orderIter = container.getOrderIterator();
        CHECK(orderIter.begin() == orderIter.end());
    }
    
    SUBCASE("Single element container") {
        MyContainer<int> container;
        container.add(42);
        
        auto iter = container.getAscendingIterator();
        std::vector<int> result;
        
        for (auto it = iter.begin(); it != iter.end(); ++it) {
            result.push_back(*it);
        }
        
        CHECK(result == std::vector<int>{42});
    }
}

TEST_CASE("Iterator out of bounds") {
    MyContainer<int> container;
    container.add(5);
    
    auto iter = container.getOrderIterator();
    auto it = iter.end();
    
    CHECK_THROWS_AS(*it, std::out_of_range);
}

TEST_CASE("Additional edge cases") {
    SUBCASE("Remove from empty container") {
        MyContainer<int> container;
        CHECK_THROWS_AS(container.remove(5), std::runtime_error);
    }
    
    SUBCASE("Two element container iterators") {
        MyContainer<int> container;
        container.add(10);
        container.add(5);
        
        auto ascIter = container.getAscendingIterator();
        std::vector<int> ascResult;
        for (auto it = ascIter.begin(); it != ascIter.end(); ++it) {
            ascResult.push_back(*it);
        }
        CHECK(ascResult == std::vector<int>{5, 10});
        
        auto middleIter = container.getMiddleOutIterator();
        std::vector<int> middleResult;
        for (auto it = middleIter.begin(); it != middleIter.end(); ++it) {
            middleResult.push_back(*it);
        }
        CHECK(middleResult == std::vector<int>{5, 10});
    }
    
    SUBCASE("All iterators with empty container") {
        MyContainer<int> container;
        
        CHECK(container.getAscendingIterator().begin() == container.getAscendingIterator().end());
        CHECK(container.getDescendingIterator().begin() == container.getDescendingIterator().end());
        CHECK(container.getSideCrossIterator().begin() == container.getSideCrossIterator().end());
        CHECK(container.getReverseIterator().begin() == container.getReverseIterator().end());
        CHECK(container.getOrderIterator().begin() == container.getOrderIterator().end());
        CHECK(container.getMiddleOutIterator().begin() == container.getMiddleOutIterator().end());
    }
    
    SUBCASE("Iterator incrementation beyond end") {
        MyContainer<int> container;
        container.add(1);
        
        auto iter = container.getOrderIterator();
        auto it = iter.begin();
        ++it; // Move to end
        CHECK(it == iter.end());
        
        ++it; // Increment beyond end should still work
        CHECK_THROWS_AS(*it, std::out_of_range);
    }
}

TEST_CASE("Output operator test") {
    SUBCASE("Empty container output") {
        MyContainer<int> container;
        std::ostringstream oss;
        oss << container;
        CHECK(oss.str() == "[]");
    }
    
    SUBCASE("Single element output") {
        MyContainer<int> container;
        container.add(42);
        std::ostringstream oss;
        oss << container;
        CHECK(oss.str() == "[42]");
    }
    
    SUBCASE("Multiple elements output") {
        MyContainer<int> container;
        container.add(1);
        container.add(2);
        container.add(3);
        std::ostringstream oss;
        oss << container;
        CHECK(oss.str() == "[1, 2, 3]");
    }
}