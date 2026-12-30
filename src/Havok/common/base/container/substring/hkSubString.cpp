// Functions of Havok/common/base/container/substring/hkSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419416c0  Havok/common/base/container/substring/hkSubString.cpp:90
extern uint64_t hkString_strLen(uint64_t);

void hkSubString_operator_assign(int64_t *argument1,int64_t rhs)
{
  int strLen;

  *argument1 = rhs;
  strLen = (int)hkString_strLen((uint64_t)(rhs));
  argument1[1] = (int64_t)strLen + *argument1;
  return;
}

// @f4 0x1419416f0  Havok/common/base/container/substring/hkSubString.cpp:55
struct CharRange {
    char* begin;
    char* end;
};

void hkString_strNcpy(char* dest, const char* src, int length);
int hkString_atoi(char* buffer, int base);

int hkSubString_getInt(CharRange* range)
{
    int length = (int)range->end - (int)range->begin;
    if (length > 0x14)
        return 0;

    char buffer[0x20];
    hkString_strNcpy(buffer, range->begin, length);
    buffer[range->end - range->begin] = 0;
    return hkString_atoi(buffer, 10);
}

// @f4 0x1419417d0  Havok/common/base/container/substring/hkSubString.cpp:41
struct StringRange
{
    const uint8_t* begin;
    const uint8_t* end;
};

bool* hkSubString_operator_eq_char(StringRange* range, bool* result, const uint8_t* rhs)
{
    const uint8_t* current = range->begin;
    const uint8_t* last = range->end;
    while (current < last)
    {
        uint8_t c = *rhs;
        if (c == 0)
            break;
        if (*current != c)
        {
            *result = false;
            return result;
        }
        ++current;
        ++rhs;
    }
    bool equal = (current == last && *rhs == 0);
    *result = equal;
    return result;
}

// @f4 0x141941820  Havok/common/base/container/substring/hkSubString.cpp:15
struct hkSubString
{
    hkBool operator==(const hkSubString& rhs) const;
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 0x141941820
hkBool hkSubString::operator==(const hkSubString& rhs) const
{
    if (m_start == rhs.m_start)
        return hkBool(m_end == rhs.m_end);
    const int len = length();
    if (len != rhs.length())
        return hkBool(false);
    const char* a = m_start;
    const char* b = rhs.m_start;
    for (int i = 0; i < len; ++i)
    {
        if (a[i] != b[i])
            return hkBool(false);
    }
    return hkBool(true);
}

// @f4 0x141941890  Havok/common/base/container/substring/hkSubString.cpp:71
extern void hkOstream_write(uint64_t, uint64_t, uint32_t);

uint64_t operator_shl(uint64_t stream,int *text)
{
  hkOstream_write((uint64_t)(stream), (uint64_t)(*(uint64_t *)text), (uint32_t)(text[2] - *text));
  return stream;
}
