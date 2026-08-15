# Custom String Class — Dynamic Memory Management & Operator Overloading

A complete C++ project that implements a custom string-handling class (`MyString`) **from scratch**, without using `std::string` internally.  
The class manages its own **dynamically allocated character buffer** and demonstrates core C++ concepts required for academic submission and viva.

---

## Table of Contents

1. [Project Objective](#project-objective)
2. [Internal Architecture](#internal-architecture)
3. [OOP & Memory-Management Concepts](#oop--memory-management-concepts)
4. [Features Implemented](#features-implemented)
5. [Project Structure](#project-structure)
6. [How to Compile and Run](#how-to-compile-and-run)
7. [Sample Output](#sample-output)
8. [Memory-Management Explanation](#memory-management-explanation)

---

## Project Objective

Build a `MyString` class that:

- Stores characters in a **raw `char*` array** allocated with `new[]`.
- Releases memory in the destructor with `delete[]`.
- Performs **deep copy** in both the copy constructor and the assignment operator.
- Overloads operators (`+`, `==`, `!=`, `[]`, `<<`, `>>`) so the class behaves intuitively.
- Throws exceptions for invalid operations (e.g., out-of-range index).

This directly fulfils the assigned project requirements for Classes, Operator Overloading, and Dynamic Memory Management.

---

## Internal Architecture

```
MyString object
      |
      v
+---+---+---+---+---+---+---+
| G | a | u | r | a | v | \0|
+---+---+---+---+---+---+---+
            ^
         char* data        length = 6
```

Memory is allocated as:

```cpp
data = new char[length + 1];   // +1 for null terminator
```

and released as:

```cpp
delete[] data;
```

---

## OOP & Memory-Management Concepts

| Concept                   | Where Demonstrated                  |
|---------------------------|-------------------------------------|
| Classes and objects       | `MyString` class throughout         |
| Constructors              | Default, parameterised, copy        |
| Destructor                | `~MyString()`                       |
| Dynamic memory allocation | `new char[]` / `delete[]`           |
| Deep copy                 | Copy constructor & assignment       |
| Rule of Three             | Destructor + Copy ctor + `operator=`|
| Operator overloading      | `+`, `==`, `!=`, `[]`, `<<`, `>>`   |
| Encapsulation             | Private `data` and `length`         |
| Exception handling        | `std::out_of_range` in `operator[]` |
| Memory leak prevention    | `delete[]` in destructor & assignment|

---

## Features Implemented

| Feature                | Status |
|------------------------|--------|
| Default constructor    | ✅     |
| C-string constructor   | ✅     |
| Copy constructor       | ✅     |
| Destructor             | ✅     |
| Assignment operator    | ✅     |
| `operator+` (concat)   | ✅     |
| `operator==` (equality) | ✅    |
| `operator!=`            | ✅    |
| `operator[]` (index)   | ✅     |
| `operator<<` (output)  | ✅     |
| `operator>>` (input)   | ✅     |
| `size()`               | ✅     |
| `empty()`              | ✅     |
| `clear()`              | ✅     |
| `c_str()`              | ✅     |
| Bounds checking        | ✅     |
| Self-assignment safety | ✅     |
| Chained assignment     | ✅     |
| Nullptr safety         | ✅     |

---

## Project Structure

```
CustomStringProject/
│
├── MyString.h      ← Class declaration (header)
├── MyString.cpp    ← Full implementation of all member functions
├── main.cpp        ← 16 demonstration / test cases
└── README.md       ← This documentation file
```

---

## How to Compile and Run

### Using g++ (MinGW / GCC)

```bash
g++ -o MyString main.cpp MyString.cpp
./MyString
```

### Using Visual Studio Developer Command Prompt

```bash
cl /EHsc main.cpp MyString.cpp /Fe:MyString.exe
MyString.exe
```

### Using Code::Blocks / Dev-C++

1. Create a new **Console Application** project.
2. Add `MyString.h`, `MyString.cpp`, and `main.cpp` to the project.
3. Build and Run.

---

## Sample Output

```
========================================
       CUSTOM STRING CLASS PROJECT
  Dynamic Memory & Operator Overloading
========================================

--------------------------------------------
  TEST 1: Default Constructor
--------------------------------------------
Empty string: ""
Size:          0
Is empty?      Yes

--------------------------------------------
  TEST 2: Parameterised Constructor
--------------------------------------------
String 1: Gaurav  (size = 6)
String 2: Verma  (size = 5)

--------------------------------------------
  TEST 3: Concatenation (+)
--------------------------------------------
s1 + " " + s2 = Gaurav Verma
"" + s1     = Gaurav

--------------------------------------------
  TEST 7: Copy Constructor (Deep Copy)
--------------------------------------------
Original: Gaurav
Copied:   Gaurav

Memory addresses (should differ):
  original.c_str() @ 0x... 
  copied.c_str()   @ 0x...    <-- different address proves deep copy

After modifying copied[0] = 'Z':
  Original: Gaurav  (unchanged)
  Copied:   Zaurav  (modified)

--------------------------------------------
  TEST 11: Exception Handling (Invalid Index)
--------------------------------------------
Attempting test[100]...
Caught exception: MyString::operator[] — Index out of range

========================================
       ALL TESTS COMPLETED
========================================
```

*(Partial output shown — the full program runs 16 tests.)*

---

## Memory-Management Explanation

### Why Dynamic Allocation?

The string length is not known at compile time, so memory must be allocated at runtime using `new char[length + 1]`.

### Why Deep Copy?

A **shallow copy** only copies the pointer:

```
a.data ──┐
         ├──> "Gaurav\0"    ← SHARED memory (dangerous!)
b.data ──┘
```

When `a` is destroyed, `b.data` becomes a **dangling pointer**.  
Accessing it causes **undefined behaviour** or a **double-free crash**.

A **deep copy** allocates separate memory:

```
a.data ──> [ G | a | u | r | a | v | \0 ]    ← own memory
b.data ──> [ G | a | u | r | a | v | \0 ]    ← own memory
```

Both objects are fully independent.

### Rule of Three

Because `MyString` manages a heap resource (`new[]` / `delete[]`), it must define **all three**:

1. **Destructor** — releases the buffer.
2. **Copy constructor** — deep-copies into a new object.
3. **Copy assignment operator** — deep-copies into an existing object (freeing old memory first).

Omitting any one of these leads to memory leaks, dangling pointers, or double-free errors.

---

> **Note**: This project uses `<cstring>` functions (`strlen`, `strcpy`, `strcmp`) for character manipulation, but does **not** use `std::string` for storage — all memory management is manual.
