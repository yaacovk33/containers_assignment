// yaacovkrawiec@gmail.com

#ifndef MYCONTAINER_TPP
#define MYCONTAINER_TPP

namespace containers {

// MyContainer basic operations
template <typename T>
void MyContainer<T>::add(const T& element) {
    elements.push_back(element);
}

template <typename T>
void MyContainer<T>::remove(const T& element) {
    auto initial_size = elements.size();
    elements.erase(std::remove(elements.begin(), elements.end(), element), elements.end());
    
    if (elements.size() == initial_size) {
        throw std::runtime_error("Element not found in container");
    }
}

template <typename T>
size_t MyContainer<T>::size() const {
    return elements.size();
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const MyContainer<T>& container) {
    os << "[";
    for (size_t i = 0; i < container.elements.size(); ++i) {
        os << container.elements[i];
        if (i < container.elements.size() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

// Iterator getters
template <typename T>
typename MyContainer<T>::AscendingOrder MyContainer<T>::getAscendingIterator() const {
    return AscendingOrder(*this);
}

template <typename T>
typename MyContainer<T>::DescendingOrder MyContainer<T>::getDescendingIterator() const {
    return DescendingOrder(*this);
}

template <typename T>
typename MyContainer<T>::SideCrossOrder MyContainer<T>::getSideCrossIterator() const {
    return SideCrossOrder(*this);
}

template <typename T>
typename MyContainer<T>::ReverseOrder MyContainer<T>::getReverseIterator() const {
    return ReverseOrder(*this);
}

template <typename T>
typename MyContainer<T>::Order MyContainer<T>::getOrderIterator() const {
    return Order(*this);
}

template <typename T>
typename MyContainer<T>::MiddleOutOrder MyContainer<T>::getMiddleOutIterator() const {
    return MiddleOutOrder(*this);
}

// AscendingOrder iterator implementation
template <typename T>
MyContainer<T>::AscendingOrder::AscendingOrder(const MyContainer<T>& container) 
    : sorted_elements(container.elements), current_index(0) {
    std::sort(sorted_elements.begin(), sorted_elements.end());
}

template <typename T>
typename MyContainer<T>::AscendingOrder MyContainer<T>::AscendingOrder::begin() const {
    AscendingOrder iter(*this);
    iter.current_index = 0;
    return iter;
}

template <typename T>
typename MyContainer<T>::AscendingOrder MyContainer<T>::AscendingOrder::end() const {
    AscendingOrder iter(*this);
    iter.current_index = sorted_elements.size();
    return iter;
}

template <typename T>
const T& MyContainer<T>::AscendingOrder::operator*() const {
    if (current_index >= sorted_elements.size()) {
        throw std::out_of_range("Iterator out of range");
    }
    return sorted_elements[current_index];
}

template <typename T>
typename MyContainer<T>::AscendingOrder& MyContainer<T>::AscendingOrder::operator++() {
    ++current_index;
    return *this;
}

template <typename T>
bool MyContainer<T>::AscendingOrder::operator!=(const AscendingOrder& other) const {
    return current_index != other.current_index;
}

template <typename T>
bool MyContainer<T>::AscendingOrder::operator==(const AscendingOrder& other) const {
    return current_index == other.current_index;
}

// DescendingOrder iterator implementation
template <typename T>
MyContainer<T>::DescendingOrder::DescendingOrder(const MyContainer<T>& container) 
    : sorted_elements(container.elements), current_index(0) {
    std::sort(sorted_elements.begin(), sorted_elements.end(), std::greater<T>());
}

template <typename T>
typename MyContainer<T>::DescendingOrder MyContainer<T>::DescendingOrder::begin() const {
    DescendingOrder iter(*this);
    iter.current_index = 0;
    return iter;
}

template <typename T>
typename MyContainer<T>::DescendingOrder MyContainer<T>::DescendingOrder::end() const {
    DescendingOrder iter(*this);
    iter.current_index = sorted_elements.size();
    return iter;
}

template <typename T>
const T& MyContainer<T>::DescendingOrder::operator*() const {
    if (current_index >= sorted_elements.size()) {
        throw std::out_of_range("Iterator out of range");
    }
    return sorted_elements[current_index];
}

template <typename T>
typename MyContainer<T>::DescendingOrder& MyContainer<T>::DescendingOrder::operator++() {
    ++current_index;
    return *this;
}

template <typename T>
bool MyContainer<T>::DescendingOrder::operator!=(const DescendingOrder& other) const {
    return current_index != other.current_index;
}

template <typename T>
bool MyContainer<T>::DescendingOrder::operator==(const DescendingOrder& other) const {
    return current_index == other.current_index;
}

// SideCrossOrder iterator implementation
template <typename T>
MyContainer<T>::SideCrossOrder::SideCrossOrder(const MyContainer<T>& container) 
    : current_index(0) {
    std::vector<T> sorted_elems = container.elements;
    std::sort(sorted_elems.begin(), sorted_elems.end());
    
    size_t left = 0;
    size_t right = sorted_elems.size();
    bool pick_left = true;
    
    while (left < right) {
        if (pick_left) {
            ordered_elements.push_back(sorted_elems[left]);
            ++left;
        } else {
            --right;
            ordered_elements.push_back(sorted_elems[right]);
        }
        pick_left = !pick_left;
    }
}

template <typename T>
typename MyContainer<T>::SideCrossOrder MyContainer<T>::SideCrossOrder::begin() const {
    SideCrossOrder iter(*this);
    iter.current_index = 0;
    return iter;
}

template <typename T>
typename MyContainer<T>::SideCrossOrder MyContainer<T>::SideCrossOrder::end() const {
    SideCrossOrder iter(*this);
    iter.current_index = ordered_elements.size();
    return iter;
}

template <typename T>
const T& MyContainer<T>::SideCrossOrder::operator*() const {
    if (current_index >= ordered_elements.size()) {
        throw std::out_of_range("Iterator out of range");
    }
    return ordered_elements[current_index];
}

template <typename T>
typename MyContainer<T>::SideCrossOrder& MyContainer<T>::SideCrossOrder::operator++() {
    ++current_index;
    return *this;
}

template <typename T>
bool MyContainer<T>::SideCrossOrder::operator!=(const SideCrossOrder& other) const {
    return current_index != other.current_index;
}

template <typename T>
bool MyContainer<T>::SideCrossOrder::operator==(const SideCrossOrder& other) const {
    return current_index == other.current_index;
}

// ReverseOrder iterator implementation
template <typename T>
MyContainer<T>::ReverseOrder::ReverseOrder(const MyContainer<T>& container) 
    : container_ref(container), current_index(0) {
}

template <typename T>
typename MyContainer<T>::ReverseOrder MyContainer<T>::ReverseOrder::begin() const {
    ReverseOrder iter(container_ref);
    iter.current_index = 0;
    return iter;
}

template <typename T>
typename MyContainer<T>::ReverseOrder MyContainer<T>::ReverseOrder::end() const {
    ReverseOrder iter(container_ref);
    iter.current_index = container_ref.elements.size();
    return iter;
}

template <typename T>
const T& MyContainer<T>::ReverseOrder::operator*() const {
    if (current_index >= container_ref.elements.size()) {
        throw std::out_of_range("Iterator out of range");
    }
    return container_ref.elements[container_ref.elements.size() - 1 - current_index];
}

template <typename T>
typename MyContainer<T>::ReverseOrder& MyContainer<T>::ReverseOrder::operator++() {
    ++current_index;
    return *this;
}

template <typename T>
bool MyContainer<T>::ReverseOrder::operator!=(const ReverseOrder& other) const {
    return current_index != other.current_index;
}

template <typename T>
bool MyContainer<T>::ReverseOrder::operator==(const ReverseOrder& other) const {
    return current_index == other.current_index;
}

// Order iterator implementation
template <typename T>
MyContainer<T>::Order::Order(const MyContainer<T>& container) 
    : container_ref(container), current_index(0) {
}

template <typename T>
typename MyContainer<T>::Order MyContainer<T>::Order::begin() const {
    Order iter(container_ref);
    iter.current_index = 0;
    return iter;
}

template <typename T>
typename MyContainer<T>::Order MyContainer<T>::Order::end() const {
    Order iter(container_ref);
    iter.current_index = container_ref.elements.size();
    return iter;
}

template <typename T>
const T& MyContainer<T>::Order::operator*() const {
    if (current_index >= container_ref.elements.size()) {
        throw std::out_of_range("Iterator out of range");
    }
    return container_ref.elements[current_index];
}

template <typename T>
typename MyContainer<T>::Order& MyContainer<T>::Order::operator++() {
    ++current_index;
    return *this;
}

template <typename T>
bool MyContainer<T>::Order::operator!=(const Order& other) const {
    return current_index != other.current_index;
}

template <typename T>
bool MyContainer<T>::Order::operator==(const Order& other) const {
    return current_index == other.current_index;
}

// MiddleOutOrder iterator implementation
template <typename T>
MyContainer<T>::MiddleOutOrder::MiddleOutOrder(const MyContainer<T>& container) 
    : current_index(0) {
    if (container.elements.empty()) {
        return;
    }
    
    size_t size = container.elements.size();
    size_t middle = size / 2;
    
    ordered_elements.push_back(container.elements[middle]);
    
    size_t left = middle;
    size_t right = middle + 1;
    bool pick_left = true;
    
    while (left > 0 || right < size) {
        if (pick_left && left > 0) {
            --left;
            ordered_elements.push_back(container.elements[left]);
        } else if (!pick_left && right < size) {
            ordered_elements.push_back(container.elements[right]);
            ++right;
        }
        
        if (left == 0 && right >= size) {
            break;
        }
        
        if (left == 0) {
            pick_left = false;
        } else if (right >= size) {
            pick_left = true;
        } else {
            pick_left = !pick_left;
        }
    }
}

template <typename T>
typename MyContainer<T>::MiddleOutOrder MyContainer<T>::MiddleOutOrder::begin() const {
    MiddleOutOrder iter(*this);
    iter.current_index = 0;
    return iter;
}

template <typename T>
typename MyContainer<T>::MiddleOutOrder MyContainer<T>::MiddleOutOrder::end() const {
    MiddleOutOrder iter(*this);
    iter.current_index = ordered_elements.size();
    return iter;
}

template <typename T>
const T& MyContainer<T>::MiddleOutOrder::operator*() const {
    if (current_index >= ordered_elements.size()) {
        throw std::out_of_range("Iterator out of range");
    }
    return ordered_elements[current_index];
}

template <typename T>
typename MyContainer<T>::MiddleOutOrder& MyContainer<T>::MiddleOutOrder::operator++() {
    ++current_index;
    return *this;
}

template <typename T>
bool MyContainer<T>::MiddleOutOrder::operator!=(const MiddleOutOrder& other) const {
    return current_index != other.current_index;
}

template <typename T>
bool MyContainer<T>::MiddleOutOrder::operator==(const MiddleOutOrder& other) const {
    return current_index == other.current_index;
}

} // namespace containers

#endif // MYCONTAINER_TPP