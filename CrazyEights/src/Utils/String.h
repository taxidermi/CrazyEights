#pragma once
#include <algorithm>
#include <cctype>
#include <string>

/**
 * Utility functions for string types.
 */
namespace Utils::String
{
    static std::string ToLower(std::string string)
    {
        std::ranges::transform(string, string.begin(),
                               [](const unsigned char c){ return std::tolower(c); });
        return string;
    }

    static std::string ToUpper(std::string string)
    {
        std::ranges::transform(string, string.begin(),
                               [](const unsigned char c){ return std::toupper(c); });
        return string;
    }
}
