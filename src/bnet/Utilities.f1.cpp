// Functions of bnet/Utilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>

// @f4 0x14264ad50
// No symbol or RTTI names this function or its callees: the types below are reasoned from the code, and their names
// and field names are guesses.

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);   // frees memory

// A string with inline storage (bnet_impl_UUID_ToString returns pInline while the string is empty); returned by value from
// bnet_impl_UUID_ctor and freed when its data is set.
struct String
{
    ~String() throw()
    {
        if (pData)
            bnet_impl_detail_ToValue_ctor_helper(pData);
    }

    void* pData;          // +00
    void* pLast;          // +08
    void* pEnd;           // +10
    uint64_t uiField18;   // +18 meaning unknown
    char pInline[0x30];   // +20 inline storage
};

String bnet_impl_UUID_ctor();
void* bnet_impl_UUID_ToString(const String& arString);

// Three pointers of a growable array: first, last and end of storage.
struct Array
{
    Array() : pFirst(0), pLast(0), pEnd(0) {}
    ~Array();   // frees the storage; runs if bnet_impl_detail_FixedString_Append_char_40 throws

    void* pFirst;   // +00
    void* pLast;    // +08
    void* pEnd;     // +10
};

struct Result;
void bnet_impl_detail_FixedString_Append_char_40(Result* apResult, void* apData);

struct Result
{
    Result(void* apData) : uiField18(0), bField20(false)
    {
        kArray.pLast = kArray.pFirst;
        bnet_impl_detail_FixedString_Append_char_40(this, apData);
    }

    Array kArray;   // +00
    uint64_t uiField18;       // +18 meaning unknown
    bool bField20;            // +20 meaning unknown
};

Result bnet_Utilities_GenerateUUID()
{
    return Result(bnet_impl_UUID_ToString(bnet_impl_UUID_ctor()));
}
