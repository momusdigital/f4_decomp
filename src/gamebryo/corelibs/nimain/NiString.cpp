// Functions of gamebryo/corelibs/nimain/NiString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "shared/NiColorA.h"
#include "BSFixedString.h"
#include "types/NiString.h"

// @f4 0x142972320  gamebryo/corelibs/nimain/NiString.cpp:307
namespace ns_NiString_ctor_uint64 {
struct NiString {
    char* m_kHandle;
};
char* NiString_Allocate(void* source);

// Takes an empty text buffer from NiString_Allocate, storing its length in the header 8 bytes before it.
NiString* NiString_ctor_uint64(NiString* holder, void* stBuffLength)
{
    holder->m_kHandle = NiString_Allocate(stBuffLength);
    *holder->m_kHandle = 0;
    char* text = holder->m_kHandle;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace ns_NiString_ctor_uint64

// @f4 0x142972360  gamebryo/corelibs/nimain/NiString.cpp:315
namespace ns_NiString_ctor_int {
struct NiString {
    char* m_kHandle;
};
char* NiString_Allocate(void* source);

// Takes an empty text buffer of the size (none when negative) from NiString_Allocate, storing its length before it.
NiString* NiString_ctor_int(NiString* holder, int iBuffLength)
{
    holder->m_kHandle = NiString_Allocate(reinterpret_cast<void*>(static_cast<intptr_t>(iBuffLength < 0 ? 0 : iBuffLength)));
    *holder->m_kHandle = 0;
    char* text = holder->m_kHandle;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace ns_NiString_ctor_int

// @f4 0x1429723b0  gamebryo/corelibs/nimain/NiString.cpp:298
namespace ns_NiString_ctor_char {
struct CharacterStorage
{
    size_t allocationSize;
    size_t referenceCount;
    size_t length;
    char text[8];
};

struct NiString
{
    char* text;

    NiString* NiString_ctor_char(char character);

    void RefreshLength()
    {
        if (text)
        {
            size_t length = strlen(text);
            CharacterStorage* storage = reinterpret_cast<CharacterStorage*>(text - offsetof(CharacterStorage, text));
            storage->length = length;
        }
    }
};

void* NiMalloc_uint64(size_t allocationSize);

NiString* NiString::NiString_ctor_char(char ch)
{
    CharacterStorage* storage = static_cast<CharacterStorage*>(NiMalloc_uint64(sizeof(CharacterStorage)));
    storage->allocationSize = sizeof(CharacterStorage);
    storage->referenceCount = 1;
    storage->length = 0;
    char* buffer = storage->text;
    text = buffer;
    buffer[0] = ch;
    buffer[1] = '\0';
    RefreshLength();
    return this;
}
}   // namespace ns_NiString_ctor_char

// @f4 0x142972430  gamebryo/corelibs/nimain/NiString.cpp:326
namespace ns_NiString_ctor_char_2 {
struct NiString {
    char* m_kHandle;
};
char* NiString_AllocateAndCopy(void* source);

// Takes the text from NiString_AllocateAndCopy, storing its length in the header 8 bytes before it.
NiString* NiString_ctor_char_2(NiString* holder, void* pcStr)
{
    char* text = NiString_AllocateAndCopy(pcStr);
    holder->m_kHandle = text;
    if (text) {
        *reinterpret_cast<size_t*>(text - 8) = strlen(text);
    }
    return holder;
}
}   // namespace ns_NiString_ctor_char_2

// @f4 0x142972490  gamebryo/corelibs/nimain/NiString.cpp:332
namespace ns_NiString_ctor_BSFixedString {
extern void* BSFixedString_QString(void*);
extern char* NiString_AllocateAndCopy(void*);

struct StrHead {
    uint64_t len;
};

// Stand-in for the string owner (Q5 flagged until include/ has the class).
class NiString {
public:
    char* m_kHandle;            // +0x00

    NiString* NiString_ctor_BSFixedString(void* a2);
};

NiString* NiString::NiString_ctor_BSFixedString(void* kStr)
{
    m_kHandle = NiString_AllocateAndCopy(BSFixedString_QString(kStr));
    if (m_kHandle) {
        size_t n = (size_t)-1;
        do {
            n++;
        } while (m_kHandle[n] != 0);
        ((StrHead*)m_kHandle)[-1].len = n;
    }
    return this;
}
}   // namespace ns_NiString_ctor_BSFixedString

// @f4 0x1429724e0  gamebryo/corelibs/nimain/NiString.cpp:344
namespace ns_NiString_dtor {
struct NiString {
    char* m_kHandle;
};
void NiFree_NiMemoryDefines(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void NiString_dtor(NiString* holder)
{
    char* text = holder->m_kHandle;
    if (text) {
        _InterlockedDecrement64(reinterpret_cast<long long*>(text - 0x10));
        if (*reinterpret_cast<long long*>(text - 0x10) == 0) {
            if (holder->m_kHandle) {
                NiFree_NiMemoryDefines(holder->m_kHandle - 0x18);
                holder->m_kHandle = 0;
            }
        }
        holder->m_kHandle = 0;
    }
}
}   // namespace ns_NiString_dtor

// @f4 0x142972530  gamebryo/corelibs/nimain/NiString.cpp:350
// Returns the count stored 8 bytes before the data, or 0 for no data.
uint32_t NiString_Length(char** holder)
{
    char* data = *holder;
    if (!data) {
        return 0;
    }
    return *reinterpret_cast<uint32_t*>(data - 8);
}

// @f4 0x142972550  gamebryo/corelibs/nimain/NiString.cpp:356
struct StringHolder {
    uint64_t* data;
    bool NiString_IsEmpty() const;
};

bool StringHolder::NiString_IsEmpty() const
{
    uint64_t len = (data == nullptr ? 0 : data[-1]);
    return (uint32_t)len == 0;
}

// @f4 0x142972580  gamebryo/corelibs/nimain/NiString.cpp:362
namespace ns_NiString_Empty {
struct NiString {
    char* m_kHandle;
    void Empty();
};
void NiFree_NiMemoryDefines(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void NiString::Empty()
{
    char* text = m_kHandle;
    if (text) {
        _InterlockedDecrement64(reinterpret_cast<long long*>(text - 0x10));
        if (*reinterpret_cast<long long*>(text - 0x10) == 0) {
            if (m_kHandle) {
                NiFree_NiMemoryDefines(m_kHandle - 0x18);
                m_kHandle = 0;
            }
        }
        m_kHandle = 0;
    }
}
}   // namespace ns_NiString_Empty

// @f4 0x1429725f0  gamebryo/corelibs/nimain/NiString.cpp:379
namespace ns_NiString_SetAt {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x1429725f0
void NiString::SetAt(unsigned int ui, char c)
{
    unsigned int uiLength = Length();
    if (ui < uiLength)
    {
        CopyOnWrite();
        m_kHandle[ui] = c;
        if (c == 0)
            SetLength(ui);
    }
}
}   // namespace ns_NiString_SetAt

// @f4 0x142972770  gamebryo/corelibs/nimain/NiString.cpp:426
namespace ns_NiString_EqualsNoCase {
class NiString {
public:
    char* handle;
    unsigned int Length() const
    {
        size_t length = 0;
        if (handle)
            length = reinterpret_cast<const size_t*>(handle)[-1];
        return static_cast<unsigned int>(length);
    }
    int CompareNoCase(const char* text) const
    {
        if (!handle)
            return -*text;
        return _stricmp(handle, text);
    }
    bool EqualsNoCase(const char* text) const;
};

// src: PC_PDB_2019 0x142972770
bool NiString::EqualsNoCase(const char* pcStr) const
{
    if (!pcStr)
        return !handle;
    if (strlen(pcStr) != Length())
        return false;
    return CompareNoCase(pcStr) == 0;
}
}   // namespace ns_NiString_EqualsNoCase

// @f4 0x1429728f0  gamebryo/corelibs/nimain/NiString.cpp:481
// src: PC_PDB_2019 0x1429728f0 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_strpbrk;
void NiString_GetSubstring(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint8_t* NiString_GetSubstring_char(uint8_t* self, uint8_t* a1, uint32_t a2, uint8_t* a3)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((a2 < *(uint32_t*)((uint8_t*)(uint8_t*)t0 - 0x8))) {
            if (((uint64_t)a3 != (uint64_t)0)) {
                r1 = ((uint64_t (*)(uint64_t, uint8_t*))imp_strpbrk)((t0 + (uint64_t)a2), a3);
                t2 = imp_strpbrk;
                if ((r1 == (uint64_t)0)) {
                    *(uint64_t*)(a1) = (uint64_t)0;
                    return a1;
                } else {
                    NiString_GetSubstring(self, a1, a2, ((uint32_t)r1 - *(uint32_t*)(self)));
                    return a1;
                }
            } else {
                *(uint64_t*)(a1) = (uint64_t)0;
                return a1;
            }
        } else {
            *(uint64_t*)(a1) = (uint64_t)0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        return a1;
    }
}

// @f4 0x142972990  gamebryo/corelibs/nimain/NiString.cpp:498
namespace ns_NiString_Find {
// src: PC_PDB_2019 0x142972990

struct NiString
{
    char* m_kHandle;
    unsigned int Find(char c, unsigned int uiStart) const;
};

unsigned int NiString::Find(char c, unsigned int uiStart) const
{
    if (!m_kHandle || uiStart >= *(unsigned int*)(m_kHandle - 8))
        return 0xffffffff;
    const char* found = strchr(m_kHandle + uiStart, c);
    if (!found)
        return 0xffffffff;
    int offset = (int)(found - m_kHandle);
    return offset < 0 ? 0xffffffffu : (unsigned int)offset;
}
}   // namespace ns_NiString_Find

// @f4 0x1429729e0  gamebryo/corelibs/nimain/NiString.cpp:514
namespace ns_NiString_Find_2 {
struct NiString {
    char* m_kHandle;
    int Find(const char* sub, uint32_t start);
};

int NiString::Find(const char* pcStr, uint32_t uiStart)
{
    if (!m_kHandle || uiStart >= *(uint32_t*)(m_kHandle - 8) || !pcStr || !*pcStr)
        return -1;
    char* found = strstr(m_kHandle + uiStart, pcStr);
    if (!found)
        return -1;
    int index = (int)(found - m_kHandle);
    if (index < 0)
        index = -1;
    return index;
}
}   // namespace ns_NiString_Find_2

// @f4 0x142972a40  gamebryo/corelibs/nimain/NiString.cpp:435
namespace ns_NiString_Contains {
class NiString {
public:
    char* handle;
    unsigned int Length() const
    {
        return handle ? static_cast<unsigned int>(reinterpret_cast<const size_t*>(handle)[-1]) : 0;
    }

    unsigned int Find(const char* text, unsigned int start = 0) const
    {
        if (!handle || start >= Length() || !text || !*text)
            return static_cast<unsigned int>(-1);
        const char* found = strstr(handle + start, text);
        if (!found)
            return static_cast<unsigned int>(-1);
        int offset = static_cast<int>(found - handle);
        return offset < 0 ? static_cast<unsigned int>(-1) : offset;
    }

    bool Contains(const char* text) const;
};

// src: PC_PDB_2019 0x142972a40
bool NiString::Contains(const char* pcStr) const
{
    return Find(pcStr) != static_cast<unsigned int>(-1);
}
}   // namespace ns_NiString_Contains

// @f4 0x142972aa0  gamebryo/corelibs/nimain/NiString.cpp:440

bool NiString::ContainsNoCase(const char* pcStr) const
{
    const char* pcHandle = m_kHandle;
    if (pcHandle == pcStr && pcStr != NULL)
        return true;
    if (pcStr == NULL || pcHandle == NULL)
        return false;
    size_t stLen = strlen(pcStr);
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        if (_strnicmp(&pcHandle[ui], pcStr, stLen) == 0)
            return true;
    }
    return false;
}

// @f4 0x142972b70  gamebryo/corelibs/nimain/NiString.cpp:531
namespace ns_NiString_FindReverse {
class NiString
{
public:
    char* m_kHandle;

    unsigned int FindReverse(char c) const;
};

// src: PC_PDB_2019 0x142972b70
unsigned int NiString::FindReverse(char c) const
{
    if (m_kHandle == nullptr)
        return 0xFFFFFFFFu;
    const char* found = strrchr(m_kHandle, c);
    if (found == nullptr)
        return 0xFFFFFFFFu;
    if (c == 0)
        return 0xFFFFFFFFu;
    int diff = static_cast<int>(found - m_kHandle);
    return diff < 0 ? 0xFFFFFFFFu : static_cast<unsigned int>(diff);
}
}   // namespace ns_NiString_FindReverse

// @f4 0x142972bd0  gamebryo/corelibs/nimain/NiString.cpp:549
namespace ns_NiString_FindOneOf {
struct NiString
{
    int32_t NiString_FindOneOf(const char* characters, uint32_t start) const;

    char* m_kHandle;
};

// Returns the index of the first character at or after start that is one of characters, or -1 when there is none.
int32_t NiString::NiString_FindOneOf(const char* pcStr, uint32_t uiIndex) const
{
    if (!pcStr || !*pcStr || !m_kHandle)
        return -1;
    const char* found = strpbrk(m_kHandle + uiIndex, pcStr);
    if (!found)
        return -1;
    int32_t index = (int32_t)(found - m_kHandle);
    if (index < 0)
        index = -1;
    return index;
}
}   // namespace ns_NiString_FindOneOf

// @f4 0x142972c20  gamebryo/corelibs/nimain/NiString.cpp:1372
namespace ns_NiString_Mid {
void NiFree(void* pvMem) throw();
extern "C" char* NiString_Allocate(size_t stCount) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = NiString_Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    size_t Length() const
    {
        return m_kHandle == 0 ? 0 : GetLength(m_kHandle);
    }

    NiString Mid(unsigned int uiBegin, unsigned int uiCount) const throw();
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0) return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0) return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0) Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle) { NiFree(GetRealBufferStart(kHandle)); kHandle = 0; }
    }
    void CalcLength()
    {
        if (m_kHandle == 0) return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};


// src: PC_PDB_2019 0x142972c20
NiString NiString::Mid(unsigned int uiBegin, unsigned int uiCount) const throw()
{
    unsigned int uiEnd = uiBegin + uiCount;
    if (uiEnd > (unsigned int)Length() || uiCount == 0xffffffff)
        uiEnd = (unsigned int)Length();

    if (uiBegin < uiEnd && m_kHandle != 0 && uiBegin < (unsigned int)Length() && uiEnd <= (unsigned int)Length())
    {
        NiString kString(uiEnd - uiBegin + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiBegin) + 1, m_kHandle + uiBegin, uiEnd - uiBegin);
        kString.m_kHandle[uiEnd - uiBegin] = 0;
        kString.CalcLength();
        return kString;
    }
    return NiString();
}
}   // namespace ns_NiString_Mid

// @f4 0x142972f90  gamebryo/corelibs/nimain/NiString.cpp:1446
namespace ns_NiString_Replace {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    unsigned int Find(const char* pcString, unsigned int uiStart = 0) const
    {
        if (uiStart >= Length() || pcString[0] == '\0')
            return (unsigned int)-1;

        const char* pcFound = strstr(m_kHandle + uiStart, pcString);
        if (pcFound == 0)
            return (unsigned int)-1;

        int iIndex = (int)(pcFound - m_kHandle);
        if (iIndex < 0)
            return (unsigned int)-1;
        return iIndex;
    }
    void Replace(const char* pcWhatToReplace, const char* pcReplaceWith);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Replace: replaces every occurrence of pcWhatToReplace with pcReplaceWith.
// src: PC_PDB_2019 0x142972f90
void NiString::Replace(const char* pcWhatToReplace, const char* pcReplaceWith)
{
    if (pcWhatToReplace == 0 || pcReplaceWith == 0)
        return;

    unsigned int uiWhatLength = (unsigned int)strlen(pcWhatToReplace);
    unsigned int uiWithLength = (unsigned int)strlen(pcReplaceWith);
    unsigned int uiOccurrences = 0;
    unsigned int uiOrigLength = Length();
    unsigned int uiStart = 0;

    while (uiStart < uiOrigLength && uiStart != (unsigned int)-1)
    {
        uiStart = Find(pcWhatToReplace, uiStart);
        if (uiStart != (unsigned int)-1)
        {
            uiOccurrences++;
            uiStart += uiWhatLength;
        }
    }

    if (uiOccurrences > 0)
    {
        unsigned int uiNewLength = uiOrigLength + uiOccurrences * (uiWithLength - uiWhatLength);
        if (uiNewLength > uiOrigLength)
        {
            if (!Resize(uiNewLength - uiOrigLength))
                CopyOnWrite();
        }
        else
        {
            CopyOnWrite();
        }

        uiStart = 0;
        while (uiStart < uiNewLength && uiOccurrences > 0)
        {
            char* pcStart = strstr(m_kHandle + uiStart, pcWhatToReplace);
            char* pcEnd = pcStart + uiWhatLength;
            memmove(pcStart + uiWithLength, pcEnd, strlen(pcEnd) + 1);
            memcpy(pcStart, pcReplaceWith, uiWithLength);
            uiOccurrences--;
            uiStart = (unsigned int)(pcStart - m_kHandle) + uiWithLength;
        }

        CalcLength();
    }
}
}   // namespace ns_NiString_Replace

// @f4 0x142973170  gamebryo/corelibs/nimain/NiString.cpp:1018
namespace ns_NiString_Format {
void NiFree_NiMemoryDefines(void* p);
char* NiString_AllocateAndCopyHandle(char* handle);
struct NiString;
char* NiString_vformat(NiString* self, const char* fmt, char* args);

struct Header
{
    uint64_t capacity;              // 0x00
    long long refCount;    // 0x08
    uint64_t length;                // 0x10
};

inline void Dec(volatile long long* v) { _InterlockedDecrement64(v); }
inline void Inc(volatile long long* v) { _InterlockedIncrement64(v); }

struct NiString
{
    char* data;

    void Format(const char* fmt, ...);
};

void NiString::Format(const char* pcFormatString, ...)
{
    char* old = data;
    if (old)
        Inc(&((Header*)(old - 0x18))->refCount);
    char* current = data;
    data = NiString_AllocateAndCopyHandle(current);
    if (current)
    {
        Header* header = (Header*)(current - 0x18);
        Dec(&header->refCount);
        if (header->refCount == 0)
            NiFree_NiMemoryDefines(header);
    }
    va_list argList;
    va_start(argList, pcFormatString);
    data = NiString_vformat(this, pcFormatString, argList);
    va_end(argList);
    if (old)
    {
        Header* header = (Header*)(old - 0x18);
        Dec(&header->refCount);
        if (header->refCount == 0)
            NiFree_NiMemoryDefines(header);
    }
}
}   // namespace ns_NiString_Format

// @f4 0x142973200  gamebryo/corelibs/nimain/NiString.cpp:564
namespace ns_NiString_ToUpper {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const;

    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x142973200
void NiString::ToUpper()
{
    if (m_kHandle == 0)
        return;
    CopyOnWrite();
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        char c = m_kHandle[ui];
        if (c >= 'a' && c <= 'z')
            m_kHandle[ui] = c - 'a' + 'A';
    }
}
}   // namespace ns_NiString_ToUpper

// @f4 0x142973290  gamebryo/corelibs/nimain/NiString.cpp:579
namespace ns_NiString_ToLower {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const;

    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x142973290
void NiString::ToLower()
{
    if (m_kHandle == 0)
        return;
    CopyOnWrite();
    for (unsigned int ui = 0; ui < Length(); ui++)
    {
        char c = m_kHandle[ui];
        if (c >= 'A' && c <= 'Z')
            m_kHandle[ui] = c - 'A' + 'a';
    }
}
}   // namespace ns_NiString_ToLower

// @f4 0x142973320  gamebryo/corelibs/nimain/NiString.cpp:594
namespace ns_NiString_Reverse {
// src: PC_PDB_2019 0x141b3d920
void NiFree(void* mem);

class NiString
{
public:
    // src: reasoned name
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    // src: PC_PDB_2019 0x142972530
    unsigned int Length() const
    {
        return (unsigned int)GetLength(m_kHandle);
    }

    void Reverse();

protected:
    // src: reasoned name
    static StringHeader* GetHeader(char* handle)
    {
        return (StringHeader*)(handle - sizeof(StringHeader));
    }

    // src: reasoned name
    static size_t GetLength(char* handle)
    {
        if (handle == 0)
            return 0;
        else
            return GetHeader(handle)->m_cchStringLength;
    }

    // src: PC_PDB_2019 0x142975070
    static char* AllocateAndCopyHandle(char* handle);

    // src: reasoned name
    static void Deallocate(char* handle)
    {
        if (handle)
            NiFree(GetHeader(handle));
    }

    // src: reasoned name
    static void DecRefCount(char* handle)
    {
        if (handle == 0)
            return;
        StringHeader* header = GetHeader(handle);
        _InterlockedDecrement64((long long*)&header->m_RefCount);
        if (header->m_RefCount == 0)
            Deallocate(handle);
    }

    // src: PC_PDB_2019 0x142975470
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetHeader(m_kHandle)->m_RefCount > 1) || bForceCopy)
        {
            char* oldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(oldHandle);
            DecRefCount(oldHandle);
        }
    }

    // src: reasoned name
    char* m_kHandle;
};

// src: PC_PDB_2019 0x142973320
void NiString::Reverse()
{
    if (m_kHandle == 0 || Length() < 2)
        return;

    CopyOnWrite();

    unsigned int uiEnd = Length() - 1;
    for (unsigned int uiBegin = 0; uiBegin < uiEnd; uiBegin++, uiEnd--)
    {
        char c = m_kHandle[uiBegin];
        m_kHandle[uiBegin] = m_kHandle[uiEnd];
        m_kHandle[uiEnd] = c;
    }
}
}   // namespace ns_NiString_Reverse

// @f4 0x1429733d0  gamebryo/corelibs/nimain/NiString.cpp:612
namespace ns_NiString_TrimLeft {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    void TrimLeft(char c);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::TrimLeft: removes every leading c.
// src: PC_PDB_2019 0x1429733d0
void NiString::TrimLeft(char c)
{
    if (c == '\0' || m_kHandle == 0)
        return;

    CopyOnWrite();

    unsigned int uiTrimCount = 0;
    bool bContinue = true;
    for (unsigned int ui = 0; ui < Length() && bContinue; ui++)
    {
        if (m_kHandle[ui] == c)
            uiTrimCount++;
        else
            bContinue = false;
    }

    if (uiTrimCount > 0)
    {
        memmove(m_kHandle, m_kHandle + uiTrimCount, Length() - uiTrimCount + 1);
        CalcLength();
    }
}
}   // namespace ns_NiString_TrimLeft

// @f4 0x1429734d0  gamebryo/corelibs/nimain/NiString.cpp:638
namespace ns_NiString_TrimRight {
void NiFree(void* memory);

class NiString {
public:
    struct StringHeader {
        uint64_t unk00;
        int64_t refCount;
        uint64_t length;
    };

    __forceinline static StringHeader* Header(char* handle) {
        return reinterpret_cast<StringHeader*>(handle) - 1;
    }
    __forceinline static size_t GetLength(char* handle) {
        size_t length = 0;
        if (handle) {
            length = Header(handle)->length;
        }
        return length;
    }
    __forceinline uint32_t Length() const {
        return static_cast<uint32_t>(GetLength(handle));
    }
    __forceinline static void DecRefCount(char* handle) {
        if (handle) {
            StringHeader* header = Header(handle);
            _InterlockedDecrement64(&header->refCount);
            if (header->refCount == 0) {
                NiFree(header);
            }
        }
    }
    __forceinline void CopyOnWrite(bool force = false) {
        if ((handle && static_cast<uint64_t>(Header(handle)->refCount) > 1) || force) {
            char* old = handle;
            handle = NiString_AllocateAndCopyHandle(handle);
            DecRefCount(old);
        }
    }
    __forceinline void CalcLength() {
        if (handle) {
            Header(handle)->length = strlen(handle);
        }
    }

    static char* NiString_AllocateAndCopyHandle(char* handle);
    void TrimRight(char c);

    char* handle;
};

// Removes trailing c characters.
void NiString::TrimRight(char c) {
    if (c == 0) {
        return;
    }
    if (!handle) {
        return;
    }
    CopyOnWrite();
    uint32_t count = 0;
    bool keepGoing = true;
    for (int32_t i = Length() - 1; i >= 0 && keepGoing; --i) {
        if (handle[i] == c) {
            ++count;
        } else {
            keepGoing = false;
        }
    }
    if (count > 0) {
        *(handle + Length() - count) = 0;
        CalcLength();
    }
}
}   // namespace ns_NiString_TrimRight

// @f4 0x1429735b0  gamebryo/corelibs/nimain/NiString.cpp:664
namespace ns_NiString_Concatenate {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    void Concatenate(const char* pcString);

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static char* AllocateAndCopyHandle(StringHandle kHandle);
    size_t GetRefCount() const { if (m_kHandle == 0) return 0; return GetHeader(m_kHandle)->m_RefCount; }
    bool Resize(unsigned int uiDelta);
    void CopyOnWrite(bool bForceCopy = false)
    {
        if (GetRefCount() > 1 || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kOldHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Concatenate: appends pcString, also when pcString points into this string's own buffer.
// src: PC_PDB_2019 0x1429735b0
void NiString::Concatenate(const char* pcStr)
{
    if (pcStr == 0)
        return;

    unsigned int uiLength = (unsigned int)strlen(pcStr);
    if (uiLength > 0)
    {
        StringHandle kHandle = m_kHandle;
        bool bHandleHeld = false;
        if (pcStr == m_kHandle)
        {
            IncRefCount(kHandle);
            if (!Resize(uiLength))
                CopyOnWrite(true);
            bHandleHeld = true;
        }
        else
        {
            if (!Resize(uiLength))
                CopyOnWrite();
        }

        strcpy_s(m_kHandle + Length(), uiLength + 1, pcStr);
        CalcLength();

        if (bHandleHeld)
            DecRefCount(kHandle);
    }
}
}   // namespace ns_NiString_Concatenate

// @f4 0x142973700  gamebryo/corelibs/nimain/NiString.cpp:715
namespace ns_NiString_Concatenate_2 {
void NiFree(void* pvMem) throw();

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x142973700
void NiString::Concatenate(char ch)
{
    if (!Resize(1))
        CopyOnWrite();
    size_t stLength = Length();
    m_kHandle[stLength] = ch;
    m_kHandle[stLength + 1] = 0;
    CalcLength();
}
}   // namespace ns_NiString_Concatenate_2

// @f4 0x1429737b0  gamebryo/corelibs/nimain/NiString.cpp:740
namespace ns_NiString_ToBool {
extern "C" {
extern const char str_true[];
extern const char str_false[];
}

struct NiString {
    const char* m_kHandle;
    bool ToBool(bool& b) const;
};

// Parses a boolean value from the string after skipping leading whitespace.
// src: PC_PDB_2019 0x1429737b0
bool NiString::ToBool(bool& b) const {
    size_t len = 0;
    if (m_kHandle) {
        len = *reinterpret_cast<const size_t*>(m_kHandle - 8);
    }
    bool ws = true;
    uint32_t i = 0;
    if (static_cast<uint32_t>(len) != 0) {
        const char* p = m_kHandle;
        do {
            if (!ws) break;
            char c = *p;
            if (c != '\t' && c != ' ') ws = false;
            ++i;
            ++p;
        } while (i < static_cast<uint32_t>(len));
    }
    const char* s = m_kHandle + i - 1;
    if (strlen(s) < 4) return false;
    if (_strnicmp(s, str_true, 4) == 0) {
        b = true;
        return true;
    }
    if (_strnicmp(s, str_false, 4) == 0) {
        b = false;
        return true;
    }
    return false;
}
}   // namespace ns_NiString_ToBool

// @f4 0x142973910  gamebryo/corelibs/nimain/NiString.cpp:783
namespace ns_NiString_ToInt {
class NiString {
public:
    char* handle;

    unsigned int FindOneOf(const char* characters, unsigned int start = 0) const
    {
        if (!characters || !*characters || !handle)
            return static_cast<unsigned int>(-1);
        const char* found = strpbrk(handle + start, characters);
        if (found) {
            int offset = static_cast<int>(found - handle);
            if (offset >= 0)
                return offset;
        }
        return static_cast<unsigned int>(-1);
    }

    bool ToInt(int& value);
};

// src: PC_PDB_2019 0x142973910
bool NiString::ToInt(int& i)
{
    if (!handle)
        return false;
    i = atoi(handle);
    if (i == 0 && FindOneOf("-0") == static_cast<unsigned int>(-1))
        return false;
    return true;
}
}   // namespace ns_NiString_ToInt

// @f4 0x142974410  gamebryo/corelibs/nimain/NiString.cpp:958
namespace ns_NiString_FromBool {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

char* NiString_Allocate(uint64_t size);

struct BoolString
{
    BoolString* NiString_FromBool(bool value);

    char* data;
};

BoolString* BoolString::NiString_FromBool(bool b)
{
    if (b)
    {
        char* p = NiString_Allocate(4);
        if (p)
        {
            memcpy_s(p, 5, "TRUE", 5);
            *(uint64_t*)(p - 8) = 4;
        }
        data = p;
        if (p)
            *(uint64_t*)(p - 8) = strlen(p);
        return this;
    }
    char* p = NiString_Allocate(5);
    if (p)
    {
        memcpy_s(p, 6, "FALSE", 6);
        *(uint64_t*)(p - 8) = 5;
    }
    data = p;
    if (p)
        *(uint64_t*)(p - 8) = strlen(p);
    return this;
}
}   // namespace ns_NiString_FromBool

// @f4 0x1429744f0  gamebryo/corelibs/nimain/NiString.cpp:967
namespace ns_NiString_FromFloat {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class NiString
{
public:
    static NiString FromFloat(float f);
    NiString(const char* pcString);
    void Replace(const char* pcOld, const char* pcNew);

protected:
    static char* Allocate(size_t stLen);

public:
    char* m_kHandle;
};

NiString::NiString(const char* pcString)
{
    size_t len = strlen(pcString);
    char* handle = Allocate(len);
    if (handle)
    {
        memcpy_s(handle, len + 1, pcString, len + 1);
        ((size_t*)handle)[-1] = len;
    }
    m_kHandle = handle;
    if (m_kHandle)
        ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
}

// src: PC_PDB_2019 0x1429744f0
NiString NiString::FromFloat(float f)
{
    char acString[50];
    FormatTextBuffer(acString, 50, "%f", (double)f);
    NiString kString(acString);
    kString.Replace(",", ".");
    return kString;
}
}   // namespace ns_NiString_FromFloat

// @f4 0x142974670  gamebryo/corelibs/nimain/NiString.cpp:985
namespace ns_NiString_FromPoint3 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
char* NiString_Allocate(size_t length);

// The characters of a counted string are preceded by this header.
struct CountedStringHeader {
    size_t length;
};

struct CountedString {
    CountedString(const char* source) : text(Copy(source))
    {
        if (text) {
            Header(text)->length = Length(text);
        }
    }

    static CountedStringHeader* Header(char* characters) { return reinterpret_cast<CountedStringHeader*>(characters) - 1; }

    static size_t Length(const char* characters) { return strlen(characters); }

    static char* Copy(const char* source)
    {
        size_t length = Length(source);
        char* copy = NiString_Allocate(length);
        if (copy) {
            memcpy_s(copy, length + 1, source, length + 1);
            Header(copy)->length = length;
        }
        return copy;
    }

    char* text;
};

// Formats the vector as text and returns it as a counted string.
CountedString NiString_FromPoint3(const NiPoint3& kPt)
{
    char acString[0x80];
    FormatTextBuffer(acString, 0x80, "(%f, %f, %f)", kPt.x, kPt.y, kPt.z);
    return CountedString(acString);
}
}   // namespace ns_NiString_FromPoint3

// @f4 0x142974740  gamebryo/corelibs/nimain/NiString.cpp:994
namespace ns_NiString_FromRGB {
// NiString_FromRGB: makes a text string of a colour, "#RGB(r, g, b)" with the three channels printed by
// FormatTextBuffer (bound by name in the symbol map) into a 128-byte buffer. The string keeps its length in a header
// just before its characters: the buffer is copied into a block of the text's length (NiString_Allocate) whose header
// gets the length, and the string's constructor then counts the length again. The string and the colour are private
// stand-ins in own words, structured after the Gamebryo 2.6 SDK's string class.

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

struct RGBColor
{
    float r;
    float g;
    float b;
};

char* NiString_Allocate(size_t length);   // a string block for the given length

class NiColor
{
public:
    // The header before the characters.
    struct Header
    {
        size_t length;
    };

    NiColor(const char* text)
    {
        handle = MakeHandle(text);
        UpdateLength();
    }

    static Header* GetHeader(char* characters) { return reinterpret_cast<Header*>(characters) - 1; }
    Header* GetHeader() const { return GetHeader(handle); }

    // A new block holding a copy of the text, its length in the header.
    static char* MakeHandle(const char* text)
    {
        size_t length = strlen(text);
        char* characters = NiString_Allocate(length);
        if (characters)
        {
            memcpy_s(characters, length + 1, text, length + 1);
            GetHeader(characters)->length = length;
        }
        return characters;
    }

    void UpdateLength()
    {
        if (handle)
            GetHeader()->length = strlen(handle);
    }

    static NiColor NiString_FromRGB(RGBColor& color);

    char* handle;
};

NiColor NiColor::NiString_FromRGB(RGBColor& kColor)
{
    char acString[128];
    FormatTextBuffer(acString, 128, "#RGB(%f, %f, %f)", kColor.r, kColor.g, kColor.b);
    NiColor result(acString);
    return result;
}
}   // namespace ns_NiString_FromRGB

// @f4 0x142974810  gamebryo/corelibs/nimain/NiString.cpp:1004
namespace ns_NiString_FromRGBA {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class NiString
{
public:
    static NiString FromRGBA(NiColorA& kColor);
    NiString(const char* pcString);

protected:
    static char* Allocate(size_t stLen);

public:
    char* m_kHandle;
};

NiString::NiString(const char* pcString)
{
    size_t len = strlen(pcString);
    char* handle = Allocate(len);
    if (handle)
    {
        memcpy_s(handle, len + 1, pcString, len + 1);
        ((size_t*)handle)[-1] = len;
    }
    m_kHandle = handle;
    if (m_kHandle)
        ((size_t*)m_kHandle)[-1] = strlen(m_kHandle);
}

// src: PC_PDB_2019 0x142974810
NiString NiString::FromRGBA(NiColorA& kColor)
{
    char acString[160];
    FormatTextBuffer(acString, 160, "#RGBA(%f, %f, %f, %f)", (double)kColor.r, (double)kColor.g, (double)kColor.b, (double)kColor.a);
    return NiString(acString);
}
}   // namespace ns_NiString_FromRGBA

// @f4 0x142974900  gamebryo/corelibs/nimain/NiString.cpp:1085
namespace ns_NiString_operator_assign {
struct NiString {
    void* m_kHandle;
};
void NiString_SetBuffer(NiString* holder, NiString* other);

// Assigns from the other holder unless both already hold the same value.
NiString* NiString_operator_assign(NiString* holder, NiString* stringSrc)
{
    if (stringSrc->m_kHandle != holder->m_kHandle) {
        NiString_SetBuffer(holder, stringSrc);
    }
    return holder;
}
}   // namespace ns_NiString_operator_assign

// @f4 0x142974930  gamebryo/corelibs/nimain/NiString.cpp:1115
namespace ns_NiString_operator_assign_char {
// src: PC_PDB_2019 0x142974930
// NiString::operator=(char*) (Gamebryo/CoreLibs/NiMain/NiString.cpp): releases the current string body and replaces it
// with a fresh reference-counted copy of the given C string.

void NiFree(void* pvMem);

// src: PC_PDB_2019 (NiString: a handle to a reference-counted body; the header in front of the characters holds the
// buffer size, the reference count and the length)
class NiString
{
public:
    typedef char* StringHandle;

    NiString& operator=(char* lpsz);

protected:
    static StringHandle Allocate(size_t stStrLength);

    static void* GetRealBufferStart(const StringHandle& kHandle) { return (size_t*)kHandle - 3; }
    static void IncRefCount(StringHandle& kHandle);
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        size_t* pkMem = (size_t*)GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pkMem[1]);
        if (pkMem[1] == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void SetLength(StringHandle& kHandle, size_t stLength) { ((size_t*)kHandle)[-1] = stLength; }

    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }

    static __forceinline StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLen = strlen(pcStr);
        StringHandle kHandle = Allocate(stLen);
        if (kHandle == 0)
            return 0;
        memcpy_s(kHandle, stLen + 1, pcStr, stLen + 1);
        SetLength(kHandle, stLen);
        return kHandle;
    }

    void CalcLength()
    {
        if (m_kHandle)
            SetLength(m_kHandle, strlen(m_kHandle));
    }

    StringHandle m_kHandle;   // 00
};

NiString& NiString::operator=(char* lpsz)
{
    if (lpsz == m_kHandle)
        return *this;

    DecRefCount(m_kHandle);
    m_kHandle = AllocateAndCopy(lpsz);
    CalcLength();
    return *this;
}
}   // namespace ns_NiString_operator_assign_char

// @f4 0x142974a10  gamebryo/corelibs/nimain/NiString.cpp:1094
namespace ns_NiString_operator_assign_char_2 {
// src: PC_PDB_2019 0x142974a10
// NiString::operator=(char*) (Gamebryo/CoreLibs/NiMain/NiString.cpp): releases the current string body and replaces it
// with a fresh reference-counted copy of the given C string.

void NiFree(void* pvMem);

// src: PC_PDB_2019 (NiString: a handle to a reference-counted body; the header in front of the characters holds the
// buffer size, the reference count and the length)
class NiString
{
public:
    typedef char* StringHandle;

    NiString& NiString_operator_assign_char(char* lpsz);

protected:
    static StringHandle Allocate(size_t stStrLength);

    static void* GetRealBufferStart(const StringHandle& kHandle) { return (size_t*)kHandle - 3; }
    static void IncRefCount(StringHandle& kHandle);
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        size_t* pkMem = (size_t*)GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pkMem[1]);
        if (pkMem[1] == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void SetLength(StringHandle& kHandle, size_t stLength) { ((size_t*)kHandle)[-1] = stLength; }

    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }

    static __forceinline StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLen = strlen(pcStr);
        StringHandle kHandle = Allocate(stLen);
        if (kHandle == 0)
            return 0;
        memcpy_s(kHandle, stLen + 1, pcStr, stLen + 1);
        SetLength(kHandle, stLen);
        return kHandle;
    }

    void CalcLength()
    {
        if (m_kHandle)
            SetLength(m_kHandle, strlen(m_kHandle));
    }

    StringHandle m_kHandle;   // 00
};

NiString& NiString::NiString_operator_assign_char(char* lpsz)
{
    if (lpsz == m_kHandle)
        return *this;

    DecRefCount(m_kHandle);
    m_kHandle = AllocateAndCopy(lpsz);
    CalcLength();
    return *this;
}
}   // namespace ns_NiString_operator_assign_char_2

// @f4 0x142974b80  gamebryo/corelibs/nimain/NiString.cpp:1105
namespace ns_NiString_operator_assign_char_3 {
// src: PC_PDB_2019 0x142974b80

void* NiMalloc(size_t stSize);
void NiFree(void* pvMem);

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        __int64 m_RefCount;
        size_t m_cchStringLength;
    };

    NiString& operator=(char ch);
    void Concatenate(char ch);

protected:
    bool Resize(unsigned int uiDelta);
    static char* AllocateAndCopyHandle(char* kHandle);

    static StringHeader* GetRealBufferStart(StringHandle kHandle) { return ((StringHeader*)kHandle) - 1; }
    static size_t GetRefCount(StringHandle kHandle) { return GetRealBufferStart(kHandle)->m_RefCount; }
    static size_t GetLength(StringHandle kHandle) { return kHandle ? GetRealBufferStart(kHandle)->m_cchStringLength : 0; }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle == 0)
            return;
        StringHeader* pString = GetRealBufferStart(kHandle);
        _InterlockedDecrement64(&pString->m_RefCount);
        if (pString->m_RefCount == 0)
            Deallocate(kHandle);
    }
    static StringHandle Allocate(size_t stStrLength)
    {
        size_t stBufferSize = 0x20;
        StringHeader* pString = (StringHeader*)NiMalloc(stBufferSize);
        StringHandle kHandle = (StringHandle)(pString + 1);
        pString->m_cbBufferSize = stBufferSize;
        pString->m_RefCount = 1;
        pString->m_cchStringLength = 0;
        return kHandle;
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }
    void CopyOnWrite()
    {
        if (m_kHandle && GetRefCount(m_kHandle) > 1)
        {
            StringHandle kHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(kHandle);
            DecRefCount(kHandle);
        }
    }

    StringHandle m_kHandle;
};

NiString& NiString::operator=(char ch)
{
    if (m_kHandle)
    {
        DecRefCount(m_kHandle);
        m_kHandle = 0;
    }
    m_kHandle = Allocate(1);
    m_kHandle[0] = ch;
    m_kHandle[1] = '\0';
    CalcLength();
    return *this;
}
}   // namespace ns_NiString_operator_assign_char_3

// @f4 0x142974c30  gamebryo/corelibs/nimain/NiString.cpp:1140
namespace ns_NiString_operator_add_assign {
void NiString_Concatenate(void* result, void* value);

// Builds the result from the value the second argument points to.
void* NiString_operator_add_assign(void* result, void** stringSrc)
{
    NiString_Concatenate(result, *stringSrc);
    return result;
}
}   // namespace ns_NiString_operator_add_assign

// @f4 0x142974c50  gamebryo/corelibs/nimain/NiString.cpp:1134
void NiString_Concatenate_2(void* apThis);

void* NiString_operator_add_assign_char(void* apThis)
{
	NiString_Concatenate_2(apThis);
	return apThis;
}

// @f4 0x142974c70  gamebryo/corelibs/nimain/NiString.cpp:1146
namespace ns_NiString_operator_add_assign_char_2 {
void NiString_Concatenate(void* apThis);

void* NiString_operator_add_assign_char_2(void* apThis)
{
	NiString_Concatenate(apThis);
	return apThis;
}
}   // namespace ns_NiString_operator_add_assign_char_2

// @f4 0x142974c90  gamebryo/corelibs/nimain/NiString.cpp:1152
namespace ns_NiString_operator_add_assign_char_3 {
void NiString_Concatenate(void* apThis);

void* NiString_operator_add_assign_char_3(void* apThis)
{
	NiString_Concatenate(apThis);
	return apThis;
}
}   // namespace ns_NiString_operator_add_assign_char_3

// @f4 0x142974cb0  gamebryo/corelibs/nimain/NiString.cpp:1158
namespace ns_NiString_operator_add_assign_BSFixedString {
void* BSFixedString_QString(void*);
void NiString_Concatenate(void*, void*);

void* NiString_operator_add_assign_BSFixedString(void* object, void* kString)
{
    NiString_Concatenate(object, BSFixedString_QString(kString));
    return object;
}
}   // namespace ns_NiString_operator_add_assign_BSFixedString

// @f4 0x142974ce0  gamebryo/corelibs/nimain/NiString.cpp:1328
namespace ns_operator_add_NiString {
// Assigns a C string to a fixed string, taking a reference on its block.
// src: reasoned name (0x1429735b0, BSFixedString::Assign)
extern "C" void NiString_Concatenate(void* self, const char* text);

// The header a string block keeps in front of its characters: the reference
// count and the cached length.  src: Fallout 3 / New Vegas twin
struct StringBlock
{
    volatile __int64 refCount;   // 0x00
    __int64 length;              // 0x08
};

// A reference-counted, copy-on-write string.  src: Fallout 3 / New Vegas twin
// (BSFixedString: the characters sit just past a StringBlock header)
struct BSFixedString
{
    const char* data;   // 0x00

    BSFixedString(const BSFixedString& other) : data(other.data)
    {
        if (this->data != NULL) {
            StringBlock* block = reinterpret_cast<StringBlock*>(
                const_cast<char*>(this->data)) - 1;
            _InterlockedIncrement64(&block->refCount);
        }
    }
};

// The source of a line's lookup name.  src: reasoned name
struct NameSource
{
    const char* text;   // 0x00
};

// A chat line: its text and the string table it belongs to.
// src: reasoned name
struct ChatLine
{
    BSFixedString text;   // 0x00

    ChatLine(const BSFixedString& text, const NameSource* source);
};

// src: reasoned name
ChatLine::ChatLine(const BSFixedString& text, const NameSource* source)
    : text(text)
{
    NiString_Concatenate(&this->text, source->text);
}
}   // namespace ns_operator_add_NiString

// @f4 0x142974d10  gamebryo/corelibs/nimain/NiString.cpp:1164
namespace ns_operator_add_char_NiString {
struct SharedName;
void NiString_Concatenate_2(SharedName* name, bool flag);

// A pointer to a shared string whose 64-bit count sits 0x10 bytes before the text.
struct SharedName {
    SharedName(const SharedName& other, bool flag);

    char* text;
};

SharedName::SharedName(const SharedName& string, bool ch) : text(string.text) {
    if (text) {
        _InterlockedIncrement64(reinterpret_cast<__int64*>(text - 0x10));
    }
    NiString_Concatenate_2(this, ch);
}
}   // namespace ns_operator_add_char_NiString

// @f4 0x142974d50  gamebryo/corelibs/nimain/NiString.cpp:1171
namespace ns_operator_add_char_NiString_2 {
struct StringBufferHeader
{
    size_t allocationSize;
    size_t references;
    size_t length;
};

void* NiMalloc_uint64(size_t bytes);

struct SharedString
{
    char* characters;

    void UpdateLength()
    {
        char* text = characters;
        if (text)
        {
            const size_t length = strlen(text);
            (reinterpret_cast<StringBufferHeader*>(text) - 1)->length = length;
        }
    }

    SharedString* operator_add_char_NiString(char first, const SharedString& suffix);
};

void NiString_Concatenate(SharedString* destination, const char* suffix);

SharedString* SharedString::operator_add_char_NiString(char ch, const SharedString& string)
{
    const size_t initialAllocationSize = 32;
    StringBufferHeader* buffer = static_cast<StringBufferHeader*>(NiMalloc_uint64(initialAllocationSize));
    buffer->allocationSize = initialAllocationSize;
    buffer->references = 1;
    buffer->length = 0;
    char* text = reinterpret_cast<char*>(buffer + 1);
    characters = text;
    text[0] = ch;
    text[1] = '\0';
    UpdateLength();
    NiString_Concatenate(this, string.characters);
    return this;
}
}   // namespace ns_operator_add_char_NiString_2

// @f4 0x142974de0  gamebryo/corelibs/nimain/NiString.cpp:1335
void NiString_Concatenate(uint64_t, uint64_t);

int64_t * operator_add_char_NiString_2(int64_t *argument1,int64_t *argument2,uint64_t argument3)

{
  int64_t value1;

  value1 = *argument2;
  *argument1 = value1;
  if (value1 != 0) {
    _InterlockedIncrement64((__int64 *)(value1 + -0x10));
  }
  NiString_Concatenate((uint64_t)(argument1),(uint64_t)(argument3));
  return argument1;
}

// @f4 0x142974e10  gamebryo/corelibs/nimain/NiString.cpp:1342
namespace ns_operator_add_BSFixedString_NiString {
struct Holder {
    char* data;
};
const char* BSFixedString_QString(void* name);
void NiString_Concatenate(void* result, void* value);

// Shares the other's buffer (reference count 16 bytes before it), then runs NiString_Concatenate with the name's text.
Holder* operator_add_BSFixedString_NiString(Holder* holder, const Holder* string1, void* kStr)
{
    char* data = string1->data;
    holder->data = data;
    if (data) {
        _InterlockedIncrement64(reinterpret_cast<long long*>(data - 0x10));
    }
    NiString_Concatenate(holder, const_cast<char*>(BSFixedString_QString(kStr)));
    return holder;
}
}   // namespace ns_operator_add_BSFixedString_NiString

// @f4 0x142974ea0  gamebryo/corelibs/nimain/NiString.cpp:1356
namespace ns_operator_add_BSFixedString_NiString_2 {
extern uint64_t BSFixedString_QString(uint64_t);
extern void NiString_Concatenate(uint64_t, uint64_t);
extern uint64_t NiString_AllocateAndCopy(uint64_t);

int64_t * operator_add_BSFixedString_NiString_2(int64_t *argument1,uint64_t kStr,uint64_t *string1)
{
  uint64_t string;
  int64_t allocateAndCopy;
  int64_t value3;

  string = BSFixedString_QString(kStr);
  allocateAndCopy = NiString_AllocateAndCopy(string);
  *argument1 = allocateAndCopy;
  if (allocateAndCopy != 0) {
    value3 = strlen((char *)allocateAndCopy);
    *(int64_t *)(allocateAndCopy + -8) = value3;
  }
  NiString_Concatenate((uint64_t)argument1, *string1);
  return argument1;
}
}   // namespace ns_operator_add_BSFixedString_NiString_2

// @f4 0x142974f00  gamebryo/corelibs/nimain/NiString.cpp:1363
namespace ns_NiString_MakeExternalCopy {
extern "C" void* NiMalloc_uint64(size_t);
class NiString
{
public:
    char* MakeExternalCopy();
private:
    char* m_kHandle;
};
// src: PC_PDB_2019 0x142974f00
char* NiString::MakeExternalCopy()
{
    char* handle = m_kHandle;
    size_t length = handle == 0 ? 0 : *(size_t*)(handle - 8);
    unsigned int size = (unsigned int)length + 1;
    char* copy = (char*)NiMalloc_uint64(size);
    char** slot = &m_kHandle;
    strcpy_s(copy, size, *slot);
    return copy;
}
}   // namespace ns_NiString_MakeExternalCopy

// @f4 0x142974f60  gamebryo/corelibs/nimain/NiString.cpp:27
namespace ns_NiString_Allocate {
// src: RTTI / symbols in the executable
extern "C" void* NiMalloc_uint64(size_t bytes);

char* NiString_Allocate(uint64_t stStrLength)
{
    uint64_t one = 1;
    uint64_t len = stStrLength;
    if (len == 0)
        len = one;
    uint64_t total = (uint32_t)(len + 0x19);
    uint64_t cap;
    if (total < 0x20)
        cap = 0x20;
    else if (total < 0x40)
        cap = 0x40;
    else if (total < 0x80)
        cap = 0x80;
    else if (total < 0xff)
        cap = 0xff;
    else if (total < 0x200)
        cap = 0x200;
    else if (total < 0x400)
        cap = 0x400;
    else
        cap = total + 1;
    char* p = (char*)NiMalloc_uint64(cap);
    *(uint64_t*)p = cap;
    *(uint64_t*)(p + 8) = one;
    *(uint64_t*)(p + 0x10) = 0;
    return p + 0x18;
}
}   // namespace ns_NiString_Allocate

// @f4 0x142974ff0  gamebryo/corelibs/nimain/NiString.cpp:44
namespace ns_NiString_AllocateAndCopy {
void* NiString_Allocate(size_t size);

void* NiString_AllocateAndCopy(const char* pcString)
{
    if (pcString == 0)
        return 0;

    size_t len = strlen(pcString);

    char* buffer = (char*)NiString_Allocate(len);
    if (buffer == 0)
        return 0;

    memcpy_s(buffer, len + 1, pcString, len + 1);
    *(size_t*)(buffer - 8) = len;
    return buffer;
}
}   // namespace ns_NiString_AllocateAndCopy

// @f4 0x142975070  gamebryo/corelibs/nimain/NiString.cpp:62
uint64_t NiMalloc_uint64(uint64_t);

uint64_t NiString_AllocateAndCopyHandle(uint64_t kHandle)
{
    if (!(kHandle != 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(kHandle - 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kHandle - 0x8);
    const uint64_t callResult1 = NiMalloc_uint64(value1);
    *reinterpret_cast<uint64_t*>(callResult1) = value1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value2;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(callResult1 + 0x18), static_cast<size_t>(value2 + 0x1), reinterpret_cast<const void*>(kHandle), static_cast<size_t>(value2 + 0x1)));
    return callResult1 + 0x18;
}

// @f4 0x1429750e0  gamebryo/corelibs/nimain/NiString.cpp:80
namespace ns_NiString_Deallocate {
struct Holder {
    char* data;
};
void NiFree_NiMemoryDefines(void* block);

// Frees the held block (it starts 0x18 bytes before the data), if any, and clears the holder.
void NiString_Deallocate(Holder* kHandle)
{
    if (kHandle->data) {
        NiFree_NiMemoryDefines(kHandle->data - 0x18);
        kHandle->data = 0;
    }
}
}   // namespace ns_NiString_Deallocate

// @f4 0x142975130  gamebryo/corelibs/nimain/NiString.cpp:110
namespace ns_NiString_DecRefCount {
struct Holder {
    char* text;
};
void NiFree_NiMemoryDefines(void* block);

// Releases the shared text (reference count 16 bytes before it), freeing its block (24 bytes before) on the last one.
void NiString_DecRefCount(Holder* kHandle)
{
    char* text = kHandle->text;
    if (text) {
        _InterlockedDecrement64(reinterpret_cast<long long*>(text - 0x10));
        if (*reinterpret_cast<long long*>(text - 0x10) == 0) {
            if (kHandle->text) {
                NiFree_NiMemoryDefines(kHandle->text - 0x18);
                kHandle->text = 0;
            }
        }
        kHandle->text = 0;
    }
}
}   // namespace ns_NiString_DecRefCount

// @f4 0x1429752d0  gamebryo/corelibs/nimain/NiString.cpp:693
namespace ns_NiString_Resize {
void NiFree(void* apMem);

class NiString
{
protected:
    static char* Allocate(size_t auiStrLength);

    static size_t GetRealBufferSize(char* apHandle)
    {
        if (apHandle == 0)
            return 0;
        return *reinterpret_cast<size_t*>(apHandle - 0x18) - 0x18;
    }

    static size_t GetLength(const char* apHandle)
    {
        if (apHandle == 0)
            return 0;
        return *reinterpret_cast<const size_t*>(apHandle - 8);
    }

    static __int64* GetRefCountPtr(char* apHandle)
    {
        return reinterpret_cast<__int64*>(apHandle - 0x10);
    }

    void Deallocate(char*& arpHandle)
    {
        if (arpHandle)
        {
            NiFree(arpHandle - 0x18);
            arpHandle = 0;
        }
    }

    void DecRefCount(char*& arpHandle)
    {
        if (arpHandle)
        {
            __int64* pRefCount = GetRefCountPtr(arpHandle);
            _InterlockedDecrement64(pRefCount);
            if (*pRefCount == 0)
            {
                Deallocate(arpHandle);
            }
            arpHandle = 0;
        }
    }

    void CalcLength()
    {
        if (m_kHandle)
        {
            *reinterpret_cast<size_t*>(m_kHandle - 8) = strlen(m_kHandle);
        }
    }

    bool Resize(unsigned int uiDelta);

private:
    char* m_kHandle;
};

// src: PC_PDB_2019 0x1429752d0
bool NiString::Resize(unsigned int uiDelta)
{
    size_t stNewSize = static_cast<unsigned int>(GetLength(m_kHandle)) + uiDelta;
    if (stNewSize + 1 > GetRealBufferSize(m_kHandle))
    {
        char* pcNewHandle = Allocate(stNewSize);
        unsigned int uiCopyLen = static_cast<unsigned int>(GetLength(m_kHandle));
        memcpy_s(pcNewHandle, stNewSize, m_kHandle, static_cast<unsigned int>(GetLength(m_kHandle)));
        pcNewHandle[uiCopyLen] = '\0';
        DecRefCount(m_kHandle);
        m_kHandle = pcNewHandle;
        CalcLength();
        return true;
    }
    return false;
}
}   // namespace ns_NiString_Resize

// @f4 0x1429753d0  gamebryo/corelibs/nimain/NiString.cpp:265
namespace ns_NiString_SetBuffer {
// Frees an allocation through the engine allocator.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void NiFree_NiMemoryDefines(void* pBlock);

// The header in front of a reference-counted payload: the payload starts at
// +0x18 and the shared 64-bit count sits at +0x08.  src: reasoned name
struct RefCountHeader
{
    uint32_t m_uiPad00;              // +0x00
    uint32_t m_uiPad04;
    long long m_iRefCount;           // +0x08
    uint64_t m_uiPad10;              // +0x10
};

// Assigns one reference-counted pointer to another.  src: reasoned name
void NiString_SetBuffer(void** ppDst, void** kHandle)
{
    void* pOld = *ppDst;
    if (*kHandle == pOld)
        return;

    if (pOld != 0)
    {
        RefCountHeader* pOldHeader = (RefCountHeader*)((char*)pOld - 0x18);
        _InterlockedDecrement64(&pOldHeader->m_iRefCount);
        if (pOldHeader->m_iRefCount == 0)
        {
            if (*ppDst != 0)
            {
                NiFree_NiMemoryDefines((char*)*ppDst - 0x18);
                *ppDst = 0;
            }
        }
        *ppDst = 0;
    }

    if (*kHandle != 0)
    {
        RefCountHeader* pNewHeader = (RefCountHeader*)((char*)*kHandle - 0x18);
        _InterlockedIncrement64(&pNewHeader->m_iRefCount);
    }

    *ppDst = *kHandle;
}
}   // namespace ns_NiString_SetBuffer

// @f4 0x142975470  gamebryo/corelibs/nimain/NiString.cpp:275
namespace ns_NiString_CopyOnWrite {
void NiFree(void* p);

struct Header
{
    uint64_t capacity;              // 0x00
    unsigned long long refCount;    // 0x08
    uint64_t length;                // 0x10
};

class NiString
{
protected:
    void CopyOnWrite(bool bForceCopy);
    static char* AllocateAndCopyHandle(char* pcHandle);

public:
    char* m_kHandle;
};

// src: PC_PDB_2019 0x142975470
void NiString::CopyOnWrite(bool bForceCopy)
{
    char* old = m_kHandle;
    if ((old && ((Header*)(old - 0x18))->refCount > 1) || bForceCopy)
    {
        m_kHandle = AllocateAndCopyHandle(old);
        if (old)
        {
            Header* header = (Header*)(old - 0x18);
            _InterlockedDecrement64((long long*)&header->refCount);
            if (header->refCount == 0)
                NiFree(header);
        }
    }
}
}   // namespace ns_NiString_CopyOnWrite

// @f4 0x1429754d0  gamebryo/corelibs/nimain/NiString.cpp:285
namespace ns_NiString_CopyOnWriteAndResize {
// NiString::CopyOnWriteAndResize  // src: PDB 1.10.155

void NiFree(void* pvMemory);

struct NiStringHandle
{
    void* m_pvUnk00;
    uint64_t m_uiRefCount;
    uint64_t m_uiUnk10;
    char m_acString[1];
};

class NiString
{
public:
    void CopyOnWriteAndResize(unsigned int uiSize, bool bForceCopy);

protected:
    bool Resize(unsigned int uiSize);
    static char* AllocateAndCopyHandle(char* pcData);

    char* m_pcData;
};

void NiString::CopyOnWriteAndResize(unsigned int uiSizeDelta, bool bForceCopy)
{
    if (Resize(uiSizeDelta))
        return;

    char* pcOld = m_pcData;
    if ((pcOld && reinterpret_cast<NiStringHandle*>(pcOld - 0x18)->m_uiRefCount > 1) || bForceCopy)
    {
        m_pcData = AllocateAndCopyHandle(pcOld);
        if (pcOld)
        {
            NiStringHandle* pkOld = reinterpret_cast<NiStringHandle*>(pcOld - 0x18);
            _InterlockedDecrement64(reinterpret_cast<__int64*>(&pkOld->m_uiRefCount));
            if (pkOld->m_uiRefCount == 0)
                NiFree(pkOld);
        }
    }
}
}   // namespace ns_NiString_CopyOnWriteAndResize

// @f4 0x142975590  gamebryo/corelibs/nimain/NiString.cpp:1037
namespace ns_NiString_vformat {
// src: PC_PDB_2019 0x142975590
// NiString owns a handle to a buffer with a 24-byte header before the characters.
struct NiString
{
    char* m_kHandle;  // src: PDB 1.10.155

    char* vformat(const char* fmt, char* argPtr);  // src: PC_PDB_2019 0x142975590
};

extern "C" __declspec(dllimport) int _vsnprintf_s(char* buffer, size_t bufferSize, size_t count, const char* format, char* argPtr);
extern "C" void* NiMalloc_uint64(size_t size);
extern "C" void NiFree_NiMemoryDefines(void* ptr);

char* NiString::vformat(const char* fmt, char* argPtr)  // src: PC_PDB_2019 0x142975590
{
    char* handle = m_kHandle;
    size_t capacity;
    if (handle == nullptr)
        capacity = 0;
    else
        capacity = *(size_t*)(handle - 0x18) - 0x18;

    int written = -1;
    if (capacity != 0)
        _vsnprintf_s(handle, capacity, capacity - 1, fmt, argPtr);

    while (true)
    {
        if (written >= 0)
        {
            if (handle == nullptr)
                goto allocate;
            if ((unsigned int)written != capacity - 1)
                break;
        }
        if (handle != nullptr)
            NiFree_NiMemoryDefines(handle - 0x18);

    allocate:
        size_t doubled = capacity + capacity;
        if (doubled == 0)
            doubled = 1;
        size_t wanted = (unsigned int)(doubled + 25);
        size_t allocSize;
        if (wanted < 0x20)
            allocSize = 0x20;
        else if (wanted < 0x40)
            allocSize = 0x40;
        else if (wanted < 0x80)
            allocSize = 0x80;
        else if (wanted < 0xff)
            allocSize = 0xff;
        else if (wanted < 0x200)
            allocSize = 0x200;
        else if (wanted < 0x400)
            allocSize = 0x400;
        else
            allocSize = wanted + 1;

        void* memory = NiMalloc_uint64(allocSize);
        *(size_t*)memory = allocSize;
        handle = (char*)memory + 0x18;
        *(size_t*)((char*)memory + 8) = 1;
        *(size_t*)((char*)memory + 0x10) = 0;

        if (handle == nullptr)
            capacity = 0;
        else
            capacity = *(size_t*)(handle - 0x18) - 0x18;

        written = _vsnprintf_s(handle, capacity, capacity - 1, fmt, argPtr);
    }

    handle[written] = '\0';
    *(long long*)(handle - 8) = written;
    return handle;
}
}   // namespace ns_NiString_vformat

// @f4 0x1429757c0  gamebryo/corelibs/nimain/NiString.cpp:1188
namespace ns_operator_eq_NiString_BSFixedString {
struct LocalBSFixedString {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const LocalBSFixedString* s);

struct LocalNiString {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x1429757c0
bool CompareNiFixed(const LocalNiString& s1, const LocalBSFixedString& s2) {
    return s1.Compare(BSFixedString_QString(&s2)) == 0;
}
}   // namespace ns_operator_eq_NiString_BSFixedString

// @f4 0x142975970  gamebryo/corelibs/nimain/NiString.cpp:1213
namespace ns_operator_ne_NiString_BSFixedString {
struct LocalBSFixedString {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const LocalBSFixedString* s);

struct LocalNiString {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975970
bool CompareNiFixed(const LocalNiString& s1, const LocalBSFixedString& s2) {
    return s1.Compare(BSFixedString_QString(&s2)) != 0;
}
}   // namespace ns_operator_ne_NiString_BSFixedString

// @f4 0x142975a60  gamebryo/corelibs/nimain/NiString.cpp:1223
namespace ns_operator_ne_BSFixedString_NiString {
struct LocalBSFixedString {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const LocalBSFixedString* s);

struct LocalNiString {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975a60
bool CompareFixedNi(const LocalBSFixedString& s1, const LocalNiString& s2) {
    return s2.Compare(BSFixedString_QString(&s1)) != 0;
}
}   // namespace ns_operator_ne_BSFixedString_NiString

// @f4 0x142975bb0  gamebryo/corelibs/nimain/NiString.cpp:1238
namespace ns_operator_lt_NiString {
struct LocalBSFixedString {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const LocalBSFixedString* s);

struct LocalNiString {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975bb0
bool CompareNiFixed(const LocalNiString& s1, const LocalBSFixedString& s2) {
    return s1.Compare(BSFixedString_QString(&s2)) < 0;
}
}   // namespace ns_operator_lt_NiString

// @f4 0x142975ca0  gamebryo/corelibs/nimain/NiString.cpp:1248
namespace ns_operator_lt_NiString_2 {
struct LocalBSFixedString {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const LocalBSFixedString* s);

struct LocalNiString {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975ca0
bool CompareFixedNi(const LocalBSFixedString& s1, const LocalNiString& s2) {
    return s2.Compare(BSFixedString_QString(&s1)) > 0;
}
}   // namespace ns_operator_lt_NiString_2

// @f4 0x142975df0  gamebryo/corelibs/nimain/NiString.cpp:1263
namespace ns_operator_gt_NiString {
struct NiString { const char* m_pcString; };

bool operator_gt(const NiString& s1, const BSFixedString& s2)
{
    int r;
    const char* p2 = s2.QString();
    if (!p2)
    {
        const char* p1 = s1.m_pcString;
        r = p1 ? *p1 : 0;
    }
    else
    {
        const char* p1 = s1.m_pcString;
        if (!p1) r = -*p2;
        else r = strcmp(p1, p2);
    }
    return r > 0;
}
}   // namespace ns_operator_gt_NiString

// @f4 0x142975ee0  gamebryo/corelibs/nimain/NiString.cpp:1273
namespace ns_operator_gt_NiString_2 {
struct LocalBSFixedString {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const LocalBSFixedString* s);

struct LocalNiString {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142975ee0
bool CompareFixedNi(const LocalBSFixedString& s1, const LocalNiString& s2) {
    return s2.Compare(BSFixedString_QString(&s1)) < 0;
}
}   // namespace ns_operator_gt_NiString_2

// @f4 0x142976030  gamebryo/corelibs/nimain/NiString.cpp:1288
namespace ns_operator_le_NiString {
struct BSFixedString_142976030 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976030* s);

struct NiString_142976030 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976030
bool CompareNiFixed_142976030(const NiString_142976030& s1, const BSFixedString_142976030& s2) {
    return s1.Compare(BSFixedString_QString(&s2)) <= 0;
}
}   // namespace ns_operator_le_NiString

// @f4 0x142976120  gamebryo/corelibs/nimain/NiString.cpp:1298
namespace ns_operator_le_NiString_2 {
struct BSFixedString_142976120 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976120* s);

struct NiString_142976120 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976120
bool CompareFixedNi_142976120(const BSFixedString_142976120& s1, const NiString_142976120& s2) {
    return s2.Compare(BSFixedString_QString(&s1)) >= 0;
}
}   // namespace ns_operator_le_NiString_2

// @f4 0x142976270  gamebryo/corelibs/nimain/NiString.cpp:1313
namespace ns_operator_ge_NiString {
// src: REASONED

// The fixed string is not in the shared headers; only the accessor this comparison calls is declared.
struct BSFixedString_142976270
{
    const char* data;  // 0x00
};

const char* BSFixedString_QString(const BSFixedString_142976270* fixedString);

struct Name_142976270
{
    bool operator_ge(const BSFixedString_142976270& other) const;

    const char* text;  // 0x00
};

// Whether this name sorts at or after the other; either string may be null and sorts as empty.
bool Name_142976270::operator_ge(const BSFixedString_142976270& s2) const
{
    const char* b = BSFixedString_QString(&s2);

    int result;
    if (b == 0)
    {
        if (text == 0)
            result = 0;
        else
            result = (int)(signed char)*text;
    }
    else if (text == 0)
    {
        result = -(int)(signed char)*b;
    }
    else
    {
        result = strcmp(text, b);
    }

    return result >= 0;
}
}   // namespace ns_operator_ge_NiString

// @f4 0x142976360  gamebryo/corelibs/nimain/NiString.cpp:1323
namespace ns_operator_ge_NiString_2 {
struct BSFixedString_142976360 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976360* s);

struct NiString_142976360 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976360
bool CompareFixedNi_142976360(const BSFixedString_142976360& s1, const NiString_142976360& s2) {
    return s2.Compare(BSFixedString_QString(&s1)) <= 0;
}
}   // namespace ns_operator_ge_NiString_2

// @f4 0x142976490  gamebryo/corelibs/nimain/NiString.cpp:1198
namespace ns_operator_eq_BSFixedString_NiString {
struct BSFixedString_142976490 {
    const char* data;
};

extern "C" const char* __fastcall BSFixedString_QString(const BSFixedString_142976490* s);

struct NiString_142976490 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976490
bool CompareFixedNi_142976490(const BSFixedString_142976490& s1, const NiString_142976490& s2) {
    return s2.Compare(BSFixedString_QString(&s1)) == 0;
}
}   // namespace ns_operator_eq_BSFixedString_NiString
