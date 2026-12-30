// Functions of Scaleform/gfx/GFx_ASString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1421abc40  Scaleform/gfx/GFx_ASString.cpp:137
namespace ns_Scaleform_GFx_ASConstString_AppendCharNode {
// Scaleform UTF8 encoding and string-node allocation used by the AS string pool.
void Scaleform_UTF8Util_EncodeChar(char* pbuff, unsigned __int64* pindex, unsigned int ch);

// src: PDB 1.10.155
namespace Scaleform
{
namespace GFx
{
struct ASStringManager;

struct ASStringNode
{
    const char* pData;          // 0x00
    ASStringManager* pManager;  // 0x08
    ASStringNode* pLower;       // 0x10, also the allocator chain link
    unsigned long RefCount;     // 0x18
    unsigned long HashFlags;    // 0x1c
    unsigned int Size;          // 0x20
};

struct ASStringManager
{
    ASStringNode* CreateStringNode(const char* pdata, unsigned __int64 size,
                                   const char* pbuff, unsigned __int64 length);
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;        // 0x00
};

class ASConstString : public ASStringNodeHolder
{
public:
    ASStringNode* AppendCharNode(unsigned long ch) const;  // src: PC_PDB_2019 0x1421abc40
};
}
}

// src: PC_PDB_2019 0x1421abc40
Scaleform::GFx::ASStringNode* Scaleform::GFx::ASConstString::AppendCharNode(unsigned long ch) const
{
    unsigned __int64 index = 0;
    char buff[8];

    Scaleform_UTF8Util_EncodeChar(buff, &index, ch);
    Scaleform::GFx::ASStringManager* manager = this->pNode->pManager;
    Scaleform::GFx::ASStringNode* result = manager->CreateStringNode(
        this->pNode->pData, this->pNode->Size, buff, index);
    if ((this->pNode->HashFlags & 0x8000000) != 0 && ch < 0x80)
        result->HashFlags |= 0x8000000;
    return result;
}
}   // namespace ns_Scaleform_GFx_ASConstString_AppendCharNode

// @f4 0x1421ac840  Scaleform/gfx/GFx_ASString.cpp:284
namespace ns_Scaleform_GFx_ASConstString_LocaleCompare_CaseCheck {
// The C runtime entry points this unit uses are declared here, so the calls
// bind to the executable's own thunks.
extern "C" size_t strlen(const char* pszText);
extern "C" int    wcscoll(const wchar_t* pstr1, const wchar_t* pstr2);
extern "C" int    _wcsicoll(const wchar_t* pstr1, const wchar_t* pstr2);

// ---------------------------------------------------------------------------
// Scaleform string types this function touches (stand-ins: the shared headers
// do not carry the Scaleform string unit yet).
// ---------------------------------------------------------------------------

namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;

// The global heap: allocation takes a size and an alignment, release a pointer.
class MemoryHeap
{
public:
    virtual void  vf000(); virtual void  vf001(); virtual void  vf002(); virtual void  vf003();
    virtual void  vf004(); virtual void  vf005(); virtual void  vf006(); virtual void  vf007();
    virtual void  vf008(); virtual void  vf009();
    virtual void* Alloc(UPInt size, UPInt alignment);   // 50
    virtual void* Realloc(void* pValue, UPInt size);    // 58
    virtual void  Free(void* pValue);                   // 60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace UTF8Util
{
    __int64  GetLength(const char* pstr, __int64 length);
    UPInt    DecodeString(wchar_t* pdest, const char* psrc, __int64 len);
}

namespace GFx
{

// One reference-counted text buffer: the manager keeps the UTF8 bytes, their
// byte count and a flag word beside them.
class ASStringNode
{
public:
    enum FlagConstants
    {
        Flag_CharLengthKnown = 0x08000000
    };

    const char* pData;              // 00
    char        pad08[0x14];        // 08
    UInt32      Flags;              // 1c
    UInt32      Length;             // 20
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;            // 00
};

class ASConstString : public ASStringNodeHolder
{
public:
    int LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const;
};

// The width of the stack buffers both UTF8 strings are decoded into; a longer
// string gets a heap buffer instead.
enum { LocaleStackBufSize = 250 };

// src: PC_PDB_2019 0x1421ac840
// Collates this string against pstr through wide-character collation, either
// case sensitively or not. Both UTF8 strings are decoded into wide buffers
// first: the stack buffers when they fit, the global heap otherwise.
int ASConstString::LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const
{
    if (len == UPInt(-1))
        len = strlen(pstr);

    UInt32 charLen = pNode->Length;
    if (!(pNode->Flags & ASStringNode::Flag_CharLengthKnown))
    {
        UInt32 knownLen = (UInt32)UTF8Util::GetLength(pNode->pData, charLen);
        if (knownLen == charLen)
            pNode->Flags |= ASStringNode::Flag_CharLengthKnown;
        charLen = knownLen;
    }

    UPInt wlen1 = charLen;

    wchar_t  buf1[LocaleStackBufSize];
    wchar_t  buf2[LocaleStackBufSize];

    wchar_t* pw1 = (wlen1 >= LocaleStackBufSize) ? (wchar_t*)Scaleform_Memory_pGlobalHeap->Alloc(wlen1 * 2 + 2, 0) : buf1;
    wchar_t* pw2 = (len >= LocaleStackBufSize) ? (wchar_t*)Scaleform_Memory_pGlobalHeap->Alloc(len * 2 + 2, 0) : buf2;

    UTF8Util::DecodeString(pw1, pNode->pData, pNode->Length);
    UTF8Util::DecodeString(pw2, pstr, len);

    int result = caseSensitive ? wcscoll(pw1, pw2) : _wcsicoll(pw1, pw2);

    if (pw1 != buf1)
        Scaleform_Memory_pGlobalHeap->Free(pw1);
    if (pw2 != buf2)
        Scaleform_Memory_pGlobalHeap->Free(pw2);

    return result;
}

}
}
}   // namespace ns_Scaleform_GFx_ASConstString_LocaleCompare_CaseCheck
