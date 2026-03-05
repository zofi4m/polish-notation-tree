## Polish Notation Tree (C++)
This project is an implementation of a mathematical expression tree, built from a list of tokens in Polish (Prefix) Notation. Its main purpose was to practice C++11 features, like manual memory management and move semantics.

## Built with
- C++11
- STL (`std::vector`, `std::map`, `std::string`)

## Features
- recursive construction of a tree from a list of tokens
- evaluation of the expression for values provided during runtime
- move semantics and rvalue `operator+` overloads
    - optimized merging without unnecessary copies
- dynamic polymorphism (`Node` class with derived node types)
- Rule of Five implementation for `MyTree` and `Result` classes
- custom template `Result<T, E>` for error handling (similar to `std::expected`)
- exception handling (eg. zero division)
- manual memory management
