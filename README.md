# MyContainer - C++ Containers Assignment

**Email:** yaacovkrawiec@gmail.com

## Project Overview

This project implements a generic container class `MyContainer` that supports comparable types (integers, doubles, strings, etc.) with dynamic addition and removal of elements. The container provides six different iterator types for traversing elements in various orders.

## Features

### MyContainer Class
- **Template-based**: Supports any comparable type (default: `int`)
- **Dynamic operations**: Add and remove elements at runtime
- **Type safety**: Proper error handling with exceptions
- **Memory safe**: No memory leaks, validated with valgrind

### Supported Iterator Types

1. **AscendingOrder**: Traverses elements from smallest to largest
   - Example: `[7,15,6,1,2]` → `1,2,6,7,15`

2. **DescendingOrder**: Traverses elements from largest to smallest  
   - Example: `[7,15,6,1,2]` → `15,7,6,2,1`

3. **SideCrossOrder**: Alternates between smallest and largest remaining elements
   - Example: `[7,15,6,1,2]` → `1,15,2,7,6`

4. **ReverseOrder**: Traverses elements in reverse insertion order
   - Example: `[7,15,6,1,2]` → `2,1,6,15,7`

5. **Order**: Traverses elements in insertion order
   - Example: `[7,15,6,1,2]` → `7,15,6,1,2`

6. **MiddleOutOrder**: Starts from middle, then alternates left-right
   - Example: `[7,15,6,1,2]` → `6,15,1,7,2`

## File Structure

```
containers_assignment/
├── include/            # Header files
│   ├── MyContainer.hpp # Main header file with class declarations
│   ├── MyContainer.tpp # Template implementation file
│   └── doctest.hpp     # Unit testing framework
├── src/                # Source files
│   └── Demo.cpp        # Demonstration program
├── tests/              # Test files
│   └── test.cpp        # Unit tests using doctest
├── Makefile           # Build system with organized structure
└── README.md          # This documentation
```

## Class Architecture

### MyContainer Template Class
- **Namespace**: `containers`
- **Private members**: 
  - `std::vector<T> elements` - Internal storage
- **Public methods**:
  - `void add(const T& element)` - Add element to container
  - `void remove(const T& element)` - Remove all instances of element
  - `size_t size() const` - Get container size
  - Iterator getters for all six iterator types
  - `operator<<` for output streaming

### Iterator Classes
Each iterator is implemented as a nested class within `MyContainer` and provides:
- `begin()` and `end()` methods for range-based iteration
- `operator*()` for element access
- `operator++()` for advancement
- `operator!=()` for comparison

## Build Instructions

The project uses a Makefile with the following targets:

### Required Targets

```bash
# Build and run the demonstration program
make Main

# Build and run unit tests
make test

# Run memory leak detection with valgrind
make valgrind

# Clean all generated files
make clean
```

### Additional Targets

```bash
# Build all executables
make all

# Show help message
make help
```

## Usage Examples

### Basic Container Operations

```cpp
#include "MyContainer.hpp"
using namespace containers;

MyContainer<int> container;
container.add(7);
container.add(15);
container.add(6);

std::cout << container << std::endl;  // Output: [7, 15, 6]
std::cout << "Size: " << container.size() << std::endl;  // Output: Size: 3

container.remove(15);  // Removes all instances of 15
```

### Iterator Usage

```cpp
// Ascending order iteration
auto ascIter = container.getAscendingIterator();
for (auto it = ascIter.begin(); it != ascIter.end(); ++it) {
    std::cout << *it << " ";
}

// Range-based for loop (with Order iterator)
auto orderIter = container.getOrderIterator();
for (auto it = orderIter.begin(); it != orderIter.end(); ++it) {
    std::cout << *it << " ";
}
```

### Different Data Types

```cpp
// String container
MyContainer<std::string> stringContainer;
stringContainer.add("hello");
stringContainer.add("world");

// Double container  
MyContainer<double> doubleContainer;
doubleContainer.add(3.14);
doubleContainer.add(2.71);
```

## Error Handling

The container implements proper error handling:

- **Invalid removal**: Throws `std::runtime_error` when trying to remove non-existent elements
- **Iterator bounds**: Throws `std::out_of_range` when dereferencing invalid iterators
- **Input validation**: All operations validate input and container state

## Testing

The project includes comprehensive unit tests covering:

- Basic container operations (add, remove, size)
- All iterator types with various data sets
- Edge cases (empty containers, single elements)
- Error conditions and exception handling
- Multiple data types (int, string, double)

Run tests with:
```bash
make test
```

## Memory Management

The implementation uses RAII principles and standard containers to ensure:
- No memory leaks
- Exception safety
- Automatic cleanup

Verify with valgrind:
```bash
make valgrind
```

## Implementation Notes

### Design Decisions

1. **Template-based design**: Allows support for any comparable type while maintaining type safety
2. **Nested iterator classes**: Encapsulates iterator logic within the container class
3. **Standard library usage**: Leverages `std::vector` for reliable memory management
4. **Exception-based error handling**: Provides clear error reporting for invalid operations

### Iterator Implementation Details

- **AscendingOrder/DescendingOrder**: Create sorted copies of elements
- **SideCrossOrder**: Pre-computes alternating smallest/largest sequence
- **Order/ReverseOrder**: Direct access to original vector with index manipulation  
- **MiddleOutOrder**: Pre-computes middle-out sequence for efficient iteration

### Performance Considerations

- Sorting iterators have O(n log n) construction time
- Most iterators have O(1) increment and dereference operations
- Memory usage is optimized by reusing containers where possible

## Author

**Email:** yaacovkrawiec@gmail.com