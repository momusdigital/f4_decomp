#include "f4_common.h"

class NiString;
char* NiString_AllocateAndCopy(const char* string) throw();          // NiString::AllocateAndCopy
void NiString_Concatenate(NiString* string, const char* other);  // NiString::Concatenate(const char*)

// Gamebryo's reference-counted string: the handle points at the characters, the length is stored just before them.
// src: Gamebryo (NiString)
class NiString {
public:
    NiString(const char* string)
    {
        m_kHandle = NiString_AllocateAndCopy(string);
        CalcLength();
    }

    void CalcLength()
    {
        if (m_kHandle)
            ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
    }

    void Concatenate(const NiString& other) { NiString_Concatenate(this, other.m_kHandle); }

    char* m_kHandle;
};

// src: Gamebryo (NiString.cpp operator+)
NiString operator+(const char* left, const NiString& right)
{
    NiString result(left);
    result.Concatenate(right);
    return result;
}
