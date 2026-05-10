#pragma once
#include <iostream>
#include <string>
#include <sstream>

// Helper: print one "name: value" pair
template<typename T>
void print_one(const char* name, const T& value) {
    std::cout << name << ": " << value << "  ";
}

// Variadic expansion
template<typename... Args>
void debug_impl(const char* names, Args&&... args) {
    std::istringstream iss(names);
    std::string name;
    // Split by comma and match with args
    int unpack[] = { (std::getline(iss, name, ','), print_one(name.c_str(), args), 0)... };
    (void)unpack;
    std::cout << "\n";
}

// Macro to capture variable names as string
#define debug(...) debug_impl(#__VA_ARGS__, __VA_ARGS__)