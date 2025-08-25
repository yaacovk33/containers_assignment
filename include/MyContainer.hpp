// yaacovkrawiec@gmail.com

#ifndef MYCONTAINER_HPP
#define MYCONTAINER_HPP

#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace containers {

template <typename T = int>
class MyContainer {
private:
    std::vector<T> elements;

public:
    // Basic container operations
    void add(const T& element);
    void remove(const T& element);
    size_t size() const;
    
    // Iterator classes
    class AscendingOrder;
    class DescendingOrder;
    class SideCrossOrder;
    class ReverseOrder;
    class Order;
    class MiddleOutOrder;
    
    // Iterator getters
    AscendingOrder getAscendingIterator() const;
    DescendingOrder getDescendingIterator() const;
    SideCrossOrder getSideCrossIterator() const;
    ReverseOrder getReverseIterator() const;
    Order getOrderIterator() const;
    MiddleOutOrder getMiddleOutIterator() const;
    
    // Output operator
    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const MyContainer<U>& container);
};

// Iterator implementations
template <typename T>
class MyContainer<T>::AscendingOrder {
private:
    std::vector<T> sorted_elements;
    size_t current_index;
    
public:
    AscendingOrder(const MyContainer<T>& container);
    AscendingOrder begin() const;
    AscendingOrder end() const;
    const T& operator*() const;
    AscendingOrder& operator++();
    bool operator!=(const AscendingOrder& other) const;
    bool operator==(const AscendingOrder& other) const;
};

template <typename T>
class MyContainer<T>::DescendingOrder {
private:
    std::vector<T> sorted_elements;
    size_t current_index;
    
public:
    DescendingOrder(const MyContainer<T>& container);
    DescendingOrder begin() const;
    DescendingOrder end() const;
    const T& operator*() const;
    DescendingOrder& operator++();
    bool operator!=(const DescendingOrder& other) const;
    bool operator==(const DescendingOrder& other) const;
};

template <typename T>
class MyContainer<T>::SideCrossOrder {
private:
    std::vector<T> ordered_elements;
    size_t current_index;
    
public:
    SideCrossOrder(const MyContainer<T>& container);
    SideCrossOrder begin() const;
    SideCrossOrder end() const;
    const T& operator*() const;
    SideCrossOrder& operator++();
    bool operator!=(const SideCrossOrder& other) const;
    bool operator==(const SideCrossOrder& other) const;
};

template <typename T>
class MyContainer<T>::ReverseOrder {
private:
    const MyContainer<T>& container_ref;
    size_t current_index;
    
public:
    ReverseOrder(const MyContainer<T>& container);
    ReverseOrder begin() const;
    ReverseOrder end() const;
    const T& operator*() const;
    ReverseOrder& operator++();
    bool operator!=(const ReverseOrder& other) const;
    bool operator==(const ReverseOrder& other) const;
};

template <typename T>
class MyContainer<T>::Order {
private:
    const MyContainer<T>& container_ref;
    size_t current_index;
    
public:
    Order(const MyContainer<T>& container);
    Order begin() const;
    Order end() const;
    const T& operator*() const;
    Order& operator++();
    bool operator!=(const Order& other) const;
    bool operator==(const Order& other) const;
};

template <typename T>
class MyContainer<T>::MiddleOutOrder {
private:
    std::vector<T> ordered_elements;
    size_t current_index;
    
public:
    MiddleOutOrder(const MyContainer<T>& container);
    MiddleOutOrder begin() const;
    MiddleOutOrder end() const;
    const T& operator*() const;
    MiddleOutOrder& operator++();
    bool operator!=(const MiddleOutOrder& other) const;
    bool operator==(const MiddleOutOrder& other) const;
};

} // namespace containers

#include "MyContainer.tpp"

#endif // MYCONTAINER_HPP