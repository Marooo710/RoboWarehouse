#include "InputUtils.h"
#include <iostream>
#include <climits>
#include <cctype>

// ============================================================================
// CET211 - Project 05: RoboWarehouse (Team T22)
// File: InputUtils.cpp
// Description: Implementation of safe console input and validation helpers.
// ============================================================================

std::string trimString(const std::string& text) {
    int start = 0;
    int length = static_cast<int>(text.length());

    while (start < length && std::isspace(static_cast<unsigned char>(text[start]))) {
        start++;
    }

    int end = length - 1;
    while (end >= start && std::isspace(static_cast<unsigned char>(text[end]))) {
        end--;
    }

    if (start > end) {
        return "";
    }
    return text.substr(start, end - start + 1);
}

std::string toUpperString(const std::string& text) {
    std::string result = text;
    for (int i = 0; i < static_cast<int>(result.length()); i++) {
        result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

bool readLineSafe(std::string& outLine) {
    if (!std::getline(std::cin, outLine)) {
        return false;
    }
    return true;
}

bool parseNonNegativeInt(const std::string& text, int& outValue) {
    std::string trimmed = trimString(text);
    if (trimmed.empty()) {
        return false;
    }

    int index = 0;
    if (trimmed[0] == '+') {
        if (trimmed.length() == 1) {
            return false;
        }
        index = 1;
    } else if (trimmed[0] == '-') {
        return false;
    }

    int result = 0;
    for (int i = index; i < static_cast<int>(trimmed.length()); i++) {
        unsigned char ch = static_cast<unsigned char>(trimmed[i]);
        if (!std::isdigit(ch)) {
            return false;
        }

        int digit = trimmed[i] - '0';
        if (result > (INT_MAX - digit) / 10) {
            return false; // Overflow guard
        }
        result = result * 10 + digit;
    }

    outValue = result;
    return true;
}

bool parsePositiveInt(const std::string& text, int& outValue) {
    int parsed = 0;
    if (!parseNonNegativeInt(text, parsed)) {
        return false;
    }
    if (parsed <= 0) {
        return false;
    }
    outValue = parsed;
    return true;
}

bool parseProductChar(const std::string& text, char& outProduct) {
    std::string trimmed = trimString(text);
    if (trimmed.length() != 1) {
        return false;
    }

    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(trimmed[0])));
    if (upper != 'A' && upper != 'B' && upper != 'C') {
        return false;
    }

    outProduct = upper;
    return true;
}
