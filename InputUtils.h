#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include <string>

// ============================================================================
// CET211 - Project 05: RoboWarehouse (Team T22)
// File: InputUtils.h
// Description: Safe line-based console input helpers and string utilities
//              to prevent stream crashes, partial reads, and integer overflow.
// ============================================================================

std::string trimString(const std::string& text);
std::string toUpperString(const std::string& text);

// Reads one line safely from std::cin; returns false on EOF.
bool readLineSafe(std::string& outLine);

// Parses a non-negative integer (0 .. INT_MAX) from a string without overflow.
bool parseNonNegativeInt(const std::string& text, int& outValue);

// Parses a strictly positive integer (1 .. INT_MAX) from a string.
bool parsePositiveInt(const std::string& text, int& outValue);

// Parses a single product character ('A', 'B', or 'C', case-insensitive).
bool parseProductChar(const std::string& text, char& outProduct);

#endif // INPUT_UTILS_H
