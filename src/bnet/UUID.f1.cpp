// Functions of bnet/UUID in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <objbase.h>

// @f4 0x1426b96e0
extern void (*bnet_impl_detail_ToValue_ctor_helper)(char*);   // bnet free hook

// Owning character storage of a bnet string (field names inferred, as in 0x1426647d0).
struct CharVector
{
    char* pBegin;
    char* pEnd;
    char* pCapacityEnd;

    CharVector() : pBegin(0), pEnd(0), pCapacityEnd(0) {}
    ~CharVector()
    {
        if (pBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacityEnd = 0;
        }
    }
};

// bnet string with 40 inline characters (its FormatV caps the inline text at 39); name from the symbol map.
struct DynFixedString
{
    CharVector storage;
    size_t uiLength;
    char acInline[40];   // inline string storage including the terminator

    DynFixedString() : uiLength(0)
    {
        acInline[0] = '\0';
        storage.pEnd = storage.pBegin;
    }
};

DynFixedString* bnet_impl_detail_FixedString_format_40_1(DynFixedString* pString, const char* pFormat, ...);   // printf-style format

// A newly generated GUID written as lowercase hex text (class and member names are guesses).
struct GuidString
{
    DynFixedString kText;

    GuidString();
};

// src: reasoned name 0x1426b96e0 (constructor: CoCreateGuid, then formats the GUID into its text)
GuidString::GuidString()
{
    GUID kGuid;
    CoCreateGuid(&kGuid);
    bnet_impl_detail_FixedString_format_40_1(&kText, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        (unsigned char)(kGuid.Data1 >> 24), (unsigned char)(kGuid.Data1 >> 16),
        (unsigned char)(kGuid.Data1 >> 8), (unsigned char)kGuid.Data1,
        (unsigned char)(kGuid.Data2 >> 8), (unsigned char)kGuid.Data2,
        (unsigned char)(kGuid.Data3 >> 8), (unsigned char)kGuid.Data3,
        kGuid.Data4[0], kGuid.Data4[1], kGuid.Data4[2], kGuid.Data4[3],
        kGuid.Data4[4], kGuid.Data4[5], kGuid.Data4[6], kGuid.Data4[7]);
}
