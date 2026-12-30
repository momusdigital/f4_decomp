// Functions of bnet/VCCS/Currency/Info in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <type_traits>

// @f4 0x142611f30
namespace ns_bnet_VCCS_Currency_Info_ctor {
// src: shared symbol map (DynFixedString: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString
{
public:
    DynFixedString(const DynFixedString& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
    }
    ~DynFixedString();

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class LocalDynFixedString;
void bnet_impl_detail_FixedString_Append_80_uint64(LocalDynFixedString* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (bnet_impl_detail_FixedString_Append_80_uint64): the same string with an 80-byte buffer
class LocalDynFixedString
{
public:
    LocalDynFixedString(const LocalDynFixedString& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        bnet_impl_detail_FixedString_Append_80_uint64(this, rhs.GetString(), len);
    }
    ~LocalDynFixedString();

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string, held in an optional
// (callers copy it only when the flag after it is set)
struct StringRecord
{
    StringRecord(const StringRecord& rhs);

    DynFixedString kFirst;    // +00
    DynFixedString kSecond;   // +30
    int iValue;                         // +60
    LocalDynFixedString kThird;    // +68
};

StringRecord::StringRecord(const StringRecord& rhs) :
    kFirst(rhs.kFirst), kSecond(rhs.kSecond), iValue(rhs.iValue), kThird(rhs.kThird)
{
}
}   // namespace ns_bnet_VCCS_Currency_Info_ctor

// @f4 0x1426121d0
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

void bnet_VCCS_Currency_Info_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value421 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value421);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value691 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value691);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}

// @f4 0x1426908b0
namespace ns_bnet_VCCS_Currency_Info_operator_assign {
// src: shared symbol map (DynFixedString: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString
{
public:
    DynFixedString& operator=(const DynFixedString& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
        return *this;
    }

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class LocalDynFixedString;
void bnet_impl_detail_FixedString_Append_80_uint64(LocalDynFixedString* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (bnet_impl_detail_FixedString_Append_80_uint64): the same string with an 80-byte buffer
class LocalDynFixedString
{
public:
    LocalDynFixedString& operator=(const LocalDynFixedString& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        bnet_impl_detail_FixedString_Append_80_uint64(this, rhs.GetString(), len);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string (its copy constructor is
// 0x142611f30)
struct StringRecord
{
    StringRecord& operator=(const StringRecord& rhs);

    DynFixedString kFirst;    // +00
    DynFixedString kSecond;   // +30
    int iValue;                         // +60
    LocalDynFixedString kThird;    // +68
};

// src: reasoned (member-wise copy assignment)
StringRecord& StringRecord::operator=(const StringRecord& rhs)
{
    kFirst = rhs.kFirst;
    kSecond = rhs.kSecond;
    iValue = rhs.iValue;
    kThird = rhs.kThird;
    return *this;
}
}   // namespace ns_bnet_VCCS_Currency_Info_operator_assign
