// Functions of Scaleform/kernel/SF_Std in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <wchar.h>

// @f4 0x14210fc30  Scaleform/kernel/sf_alg.h:515
extern "C" {
    typedef bool (*Scaleform_Alg_LowerBoundSliced_GUnicodePairType_641_Cmp)(void* elem, uint16_t value);
}

extern "C" int64_t Scaleform_Alg_LowerBoundSliced_GUnicodePairType_641(void* base, int64_t lo, int64_t hi, uint16_t* key, Scaleform_Alg_LowerBoundSliced_GUnicodePairType_641_Cmp cmp)
{
    int64_t count = hi - lo;
    int64_t pos = lo;
    if (count > 0) {
        do {
            uint16_t value = *key;
            int64_t half = count >> 1;
            int64_t mid = half + pos;
            if (cmp((uint8_t*)base + mid * 4, value)) {
                pos = mid + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return pos;
}

// @f4 0x14210fcd0  Scaleform/kernel/sf_alg.h:515
extern "C" {
    typedef bool (*Scaleform_Alg_LowerBoundSliced_GUnicodePairType_641_Cmp)(void* elem, uint16_t value);
}

extern "C" int64_t Scaleform_Alg_LowerBoundSliced_GUnicodePairType_677(void* base, int64_t lo, int64_t hi, uint16_t* key, Scaleform_Alg_LowerBoundSliced_GUnicodePairType_641_Cmp cmp)
{
    int64_t count = hi - lo;
    int64_t pos = lo;
    if (count > 0) {
        do {
            uint16_t value = *key;
            int64_t half = count >> 1;
            int64_t mid = half + pos;
            if (cmp((uint8_t*)base + mid * 4, value)) {
                pos = mid + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return pos;
}

// @f4 0x14210fd80  Scaleform/kernel/SF_Std.h:145
void strcpy_s_2(void* object);

void* Scaleform_SFstrcpy(void* object)
{
    strcpy_s_2(object);
    return object;
}

// @f4 0x14210fda0  Scaleform/kernel/SF_Std.cpp:29
void stricmp();

void Scaleform_SFstricmp(void)
{
    stricmp();
    return;
}

// @f4 0x14210fdb0  Scaleform/kernel/SF_Std.cpp:63
namespace ns_Scaleform_SFstrnicmp {
// src: PC_PDB_2019 0x14210fdb0
extern "C" int __cdecl _strnicmp(const char* a, const char* b, unsigned __int64 count);

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210fdb0
    int SFstrnicmp(const char* a, const char* b, unsigned __int64 count)
    {
        return _strnicmp(a, b, count);
    }
}
}   // namespace ns_Scaleform_SFstrnicmp

// @f4 0x14210fe70  Scaleform/kernel/SF_Std.cpp:1042
namespace ns_Scaleform_SFtowlower {
namespace Scaleform {

typedef unsigned short UInt16;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

struct GUnicodePairType {
    UInt16 Key;
    UInt16 Value;
};

}

// The two-level bit table of characters that have a lower-case form, and the sorted table of their pairs.
extern const Scaleform::UInt16 UnicodeToLowerBits[];
extern const Scaleform::GUnicodePairType UnicodeToLowerTable[677];

namespace Scaleform {

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) {
        return false;
    }
    if (offset == 1) {
        return true;
    }
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline bool CmpUnicodeKey(const GUnicodePairType& a, UInt16 b)
{
    return a.Key < b;
}

namespace Alg {

template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return (UPInt)first;
}

}

// src: PC_PDB_2019 0x14210fe70
int SFtowlower(wchar_t charCode)
{
    if (UnicodeCharIs(UnicodeToLowerBits, charCode)) {
        UPInt idx = Alg::LowerBoundSliced(UnicodeToLowerTable, 0, sizeof(UnicodeToLowerTable) / sizeof(UnicodeToLowerTable[0]) - 1, (UInt16)charCode, CmpUnicodeKey);
        return UnicodeToLowerTable[idx].Value;
    }
    return charCode;
}

}
}   // namespace ns_Scaleform_SFtowlower

// @f4 0x14210ff10  Scaleform/kernel/SF_Std.cpp:1024
namespace ns_Scaleform_SFtowupper {
extern "C" const unsigned short UnicodeToUpperBits[1];
extern "C" const unsigned short UnicodeToUpperTable[1280];

// src: PC_PDB_2019 0x14210ff10
namespace Scaleform
{
static inline int CheckCharBitmap(const unsigned short* table, wchar_t charCode)
{
    unsigned int page = table[charCode >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return 1;
    return (table[page + ((charCode >> 4) & 0xf)] & (1 << (charCode & 0xf))) != 0;
}

int SFtowupper(wchar_t charCode)
{
    if (CheckCharBitmap(UnicodeToUpperBits, charCode))
    {
        __int64 first = 0;
        __int64 count = 0x280;
        while (count > 0)
        {
            __int64 step = count >> 1;
            __int64 mid = first + step;
            if (UnicodeToUpperTable[mid * 2] < charCode)
            {
                first = mid + 1;
                count -= step + 1;
            }
            else
            {
                count = step;
            }
        }
        return UnicodeToUpperTable[first * 2 + 1];
    }
    return charCode;
}
}
}   // namespace ns_Scaleform_SFtowupper

// @f4 0x14210ffb0  Scaleform/kernel/SF_Std.cpp:128
void wcscat_s_2(void* object);

void* Scaleform_SFwcscat(void* object)
{
    wcscat_s_2(object);
    return object;
}

// @f4 0x14210ffd0  Scaleform/kernel/SF_Std.cpp:158
namespace ns_Scaleform_SFwcscmp {
// Scaleform::SFwcscmp - 0x14210ffd0, 30 bytes.
// The engine's own wide-string compare, declared in the Scaleform kernel header
// SF_Std.h ("int SF_CDECL SFwcscmp(const wchar_t* a, const wchar_t* b)") and
// defined in SF_Std.cpp, where the Win32 build forwards to the C runtime.


namespace Scaleform
{

// src: PC_PDB_2019 0x14210ffd0
int SFwcscmp(const wchar_t* a, const wchar_t* b)
{
    return wcscmp(a, b);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_SFwcscmp

// @f4 0x14210fff0  Scaleform/kernel/SF_Std.cpp:89
void wcscpy_s_2(void* object);

void* Scaleform_SFwcscpy(void* object)
{
    wcscpy_s_2(object);
    return object;
}

// @f4 0x142110020  Scaleform/kernel/SF_Std.cpp:146
// Reasoned: the length of a 16-bit string.
uint64_t Scaleform_SFwcslen(const uint16_t* text)
{
    uint64_t length = (uint64_t)-1;
    do
        ++length;
    while (text[length] != 0);
    return length;
}

// @f4 0x142110030  Scaleform/kernel/SF_Std.cpp:106
void wcsncpy_s_2(void* object);

void* Scaleform_SFwcsncpy(void* object)
{
    wcsncpy_s_2(object);
    return object;
}
