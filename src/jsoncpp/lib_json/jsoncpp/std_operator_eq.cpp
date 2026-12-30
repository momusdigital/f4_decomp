#include "f4_common.h"

extern "C" int memcmp(const void* buf1, const void* buf2, size_t count);

class JsonValue
{
public:
    bool operator==(const JsonValue& other) const;
};

struct JsonCZString
{
    const char* str;
    uint32_t lengthFlags;
};

struct JsonPair
{
    JsonCZString first;
    JsonValue second;
};

extern bool Json_Value_operator_eq(const JsonValue& left, const JsonValue& right);

// src: PC_PDB_2019 0x1414827e0
bool operator==(const JsonPair& _Left, const JsonPair& _Right)
{
    bool equal;

    if (!_Left.first.str) {
        uint32_t rightFlags = _Right.first.lengthFlags;
        equal = _Left.first.lengthFlags == rightFlags;
    }
    else {
        uint32_t leftLength = _Left.first.lengthFlags >> 2;
        uint32_t rightLength = _Right.first.lengthFlags >> 2;
        if (leftLength != rightLength)
            equal = false;
        else
            equal = memcmp(_Left.first.str, _Right.first.str, leftLength) == 0;
    }

    if (equal && Json_Value_operator_eq(_Left.second, _Right.second))
        return true;
    return false;
}
