// Functions of bscore/BSStringUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141b13b50  bscore/BSStringUtilities.cpp:15
bool BSStringUtilities_IsWhitespace(char acTestChar)
{
    switch (acTestChar)
    {
    case '\t':
    case '\n':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}

// @f4 0x141b13b80  bscore/BSStringUtilities.cpp:24
// True when the text is null, empty or only spaces, tabs and line breaks.
bool BSStringUtilities_IsWhitespaceString(const char* apcTestString)
{
    bool blank = true;
    while (blank)
    {
        if (!apcTestString || !*apcTestString)
        {
            break;
        }
        char c = *apcTestString;
        blank = c == ' ' || c == '\t' || c == '\n' || c == '\r';
        ++apcTestString;
    }
    return blank;
}

// @f4 0x141b13bc0  bscore/BSStringUtilities.cpp:39
// Checks that a string is a plain number: digits, at most one decimal point,
// and an optional leading minus sign.
// src: reasoned name
bool IsValidNumberString(const char* apTestString)
{
    bool valid = true;
    bool seenDot = false;
    bool allowSign = true;

    while (valid) {
        if (apTestString == NULL || *apTestString == '\0')
            break;

        char c = *apTestString;
        if (c == '.') {
            valid = !seenDot;
            seenDot = true;
        } else {
            valid = (c >= '0' && c <= '9') || (allowSign && c == '-');
        }

        ++apTestString;
        allowSign = false;
    }

    return valid;
}

// @f4 0x141b13c20  bscore/BSStringUtilities.cpp:65
// Removes trailing whitespace from a null-terminated string in place.
char* BSStringUtilities_Rstrip(char* apString)
{
    size_t length = strlen(apString);
    while (length >= 1)
    {
        char c = apString[length - 1];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
            break;
        --length;
    }
    apString[length] = 0;
    return apString;
}

// @f4 0x141b13c80  bscore/BSStringUtilities.cpp:78
inline bool IsSpace(char c)
{
    switch (c)
    {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
        return true;
    }
    return false;
}

namespace BSStringUtilities
{
    char* Strip(char* apString);
}

// src: PC_PDB_2019 0x141b13c80
char* BSStringUtilities::Strip(char* apString)
{
    size_t len = strlen(apString);
    while (len >= 1 && IsSpace(apString[len - 1]))
        --len;
    apString[len] = 0;
    while (IsSpace(*apString))
        ++apString;
    return apString;
}

// @f4 0x141b13cf0  bscore/BSStringUtilities.cpp:95
// src: reasoned name; finds inclusive bounds after trimming ASCII whitespace.
bool FindTrimmedStringBounds(const char* apString, size_t* aruiStart, size_t* aruiEnd)
{
    bool found = false;
    if (apString) {
        size_t length = strlen(apString);
        size_t end = 0;
        size_t begin = length;
        for (size_t index = 0; index < length; ++index) {
            switch (apString[index]) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                break;
            default:
                begin = begin < index ? begin : index;
                end = end > index ? end : index;
                break;
            }
        }
        if (begin <= end && begin < length) {
            *aruiStart = begin;
            *aruiEnd = end;
            found = true;
        }
    }
    return found;
}
