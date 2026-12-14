#pragma once
// #pragma once prevents the header from being included multiple times within the same compilation unit.
// - # — This is a preprocessor directive.
// - pragma — I'm giving the compiler a special instruction.
// - once — Only process this header once per compilation unit.

#include <vector>

// const is short for constant. It tells the compiler that something cannot be modified through that variable or reference.
// equivalent to a java final

// short	    16 bits	                                ±32 thousand range
// int	        32 bits	                                ±2.1 billion
// long	        32 or 64 bits, depending on platform	Varies
// long long	64 bits or more	                        At least ±9.2 quintillion
long long final_altitude(const std::vector<int>& changes);
long long highest_altitude(const std::vector<int>& changes);
int first_below_ground(const std::vector<int>& changes);

// In C++, it's conventional to separate what a function is from how it works.
// .hpp is a header file that declares functions, classes and types, while the cpp implements it